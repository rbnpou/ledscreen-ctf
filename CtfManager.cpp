#include "CtfManager.h"
#include <ArduinoJson.h>

const char CtfManager::ADMIN_PASSWORD[] = "ctf-admin-2026";
const char CtfManager::FLAG1[]          = "CTF{portal_cautivo}";
const char CtfManager::FLAG2[]          = "CTF{base64_es_amigo}";
const char CtfManager::FLAG3[]          = "CTF{rutas_ocultas}";
const char CtfManager::FLAG4[]          = "CTF{serial_115200}";
const char CtfManager::FLAG_MASTER[]    = "CTF{led_ctf_completado}";
const char CtfManager::PISTA2[]         = "Q1RGe2Jhc2U2NF9lc19hbWlnb30=";
const char CtfManager::PREMIO[]         =
  "Reclamá tu premio: mostrá este código en el stand y te doy adhesivos y/o la ezine. — @rbnpou";
const char CtfManager::PREMIO_INICIO[]  =
  "¡Ya arrancaste el camino! Reclamá tu premio de inicio: una pegatina chica. Mostrá este código. — @rbnpou";

// Hash FNV-1a con sal: el mismo nick da tokens distintos para cada premio.
static uint32_t hashToken(const char* nick, const char* sal) {
  uint32_t h = 2166136261UL;
  const char* s = (nick != nullptr) ? nick : "";
  while (*s) { h ^= (uint8_t)*s++; h *= 16777619UL; }
  s = sal;
  while (*s) { h ^= (uint8_t)*s++; h *= 16777619UL; }
  return h;
}

const float CtfManager::POTENCIAS_WIFI[CTF_WIFI_STOPS] = {
  0.0f, 5.0f, 10.0f, 15.0f, 20.5f
};

const char CtfManager::FIRMWARE[] = R"rawliteral(
// ledscreen-ctf v0.1.0 — fragmento del firmware (recorte público)
// pista: la cuarta flag está cifrada con César, desplazamiento 13
const char FLAG4[] = "PGS{frevny_115200}";
static const char* rutas[] = { "/", "/getdata", "/legacy", "/check", "/score" };
// ... resto del firmware omitido ...
)rawliteral";

static void copiarTextoSeguro(const char* in, char* out, size_t len) {
  size_t j = 0;
  if (in != nullptr) {
    for (size_t i = 0; in[i] != '\0' && j + 1 < len; i++) {
      unsigned char c = (unsigned char)in[i];
      // Se descartan comillas, barras y HTML para no romper el JSON de /check.
      bool ok = (c >= 32 && c <= 126 && c != '"' && c != '\\' && c != '<' && c != '>') || c >= 128;
      if (ok) out[j++] = (char)c;
    }
  }
  out[j] = '\0';
}

static void escribirTexto(int addr, const char* txt) {
  size_t n = strlen(txt);
  if (n >= CTF_TEXT_SLOT) n = CTF_TEXT_SLOT - 1;
  for (size_t i = 0; i < CTF_TEXT_SLOT; i++) {
    EEPROM.write(addr + i, (i < n) ? (uint8_t)txt[i] : 0);
  }
}

static void leerTexto(int addr, char* out, size_t len) {
  size_t j = 0;
  for (size_t i = 0; i < len; i++) {
    uint8_t c = EEPROM.read(addr + i);
    if (c == 0 || c == 0xFF) break;
    out[j++] = (char)c;
  }
  out[j] = '\0';
}

static void escribirPassword(int addr, const char* pwd) {
  size_t n = strlen(pwd);
  if (n > CTF_PASS_MAX) n = CTF_PASS_MAX;
  for (size_t i = 0; i <= CTF_PASS_MAX; i++) {
    EEPROM.write(addr + i, (i < n) ? (uint8_t)pwd[i] : 0);
  }
}

static void leerPassword(int addr, char* out) {
  size_t j = 0;
  for (size_t i = 0; i < CTF_PASS_MAX; i++) {
    uint8_t c = EEPROM.read(addr + i);
    if (c == 0 || c == 0xFF) break;
    out[j++] = (char)c;
  }
  out[j] = '\0';
}

CtfManager::CtfManager() : flagsGlobales(0), aciertos(0), conexiones(0), secuencia(0) {
  premio[0] = '\0';
  premioInicio[0] = '\0';
  adminPass[0] = '\0';
  wifiPower = CTF_WIFI_DEFAULT;
}

