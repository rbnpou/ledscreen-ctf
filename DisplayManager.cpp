#include "DisplayManager.h"

DisplayManager::DisplayManager(MD_MAX72XX::moduleType_t hardwareType, uint8_t dataPin, uint8_t clkPin, uint8_t csPin, uint8_t numDevices)
  : myDisplay(hardwareType, dataPin, clkPin, csPin, numDevices) {
  grupoSeleccionado = 0;
  fraseActualIndex = 0;
  mensajeTemporal[0] = '\0';
  finMensaje = 0;
  memset(&config, 0, sizeof(config));
}

void DisplayManager::begin() {
  EEPROM.begin(EEPROM_SIZE);
  myDisplay.begin();

  loadFromEEPROM();
  aplicarConfigParola();

  strncpy(bufferTexto, gruposFrases[grupoSeleccionado][fraseActualIndex], MAX_LONGITUD_FRASE - 1);
  bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';
  if (strlen(bufferTexto) == 0) {
    strcpy(bufferTexto, "LED screen by @rbnpou");
  }

  mostrarTextoActual();
}

// ---------------------------------------------------------------------------
// Efectos
// ---------------------------------------------------------------------------

textEffect_t DisplayManager::mapearEfecto(uint8_t id) {
  // "Sin transición" (0) y "Desplazamiento" (1) producen el mismo scroll
  // continuo que tenía el proyecto original, respetando la dirección elegida.
  if (id == EF_NO_EFFECT || id == EF_SCROLL) {
    switch (config.direccion) {
      case DIR_DERECHA: return PA_SCROLL_RIGHT;
      case DIR_ARRIBA:  return PA_SCROLL_UP;
      case DIR_ABAJO:   return PA_SCROLL_DOWN;
      default:          return PA_SCROLL_LEFT;
    }
  }

  switch (id) {
    case EF_PRINT:        return PA_PRINT;
    case EF_WIPE:         return PA_WIPE;
    case EF_WIPE_CURSOR:  return PA_WIPE_CURSOR;
    case EF_DISSOLVE:     return PA_DISSOLVE;
    case EF_BLINDS:       return PA_BLINDS;
    case EF_MESH:         return PA_MESH;
    case EF_RANDOM:       return PA_RANDOM;
    case EF_FADE:         return PA_FADE;
    case EF_OPENING:      return PA_OPENING;
    case EF_CLOSING:      return PA_CLOSING;
    case EF_SCAN_HORIZ:   return PA_SCAN_HORIZ;
    case EF_SCAN_VERT:    return PA_SCAN_VERT;
    case EF_GROW_UP:      return PA_GROW_UP;
    case EF_GROW_DOWN:    return PA_GROW_DOWN;
    case EF_SLICE:        return PA_SLICE;
    default:              return PA_NO_EFFECT;
  }
}

void DisplayManager::aplicarConfigParola() {
  Serial.printf("[DBG] aplicarConfigParola inv=%d in=%d out=%d\n",
                config.invertido, config.efectoEntrada, config.efectoSalida);
  myDisplay.setIntensity(config.intensidad);
  myDisplay.setInvert(config.invertido ? 1 : 0);
  myDisplay.setSpeed(config.velocidad);
  myDisplay.setPause(config.pausa);
}

void DisplayManager::mostrarTextoActual() {
  myDisplay.displayText(bufferTexto, PA_CENTER, config.velocidad, config.pausa,
                        mapearEfecto(config.efectoEntrada), mapearEfecto(config.efectoSalida));
  myDisplay.displayReset();
}

void DisplayManager::applyConfig() {
  aplicarConfigParola();
  myDisplay.displayClear(); // para que el cambio de negativo se vea de inmediato
  mostrarTextoActual();
}

void DisplayManager::showMessage(const char* msg, unsigned long durationMs) {
  if (msg == nullptr || msg[0] == '\0') return;
  size_t n = strlen(msg);
  if (n > MAX_MSG_LEN) n = MAX_MSG_LEN;
  memcpy(mensajeTemporal, msg, n);
  mensajeTemporal[n] = '\0';
  finMensaje = millis() + durationMs;

  myDisplay.displayClear();
  strncpy(bufferTexto, mensajeTemporal, MAX_LONGITUD_FRASE - 1);
  bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';
  mostrarTextoActual();
  Serial.printf("[CTF] mensaje en matriz: '%s' (%lu ms)\n", mensajeTemporal, durationMs);
}

