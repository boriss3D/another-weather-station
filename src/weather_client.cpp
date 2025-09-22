#include "weather_client.h"

WeatherData WeatherClient::getWeatherData() {
    std::string response = makeRequest();
    return parseWeatherData(response);
}

std::string WeatherClient::makeRequest() {
    HTTPClient http;
    String url = String(API_URL_WEATHER) + "?lat=" + LAT_WEATHER + "&lon=" + LON_WEATHER + 
                 "&appid=" + API_KEY_WEATHER + "&units=" + UNITS + "&lang=" + LANG + 
                 "&exclude=" + EXCLUDE;

    std::string payload;
    try {
        http.begin(url);
        int httpCode = http.GET();
        
        if (httpCode == 200) payload = http.getString().c_str();
    }
    catch (const std::exception& e) {
        Serial.println(e.what());
    }

    http.end();
    return payload;
}

WeatherData WeatherClient::parseWeatherData(const std::string& jsonData) {
    WeatherData weatherData;

    try {
        StaticJsonDocument<1024> filter;

        filter["current"]["dt"] = true;
        filter["current"]["sunrise"] = true;
        filter["current"]["sunset"] = true;
        filter["current"]["temp"] = true;
        filter["current"]["feels_like"] = true;
        filter["current"]["pressure"] = true;
        filter["current"]["humidity"] = true;
        filter["current"]["visibility"] = true;
        filter["current"]["wind_speed"] = true;
        filter["current"]["weather"][0]["description"] = true;
        filter["current"]["weather"][0]["icon"] = true;
        filter["current"]["description"] = true;

        filter["daily"][0]["dt"] = true;
        filter["daily"][0]["temp"]["min"] = true;
        filter["daily"][0]["temp"]["max"] = true;
        filter["daily"][0]["weather"][0]["icon"] = true;
        filter["daily"][0]["rain"] = true;
        filter["daily"][0]["snow"] = true;

        filter["hourly"][0]["dt"] = true;
        filter["hourly"][0]["temp"] = true;
        filter["hourly"][0]["rain"]["1h"] = true;
        filter["hourly"][0]["snow"]["1h"] = true;

        std::unique_ptr<DynamicJsonDocument> doc(new DynamicJsonDocument(21504));

        DeserializationError error = deserializeJson(*doc, jsonData, DeserializationOption::Filter(filter));
        if (error) {
            return weatherData;
        }

        const JsonObject current = (*doc)["current"];
        weatherData.current.date = current["dt"].as<long>();
        weatherData.current.sunrise = current["sunrise"].as<long>();
        weatherData.current.sunset = current["sunset"].as<long>();
        weatherData.current.temperature = current["temp"].as<int>();
        weatherData.current.feels_like = current["feels_like"].as<int>();
        weatherData.current.pressure = static_cast<int>(current["pressure"].as<int>() * 0.750062);
        weatherData.current.humidity = current["humidity"].as<int>();
        weatherData.current.visibility = current["visibility"].as<int>();
        weatherData.current.wind_speed = current["wind_speed"].as<int>();
        weatherData.current.weather_icon = current["weather"][0]["icon"].as<const char*>();
        weatherData.current.description = current["weather"][0]["description"].as<const char*>();

        size_t dailyCount = std::min(static_cast<size_t>(5), (*doc)["daily"].size());
        weatherData.daily.reserve(dailyCount);

        for (size_t i = 0; i < dailyCount; ++i) {
            const JsonObject day = (*doc)["daily"][i];
            DailyForecast dailyForecast;
            dailyForecast.date = day["dt"].as<long>();
            dailyForecast.icon = day["weather"][0]["icon"].as<const char*>();
            dailyForecast.min_temp = day["temp"]["min"].as<int>();
            dailyForecast.max_temp = day["temp"]["max"].as<int>();
            dailyForecast.precipitation_sum = (day["rain"] | 0.0f) + (day["snow"] | 0.0f);
            
            weatherData.daily.push_back(std::move(dailyForecast));
        }

        size_t hourlyCount = std::min(static_cast<size_t>(25), (*doc)["hourly"].size());
        weatherData.hourly.reserve(hourlyCount);

        for (size_t i = 0; i < hourlyCount; ++i) {
            const JsonObject hour = (*doc)["hourly"][i];
            HourlyForecast hourlyForecast;
            hourlyForecast.date = hour["dt"].as<long>();
            hourlyForecast.temp = hour["temp"].as<float>();
            hourlyForecast.precipitation_1h_sum = (hour["rain"]["1h"] | 0.0f) + (hour["snow"]["1h"] | 0.0f);

            weatherData.hourly.push_back(std::move(hourlyForecast));
        }
    }
    catch (const std::exception& e) {
        Serial.println(e.what());
    }
    return weatherData;
}