uint16_t CtfManager::readU16(int addr) {
  return (uint16_t)EEPROM.read(addr) | ((uint16_t)EEPROM.read(addr + 1) << 8);
}

uint32_t CtfManager::readU32(int addr) {
  return (uint32_t)EEPROM.read(addr)       |
         ((uint32_t)EEPROM.read(addr + 1) << 8)  |
         ((uint32_t)EEPROM.read(addr + 2) << 16) |
         ((uint32_t)EEPROM.read(addr + 3) << 24);
}

void CtfManager::writeU16(int addr, uint16_t v) {
  EEPROM.write(addr, (uint8_t)(v & 0xFF));
  EEPROM.write(addr + 1, (uint8_t)(v >> 8));
}

void CtfManager::writeU32(int addr, uint32_t v) {
  EEPROM.write(addr,     (uint8_t)(v & 0xFF));
  EEPROM.write(addr + 1, (uint8_t)(v >> 8));
  EEPROM.write(addr + 2, (uint8_t)(v >> 16));
  EEPROM.write(addr + 3, (uint8_t)(v >> 24));
}

void CtfManager::escribirEntrada(int i, const char* nick, uint8_t flags, uint16_t seq) {
  int base = CTF_ADDR_RANKING + i * ENTRADA_SIZE;
  for (int j = 0; j < 14; j++) {
    char c = (j < (int)strlen(nick)) ? nick[j] : '\0';
    EEPROM.write(base + j, (uint8_t)c);
  }
  EEPROM.write(base + 14, flags);
  EEPROM.write(base + 15, (uint8_t)(seq & 0xFF));
  EEPROM.write(base + 16, (uint8_t)(seq >> 8));
  EEPROM.write(base + 17, 0);
  EEPROM.write(base + 18, 0);
  EEPROM.write(base + 19, 0);
}

int CtfManager::buscarNick(const char* nick) const {
  if (nick == nullptr || nick[0] == '\0') return -1;
  for (int i = 0; i < MAX_PARTICIPANTES; i++) {
    int base = CTF_ADDR_RANKING + i * ENTRADA_SIZE;
    uint8_t c = EEPROM.read(base);
    if (c == 0 || c == 0xFF) continue;
    bool igual = true;
    for (int j = 0; j < MAX_NICK_LEN; j++) {
      uint8_t a = EEPROM.read(base + j);
      uint8_t b = (uint8_t)nick[j];
      if (a != b) { igual = false; break; }
      if (a == 0) break;
    }
    if (igual) return i;
  }
  return -1;
}

void CtfManager::begin() {
  if (EEPROM.read(CTF_ADDR_MAGIC) != CTF_MAGIC) {
    EEPROM.write(CTF_ADDR_MAGIC, CTF_MAGIC);
    EEPROM.write(CTF_ADDR_FLAGS, 0);
    writeU16(CTF_ADDR_ACIERTOS, 0);
    writeU32(CTF_ADDR_CONEXIONES, 0);
    writeU16(CTF_ADDR_SEQ, 0);
    for (int i = 0; i < MAX_PARTICIPANTES; i++) escribirEntrada(i, "", 0, 0);
    EEPROM.commit();
  }

  if (EEPROM.read(CTF_ADDR_TEXT_MAGIC) != CTF_TEXT_MAGIC) {
    EEPROM.write(CTF_ADDR_TEXT_MAGIC, CTF_TEXT_MAGIC);
    escribirTexto(CTF_ADDR_PREMIO, PREMIO);
    escribirTexto(CTF_ADDR_PREMIO_INI, PREMIO_INICIO);
    EEPROM.commit();
  }
  leerTexto(CTF_ADDR_PREMIO, premio, CTF_TEXT_LEN);
  leerTexto(CTF_ADDR_PREMIO_INI, premioInicio, CTF_TEXT_LEN);

  if (EEPROM.read(CTF_ADDR_PASS_MAGIC) != CTF_PASS_MAGIC) {
    EEPROM.write(CTF_ADDR_PASS_MAGIC, CTF_PASS_MAGIC);
    escribirPassword(CTF_ADDR_PASSWORD, ADMIN_PASSWORD);
    EEPROM.commit();
  }
  leerPassword(CTF_ADDR_PASSWORD, adminPass);

  if (EEPROM.read(CTF_ADDR_WIFI_MAGIC) != CTF_WIFI_MAGIC) {
    EEPROM.write(CTF_ADDR_WIFI_MAGIC, CTF_WIFI_MAGIC);
    EEPROM.write(CTF_ADDR_WIFI_POWER, CTF_WIFI_DEFAULT);  // 10.0 dBm
    EEPROM.commit();
  }
  wifiPower = EEPROM.read(CTF_ADDR_WIFI_POWER);
  if (wifiPower >= CTF_WIFI_STOPS) wifiPower = CTF_WIFI_DEFAULT;

  flagsGlobales = EEPROM.read(CTF_ADDR_FLAGS);
  aciertos      = readU16(CTF_ADDR_ACIERTOS);
  conexiones    = readU32(CTF_ADDR_CONEXIONES);
  secuencia     = readU16(CTF_ADDR_SEQ);

  Serial.printf("[CTF] iniciado: conexiones=%u aciertos=%u flags=0x%02X password=%s\n",
                conexiones, aciertos, flagsGlobales, adminPass);
  Serial.println("[CTF] Escribí RESET_PASS y Enter en el Monitor Serial para restaurar la clave.");
}

