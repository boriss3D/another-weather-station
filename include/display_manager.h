#pragma once

#include <GxEPD2_BW.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "config.h"
#include "weather_data.h"
#include "utils.h"
#include "weather_icon_manager.h"
#include "time_data.h"
#include "icons.h"

class DisplayManager {
private:

    static const int WEATHER_NOW_X = 10;
    static const int WEATHER_NOW_Y = 7;
    static const int WEATHER_NOW_W = 280;
    static const int WEATHER_NOW_H = 150;
    static const int WEATHER_ICON_SIZE = 128;

    static const int CITY_BLOCK_X = 800;
    static const int CITY_BLOCK_Y = 10;

    static const int INFO_BLOCK_X = 50;
    static const int INFO_BLOCK_Y = 220;
    static const int INFO_BLOCK_W = 600;
    static const int INFO_BLOCK_H = 120;
    static const int INFO_ICON_SIZE = 32;

    static const int FORECAST_X = 285;
    static const int FORECAST_Y = 80;
    static const int FORECAST_W = 500;
    static const int FORECAST_H = 130;
    static const int FORECAST_ICON_SIZE = 45;

    static const int GRAPH_X = 287;
    static const int GRAPH_Y = 200;
    static const int GRAPH_W = 490;
    static const int GRAPH_H = 260;

    static const int STATUS_X = 10;
    static const int STATUS_Y = 450;
    static const int STATUS_W = 780;
    static const int STATUS_H = 20;

    GxEPD2_BW<GxEPD2_750_GDEY075T7, GxEPD2_750_GDEY075T7::HEIGHT> display;
    U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

    void drawCurrentWeather(int temp, int feelsLike, const std::string& condition, const std::string& description);
    void drawIcon(int x, int y, int size, const unsigned char* icon);
    void drawCityAndDate(const std::string city, const std::string date);
    void drawFiveDayForecast(const std::vector<DailyForecast>& daily, const TimeData& timeData);
    void draw24HourGraph(const std::vector<HourlyForecast>& hourly, const TimeData& timeData);
    void drawDottedLine(int x1, int y1, int x2, int y2, int dotSpacing);
    void drawStatusBar(const std::string lastUpdate, uint32_t batteryVoltage);
    void drawInfoBlocks(
    const std::string sunrise,
    const std::string sunset,
    float windSpeed,
    int humidity,
    int visibility,
    int pressure,
    float bmeTemp,
    int bmeHumidity);
    
public:
    DisplayManager();
    void begin();
    void update(const WeatherData& weatherData, const TimeData& timeData, uint32_t batteryVoltage, float temp, float humidity);
};