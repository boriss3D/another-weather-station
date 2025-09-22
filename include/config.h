#pragma once

#define WIFI_SSID "<YOUR_WIFI_SSID>"
#define WIFI_PASSWORD "<YOUR_WIFI_PASSWORD>"

// Пин для измерения напряжения батареи
#define BATTERY_ADC_PIN A2

// Настройки сна
#define SLEEP_START_HOUR 0
#define SLEEP_END_HOUR 6

#define API_URL_TIME "https://api.ipgeolocation.io/timezone?apiKey="
#define API_KEY_TIME "<YOUR_TIME_API_KEY>"
#define LAT_TIME "59.417579489647395"
#define LON_TIME "24.722286880120276"

#define API_URL_WEATHER "https://api.openweathermap.org/data/3.0/onecall"
#define API_KEY_WEATHER "<YOUR_WEATHER_API_KEY>"
#define LAT_WEATHER "59.417579489647395"
#define LON_WEATHER "24.722286880120276"
#define UNITS "metric"
#define LANG "ru"
#define EXCLUDE "minutely,alerts"

// Настройки I2C для датчика BME280
#define I2C_SDA 17
#define I2C_SCL 16
#define SENSOR_PWR 4

// Настройки дисплея
#define BUSY_PIN 14
#define RST_PIN 21
#define DC_PIN 22
#define CS_PIN 13
#define SCK_PIN 18
#define MOSI_PIN 23
#define PWR_PIN 26

// Название города
#define TOWN_NAME "Таллин"