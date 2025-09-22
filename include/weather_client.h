#pragma once

#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Arduino.h>
#include "weather_data.h"
#include "config.h"

class WeatherClient {
public:
    WeatherData getWeatherData();
    
private:
    std::string makeRequest();
    WeatherData parseWeatherData(const std::string& jsonData);
};