// ---------------------------------------------------------------------------
// Animación
// ---------------------------------------------------------------------------

void DisplayManager::update() {
  // El mensaje de premio expira y vuelve a las frases normales.
  if (finMensaje != 0 && millis() >= finMensaje) {
    finMensaje = 0;
    mensajeTemporal[0] = '\0';
    myDisplay.displayClear();
    strncpy(bufferTexto, gruposFrases[grupoSeleccionado][fraseActualIndex], MAX_LONGITUD_FRASE - 1);
    bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';
    if (strlen(bufferTexto) == 0) strcpy(bufferTexto, "Grupo Vacio");
    mostrarTextoActual();
  }

  if (myDisplay.displayAnimate()) {
    if (finMensaje != 0) {
      // Mientras esté activo el premio, repetimos su texto sin tocar las frases.
      strncpy(bufferTexto, mensajeTemporal, MAX_LONGITUD_FRASE - 1);
      bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';
    } else {
      int intentos = 0;
      do {
        fraseActualIndex = (fraseActualIndex + 1) % MAX_FRASES;
        intentos++;
        if (strlen(gruposFrases[grupoSeleccionado][fraseActualIndex]) > 0) {
          break;
        }
      } while (intentos < MAX_FRASES);

      strncpy(bufferTexto, gruposFrases[grupoSeleccionado][fraseActualIndex], MAX_LONGITUD_FRASE - 1);
      bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';

      if (strlen(bufferTexto) == 0) {
        strcpy(bufferTexto, "Grupo Vacio");
      }
    }
    mostrarTextoActual();
  }
}

// ---------------------------------------------------------------------------
// Grupos y frases
// ---------------------------------------------------------------------------

int DisplayManager::getSelectedGroup() {
  return grupoSeleccionado;
}

void DisplayManager::setSelectedGroup(int g) {
  if (g >= 0 && g < MAX_GRUPOS) {
    grupoSeleccionado = g;
    fraseActualIndex = 0;
    myDisplay.displayClear();

    strncpy(bufferTexto, gruposFrases[grupoSeleccionado][fraseActualIndex], MAX_LONGITUD_FRASE - 1);
    bufferTexto[MAX_LONGITUD_FRASE - 1] = '\0';
    if (strlen(bufferTexto) == 0) {
      snprintf(bufferTexto, MAX_LONGITUD_FRASE, "Grupo %d", g + 1);
    }

    mostrarTextoActual();

    // Guardar el grupo activo en el Byte 0
    EEPROM.write(0, grupoSeleccionado);
    EEPROM.commit();
  }
}

const char* DisplayManager::getPhrase(int g, int f) {
  if (g >= 0 && g < MAX_GRUPOS && f >= 0 && f < MAX_FRASES) {
    return gruposFrases[g][f];
  }
  return "";
}

void DisplayManager::setPhrase(int g, int f, const char* phrase) {
  if (g >= 0 && g < MAX_GRUPOS && f >= 0 && f < MAX_FRASES && phrase != nullptr) {
    int destino = 0;
    while (phrase[destino] != '\0' && destino < MAX_LONGITUD_FRASE - 1) {
      // Se recorta el CRLF que envían algunos navegadores
      if (phrase[destino] == '\r' || phrase[destino] == '\n') break;
      gruposFrases[g][f][destino] = phrase[destino];
      destino++;
    }
    gruposFrases[g][f][destino] = '\0';
  }
}

// ---------------------------------------------------------------------------
// Configuración
// ---------------------------------------------------------------------------

uint8_t DisplayManager::getIntensidad()    { return config.intensidad; }
uint16_t DisplayManager::getVelocidad()    { return config.velocidad; }
uint16_t DisplayManager::getPausa()        { return config.pausa; }
uint8_t DisplayManager::getInvertido()     { return config.invertido; }
uint8_t DisplayManager::getDireccion()     { return config.direccion; }
uint8_t DisplayManager::getEfectoEntrada() { return config.efectoEntrada; }
uint8_t DisplayManager::getEfectoSalida()  { return config.efectoSalida; }
const char* DisplayManager::getSSID()      { return config.ssid; }