void CtfManager::registrarConexion() {
  conexiones++;
  writeU32(CTF_ADDR_CONEXIONES, conexiones);
  EEPROM.commit();
}

uint32_t CtfManager::getConexiones() const { return conexiones; }

void CtfManager::resetConexiones() {
  conexiones = 0;
  writeU32(CTF_ADDR_CONEXIONES, 0);
  EEPROM.commit();
}

void CtfManager::limpiarRanking() {
  flagsGlobales = 0;
  aciertos = 0;
  secuencia = 0;
  EEPROM.write(CTF_ADDR_FLAGS, 0);
  writeU16(CTF_ADDR_ACIERTOS, 0);
  writeU16(CTF_ADDR_SEQ, 0);
  for (int i = 0; i < MAX_PARTICIPANTES; i++) escribirEntrada(i, "", 0, 0);
  EEPROM.commit();
}

int CtfManager::validarFlag(const char* flag) const {
  if (flag == nullptr) return -1;
  if (strcmp(flag, FLAG1) == 0) return 0;
  if (strcmp(flag, FLAG2) == 0) return 1;
  if (strcmp(flag, FLAG3) == 0) return 2;
  if (strcmp(flag, FLAG4) == 0) return 3;
  return -1;
}

uint8_t CtfManager::flagsDe(const char* nick) const {
  int i = buscarNick(nick);
  if (i < 0) return 0;
  return EEPROM.read(CTF_ADDR_RANKING + i * ENTRADA_SIZE + 14);
}

bool CtfManager::guardarFlag(const char* nick, int idx) {
  if (nick == nullptr || nick[0] == '\0' || idx < 0 || idx > 3) return false;

  int i = buscarNick(nick);
  if (i < 0) {
    for (int j = 0; j < MAX_PARTICIPANTES; j++) {
      uint8_t c = EEPROM.read(CTF_ADDR_RANKING + j * ENTRADA_SIZE);
      if (c == 0 || c == 0xFF) { i = j; break; }
    }
    if (i < 0) return false;  // ranking lleno
  }

  uint8_t flags = flagsDe(nick) | (uint8_t)(1 << idx);
  uint16_t seq = ++secuencia;
  escribirEntrada(i, nick, flags, seq);

  flagsGlobales |= (uint8_t)(1 << idx);
  aciertos++;

  EEPROM.write(CTF_ADDR_FLAGS, flagsGlobales);
  writeU16(CTF_ADDR_ACIERTOS, aciertos);
  writeU16(CTF_ADDR_SEQ, secuencia);
  EEPROM.commit();
  return true;
}

uint32_t CtfManager::tokenPara(const char* nick) const {
  return (hashToken(nick, FLAG_MASTER) % 900000UL) + 100000UL;  // 6 cifras
}

uint32_t CtfManager::tokenInicioPara(const char* nick) const {
  return (hashToken(nick, "inicio") % 90000UL) + 10000UL;       // 5 cifras
}

const char* CtfManager::getPremio() const { return premio; }
const char* CtfManager::getPremioInicio() const { return premioInicio; }

