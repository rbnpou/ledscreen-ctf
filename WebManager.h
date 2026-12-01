#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <ArduinoJson.h>
#include "DisplayManager.h"
#include "CtfManager.h"

class WebManager {
  private:
    ESP8266WebServer server;
    DNSServer dnsServer;
    DisplayManager* displayManager;
    CtfManager* ctfManager;
    const char* ssid;

    void setupRoutes();
    void redirectToPortal();
    bool requireAuth();

    static void sanitizarNick(const char* in, char* out, size_t len);
    static void sanitizarMsg(const char* in, char* out, size_t len);

  public:
    WebManager(const char* ssid, DisplayManager* dispMgr, CtfManager* ctfMgr);
    void begin();
    void handleClients();
};

#endif
