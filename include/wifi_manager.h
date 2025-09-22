#pragma once

#include <WiFi.h>
#include "esp_wifi.h"
#include "config.h"

class WiFiManager {
public:

    WiFiManager(const char* ssid, const char* password, uint16_t connectionTimeout = 20000);
    
    bool connect();
    bool isConnected() const;
    void disconnect();
    
private:
    const char* _ssid;
    const char* _password;
    const uint16_t _connectionTimeout; // таймаут в миллисекундах
};