void CtfManager::setPremios(const char* premioFinal, const char* premioInicial) {
  copiarTextoSeguro(premioFinal != nullptr ? premioFinal : "", premio, CTF_TEXT_LEN);
  copiarTextoSeguro(premioInicial != nullptr ? premioInicial : "", premioInicio, CTF_TEXT_LEN);
  escribirTexto(CTF_ADDR_PREMIO, premio);
  escribirTexto(CTF_ADDR_PREMIO_INI, premioInicio);
  EEPROM.commit();
  Serial.printf("[CTF] textos de premios actualizados (%d / %d chars)\n",
                (int)strlen(premio), (int)strlen(premioInicio));
}

const char* CtfManager::getPassword() const { return adminPass; }

bool CtfManager::setPassword(const char* nueva) {
  char tmp[CTF_PASS_MAX + 1];
  copiarTextoSeguro(nueva, tmp, sizeof(tmp));
  if (tmp[0] == '\0') return false;  // nunca dejar el panel sin clave
  strncpy(adminPass, tmp, CTF_PASS_MAX);
  adminPass[CTF_PASS_MAX] = '\0';
  escribirPassword(CTF_ADDR_PASSWORD, adminPass);
  EEPROM.commit();
  Serial.printf("[CTF] clave admin cambiada (%d chars)\n", (int)strlen(adminPass));
  return true;
}

void CtfManager::resetPassword() {
  strncpy(adminPass, ADMIN_PASSWORD, CTF_PASS_MAX);
  adminPass[CTF_PASS_MAX] = '\0';
  escribirPassword(CTF_ADDR_PASSWORD, adminPass);
  EEPROM.commit();
  Serial.printf("[CTF] clave admin restaurada: %s\n", adminPass);
}

uint8_t CtfManager::getWifiPower() const { return wifiPower; }

float CtfManager::getWifiPowerDbm() const {
  uint8_t i = wifiPower;
  if (i >= CTF_WIFI_STOPS) i = CTF_WIFI_DEFAULT;
  return POTENCIAS_WIFI[i];
}

void CtfManager::setWifiPower(uint8_t indice) {
  if (indice >= CTF_WIFI_STOPS) indice = CTF_WIFI_STOPS - 1;
  wifiPower = indice;
  EEPROM.write(CTF_ADDR_WIFI_POWER, wifiPower);
  EEPROM.commit();
  Serial.printf("[CTF] potencia WiFi: parada %d = %.1f dBm\n", (int)wifiPower, getWifiPowerDbm());
}

void CtfManager::construirScore(char* out, size_t len) {
  struct Item {
    char nick[MAX_NICK_LEN + 1];
    uint8_t n;
    uint16_t seq;
  } items[MAX_PARTICIPANTES];

  int count = 0;
  for (int i = 0; i < MAX_PARTICIPANTES; i++) {
    int base = CTF_ADDR_RANKING + i * ENTRADA_SIZE;
    uint8_t first = EEPROM.read(base);
    if (first == 0 || first == 0xFF) continue;
    uint8_t flags = EEPROM.read(base + 14);
    uint8_t n = 0;
    for (int b = 0; b < 4; b++) if (flags & (1 << b)) n++;
    if (n == 0) continue;

    Item item;
    for (int j = 0; j <= MAX_NICK_LEN; j++) item.nick[j] = (char)EEPROM.read(base + j);
    item.nick[MAX_NICK_LEN] = '\0';
    item.n = n;
    item.seq = (uint16_t)EEPROM.read(base + 15) | ((uint16_t)EEPROM.read(base + 16) << 8);
    items[count++] = item;
  }

  // Orden: más flags primero; en empate, quien llegó antes (seq menor).
  for (int i = 1; i < count; i++) {
    Item actual = items[i];
    int j = i - 1;
    while (j >= 0 && (items[j].n < actual.n ||
           (items[j].n == actual.n && items[j].seq > actual.seq))) {
      items[j + 1] = items[j];
      j--;
    }
    items[j + 1] = actual;
  }

  StaticJsonDocument<2048> doc;
  doc["conexiones"] = (uint32_t)conexiones;
  doc["aciertos"]   = (uint16_t)aciertos;
  JsonArray ganadores = doc.createNestedArray("ganadores");
  JsonArray enCamino  = doc.createNestedArray("enCamino");

  for (int i = 0; i < count; i++) {
    JsonObject obj = (items[i].n == 4) ? ganadores.createNestedObject() : enCamino.createNestedObject();
    obj["nick"] = items[i].nick;
    obj["n"]    = items[i].n;
  }

  serializeJson(doc, out, len);
}
