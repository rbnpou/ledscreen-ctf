#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <MD_Parola.h>
#include <MD_MAX72XX.h>
#include <SPI.h>
#include <EEPROM.h>

#define MAX_GRUPOS 3
#define MAX_FRASES 5
#define MAX_LONGITUD_FRASE 64
#define MAX_LONGITUD_SSID 32
#ifndef MAX_MSG_LEN
#define MAX_MSG_LEN 32
#endif

// EEPROM: byte 0 = grupo activo, 1..960 = frases, 961..1002 = configuración LED,
// 1024.. = bloque CTF (ver CtfManager.h)
#define EEPROM_SIZE 2048
#define EEPROM_CONFIG_OFFSET 961
#define EEPROM_MAGIC 0xA5

// Dirección del desplazamiento cuando la transición elegida es SCROLL
enum DireccionId {
  DIR_IZQUIERDA = 0,
  DIR_DERECHA   = 1,
  DIR_ARRIBA    = 2,
  DIR_ABAJO     = 3
};

// IDs propios para las transiciones (independientes del enum de MD_Parola)
enum EfectoId {
  EF_NO_EFFECT = 0,
  EF_SCROLL = 1,
  EF_PRINT = 2,
  EF_WIPE = 3,
  EF_WIPE_CURSOR = 4,
  EF_DISSOLVE = 5,
  EF_BLINDS = 6,
  EF_MESH = 7,
  EF_RANDOM = 8,
  EF_FADE = 9,
  EF_OPENING = 10,
  EF_CLOSING = 11,
  EF_SCAN_HORIZ = 12,
  EF_SCAN_VERT = 13,
  EF_GROW_UP = 14,
  EF_GROW_DOWN = 15,
  EF_SLICE = 16,
  EF_COUNT
};

struct DisplayConfig {
  uint8_t magic;          // EEPROM_MAGIC: marca que la config fue inicializada
  uint8_t intensidad;     // 0..15
  uint16_t velocidad;     // ms entre frames de animación
  uint16_t pausa;         // ms entre animación de entrada y salida
  uint8_t invertido;      // 0 / 1 (letras en negativo)
  uint8_t direccion;      // DireccionId
  uint8_t efectoEntrada;  // EfectoId
  uint8_t efectoSalida;   // EfectoId
  char ssid[MAX_LONGITUD_SSID];
};

class DisplayManager {
  private:
    MD_Parola myDisplay;
    char gruposFrases[MAX_GRUPOS][MAX_FRASES][MAX_LONGITUD_FRASE];
    int grupoSeleccionado;
    int fraseActualIndex;
    char bufferTexto[MAX_LONGITUD_FRASE];
    char mensajeTemporal[MAX_MSG_LEN + 1];
    unsigned long finMensaje;
    DisplayConfig config;

    textEffect_t mapearEfecto(uint8_t id);
    void aplicarConfigParola();
    void mostrarTextoActual();

  public:
    DisplayManager(MD_MAX72XX::moduleType_t hardwareType, uint8_t dataPin, uint8_t clkPin, uint8_t csPin, uint8_t numDevices);
    void begin();
    void update();
    void applyConfig(); // vuelve a aplicar la configuración y redibuja el texto actual
    void showMessage(const char* msg, unsigned long durationMs); // premio del CTF (no sobrescribe frases)

    int getSelectedGroup();
    void setSelectedGroup(int g);
    const char* getPhrase(int g, int f);
    void setPhrase(int g, int f, const char* phrase);

    uint8_t  getIntensidad();    void setIntensidad(uint8_t v);
    uint16_t getVelocidad();     void setVelocidad(uint16_t v);
    uint16_t getPausa();         void setPausa(uint16_t v);
    uint8_t  getInvertido();     void setInvertido(uint8_t v);
    uint8_t  getDireccion();     void setDireccion(uint8_t v);
    uint8_t  getEfectoEntrada(); void setEfectoEntrada(uint8_t v);
    uint8_t  getEfectoSalida();  void setEfectoSalida(uint8_t v);
    const char* getSSID();       void setSSID(const char* v);

    void loadFromEEPROM();
    void saveToEEPROM();
};

#endif