void DisplayManager::setIntensidad(uint8_t v)    { if (v <= 15) config.intensidad = v; }
void DisplayManager::setVelocidad(uint16_t v)    { if (v >= 10 && v <= 2000) config.velocidad = v; }
void DisplayManager::setPausa(uint16_t v)        { if (v <= 5000) config.pausa = v; }
void DisplayManager::setInvertido(uint8_t v)     { config.invertido = (v ? 1 : 0); }
void DisplayManager::setDireccion(uint8_t v)     { if (v < 4) config.direccion = v; }
void DisplayManager::setEfectoEntrada(uint8_t v) { if (v < EF_COUNT) config.efectoEntrada = v; }
void DisplayManager::setEfectoSalida(uint8_t v)  { if (v < EF_COUNT) config.efectoSalida = v; }

void DisplayManager::setSSID(const char* v) {
  if (v == nullptr) return;
  strncpy(config.ssid, v, MAX_LONGITUD_SSID - 1);
  config.ssid[MAX_LONGITUD_SSID - 1] = '\0';
}

// ---------------------------------------------------------------------------
// Persistencia
// ---------------------------------------------------------------------------

void DisplayManager::loadFromEEPROM() {
  // 1. Grupo activo (Byte 0)
  int storedGroup = EEPROM.read(0);
  grupoSeleccionado = (storedGroup >= 0 && storedGroup < MAX_GRUPOS) ? storedGroup : 0;

  // 2. Frases: bloques fijos de MAX_LONGITUD_FRASE bytes desde la dirección 1
  int address = 1;
  for (int g = 0; g < MAX_GRUPOS; g++) {
    for (int f = 0; f < MAX_FRASES; f++) {
      for (int i = 0; i < MAX_LONGITUD_FRASE; i++) {
        gruposFrases[g][f][i] = EEPROM.read(address++);
      }
      gruposFrases[g][f][MAX_LONGITUD_FRASE - 1] = '\0';
    }
  }

  // 3. Configuración: si el byte mágico no coincide, inicializamos valores por defecto
  EEPROM.get(EEPROM_CONFIG_OFFSET, config);
  if (config.magic != EEPROM_MAGIC) {
    config.magic = EEPROM_MAGIC;
    config.intensidad = 5;
    config.velocidad = 90;
    config.pausa = 0;
    config.invertido = 0;
    config.direccion = DIR_IZQUIERDA;
    config.efectoEntrada = EF_SCROLL;
    config.efectoSalida = EF_SCROLL;
    config.ssid[0] = '\0';
  }

  // 4. EEPROM virgen: frases de ejemplo
  if (gruposFrases[0][0][0] == '\0' || (uint8_t)gruposFrases[0][0][0] == 255) {
    for (int g = 0; g < MAX_GRUPOS; g++) {
      for (int f = 0; f < MAX_FRASES; f++) {
        gruposFrases[g][f][0] = '\0';
      }
    }
    strcpy(gruposFrases[0][0], "LED screen by @rbnpou");
    strcpy(gruposFrases[0][1], "Matriz 32x8 OK");
  }

  Serial.printf("[DBG] loadFromEEPROM magic=0x%02X inv=%d dir=%d in=%d out=%d ssid='%s'\n",
                config.magic, config.invertido, config.direccion,
                config.efectoEntrada, config.efectoSalida, config.ssid);

  // Asegura que el byte mágico quede escrito la primera vez
  saveToEEPROM();
}

void DisplayManager::saveToEEPROM() {
  EEPROM.write(0, grupoSeleccionado);

  int address = 1;
  for (int g = 0; g < MAX_GRUPOS; g++) {
    for (int f = 0; f < MAX_FRASES; f++) {
      for (int i = 0; i < MAX_LONGITUD_FRASE; i++) {
        EEPROM.write(address++, gruposFrases[g][f][i]);
      }
    }
  }

  EEPROM.put(EEPROM_CONFIG_OFFSET, config);
  EEPROM.commit();
}
