#include "DisplayManager.h"
#include "CtfManager.h"
#include "WebManager.h"

// Configuración de pines para ESP8266 (NodeMCU / WeMos D1 Mini)
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES   4    // Número de módulos en cascada
#define DATA_PIN      13   // D7 (MOSI)
#define CLK_PIN       14   // D5 (SCK)
#define CS_PIN        15   // D8 (CS / LOAD)

const char* ssidAP = "LED-CTF-Reto";

DisplayManager displayMgr(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
CtfManager ctfMgr;
WebManager webMgr(ssidAP, &displayMgr, &ctfMgr);

void setup() {
  Serial.begin(115200);

  displayMgr.begin();  // EEPROM.begin(2048), matriz y configuración LED
  ctfMgr.begin();      // bloque CTF en EEPROM (imprime la clave admin por Serial)
  webMgr.begin();      // AP, portal cautivo y rutas HTTP

  Serial.println("LED CTF iniciado correctamente.");
}

void loop() {
  webMgr.handleClients();
  displayMgr.update();

  // Recuperación de la clave admin si se olvida: RESET_PASS por Serial.
  static char comando[32];
  static uint8_t longitud = 0;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      comando[longitud] = '\0';
      if (strcmp(comando, "RESET_PASS") == 0) {
        ctfMgr.resetPassword();
      } else if (comando[0] != '\0') {
        Serial.println("[CTF] Comando desconocido.");
      }
      longitud = 0;
    } else if (longitud < sizeof(comando) - 1) {
      comando[longitud++] = c;
    }
  }
}
