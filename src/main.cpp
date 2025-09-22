#include <Arduino.h>
#include "config.h"
#include "led_utils.h"
#include "wifi_manager.h"
#include "battery_monitor.h"
#include "sleep_utils.h"
#include "time_client.h"
#include "weather_client.h"
#include "sensor.h"
#include "weather_icon_manager.h"
#include "display_manager.h"

DisplayManager displayManager;

void setup() {

    disableBuiltinLED();

    uint32_t batteryVoltage = 0;
    BatteryState batteryState = checkBattery(batteryVoltage);

    handleBatterySleep(batteryState);

    std::unique_ptr<WiFiManager> wifiManager(new WiFiManager(WIFI_SSID, WIFI_PASSWORD));
    wifiManager->connect();

    TimeData timeData = TimeClient().getTimeData();
    
    if (timeData.hour >= SLEEP_START_HOUR && timeData.hour <= SLEEP_END_HOUR) {
        wifiManager->disconnect();
        handleBatterySleepOK();
    }

    float temp = 0.0f;
    float humidity = 0.0f;  
    if (initSensor()) {
        temp = readTemperature();
        humidity = readHumidity();
        shutdownSensor();
    }

    auto weatherData = WeatherClient().getWeatherData();
    
    wifiManager->disconnect();

    displayManager.begin();
    displayManager.update(weatherData, timeData, batteryVoltage, temp, humidity);

    handleBatterySleepOK();
}

void loop() {}