#pragma once

#include <string>
#include <vector>

struct CurrentWeather {
    long date;
    long sunrise;
    long sunset;
    int temperature;
    int feels_like;
    int pressure;
    int humidity; 
    int visibility;
    int wind_speed;
    std::string weather_icon;
    std::string updateTime;
    std::string description;
};

struct DailyForecast {
    long date;
    std::string icon;
    int min_temp;
    int max_temp;
    float precipitation_sum;
};

struct HourlyForecast {
    long date;
    float temp;
    float precipitation_1h_sum;
};

struct WeatherData {
    CurrentWeather current;
    std::vector<DailyForecast> daily;
    std::vector<HourlyForecast> hourly;
};