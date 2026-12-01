#ifndef CTF_MANAGER_H
#define CTF_MANAGER_H

#include <Arduino.h>
#include <EEPROM.h>

// Mapa EEPROM del fork CTF (la EEPROM se inicializa en DisplayManager con 2048 bytes)
#define CTF_ADDR_MAGIC      1024  // 0xC7
#define CTF_ADDR_FLAGS      1025  // bitmap global de flags resueltas
#define CTF_ADDR_ACIERTOS   1026  // uint16: envíos correctos totales
#define CTF_ADDR_CONEXIONES 1028  // uint32: veces que se abrió el portal
#define CTF_ADDR_SEQ        1032  // uint16: contador para desempatar el ranking
#define CTF_ADDR_RANKING    1034  // 10 entradas x 20 bytes = 1034..1233
#define CTF_ADDR_TEXT_MAGIC 1234  // 0xD3
#define CTF_ADDR_PREMIO     1235  // 128 bytes
#define CTF_ADDR_PREMIO_INI 1363  // 128 bytes
#define CTF_TEXT_SLOT       128
#define CTF_TEXT_LEN        120
#define CTF_ADDR_PASS_MAGIC 1491  // 0xE7
#define CTF_ADDR_PASSWORD   1492  // 32 bytes: 31 caracteres + '\0'
#define CTF_ADDR_WIFI_MAGIC 1524  // 0xF2
#define CTF_ADDR_WIFI_POWER 1525  // uint8: índice 0..4 de la escala de 5 paradas
#define CTF_PASS_MAX        31
#define CTF_WIFI_STOPS      5
#define CTF_WIFI_DEFAULT    2     // parada del medio: 10.0 dBm
#define CTF_MAGIC           0xC7
#define CTF_TEXT_MAGIC      0xD3
#define CTF_PASS_MAGIC      0xE7
#define CTF_WIFI_MAGIC      0xF2  // cambia respecto de v0.1.5 (otra escala)

#define MAX_PARTICIPANTES   10
#define MAX_NICK_LEN        12
#define ENTRADA_SIZE        20
#ifndef MAX_MSG_LEN
#define MAX_MSG_LEN         32
#endif

class CtfManager {
  private:
    uint8_t  flagsGlobales;
    uint16_t aciertos;
    uint32_t conexiones;
    uint16_t secuencia;
    char premio[CTF_TEXT_LEN + 1];
    char premioInicio[CTF_TEXT_LEN + 1];
    char adminPass[CTF_PASS_MAX + 1];
    uint8_t wifiPower;   // índice 0..4 de la escala de 5 paradas

    uint16_t readU16(int addr);
    uint32_t readU32(int addr);
    void writeU16(int addr, uint16_t v);
    void writeU32(int addr, uint32_t v);
    int  buscarNick(const char* nick) const;
    void escribirEntrada(int i, const char* nick, uint8_t flags, uint16_t seq);

  public:
    // Editá estas constantes antes de grabar para cada evento.
    static const char ADMIN_PASSWORD[];
    static const char FLAG1[];
    static const char FLAG2[];
    static const char FLAG3[];
    static const char FLAG4[];
    static const char FLAG_MASTER[];
    static const char PISTA2[];      // base64 de FLAG2
    static const char FIRMWARE[];    // recorte con FLAG4 en ROT13
    static const char PREMIO[];      // texto de "reclamá tu premio" (4/4)
    static const char PREMIO_INICIO[]; // premio por resolver la primera flag

    CtfManager();
    void begin();

    void     registrarConexion();
    uint32_t getConexiones() const;
    void     resetConexiones();
    void     limpiarRanking();

    int      validarFlag(const char* flag) const;  // 0..3, o -1
    uint8_t  flagsDe(const char* nick) const;
    bool     guardarFlag(const char* nick, int idx);
    uint32_t tokenPara(const char* nick) const;       // 6 cifras: premio final
    uint32_t tokenInicioPara(const char* nick) const; // 5 cifras: premio de inicio

    const char* getPremio() const;       // texto editable en /admin
    const char* getPremioInicio() const;
    void setPremios(const char* premioFinal, const char* premioInicial);

    const char* getPassword() const;      // clave del panel /admin
    bool setPassword(const char* nueva);  // false si está vacía
    void resetPassword();                 // comando Serial RESET_PASS

    static const float POTENCIAS_WIFI[CTF_WIFI_STOPS]; // 0, 5, 10, 15, 20.5 dBm
    uint8_t getWifiPower() const;         // índice 0..4
    float   getWifiPowerDbm() const;      // dBm de la parada elegida
    void setWifiPower(uint8_t indice);

    void     construirScore(char* out, size_t len);
};

#endif
