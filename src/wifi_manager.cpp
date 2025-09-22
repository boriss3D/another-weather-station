#include "wifi_manager.h"

WiFiManager::WiFiManager(const char* ssid, const char* password, uint16_t connectionTimeout)
    : _ssid(ssid)
    , _password(password)
    , _connectionTimeout(connectionTimeout) {
}

bool WiFiManager::connect() {
    if (isConnected()) {
        return true;
    }

    WiFi.mode(WIFI_STA);
    WiFi.begin(_ssid, _password);
    
    uint32_t startTime = millis();
    
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startTime > _connectionTimeout) {
            WiFi.disconnect();
            return false;
        }
        delay(500);
    }
    return true;
}

bool WiFiManager::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

void WiFiManager::disconnect() {
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    btStop();
    esp_wifi_stop();
}