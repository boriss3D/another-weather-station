#include "time_client.h"

TimeData TimeClient::getTimeData() {
    std::string response = makeRequest();
    return parseTimeData(response);
}

std::string TimeClient::makeRequest() {
    HTTPClient http;
    String url = String(API_URL_TIME) + String(API_KEY_TIME) + "&lat=" + String(LAT_TIME) + "&long=" + String(LON_TIME);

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

TimeData TimeClient::parseTimeData(const std::string& jsonData) {
    TimeData timeData;

    try {
        StaticJsonDocument<1024> filter;

        filter["is_dst"] = true;
        filter["timezone_offset_with_dst"] = true;
        filter["timezone_offset"] = true;
        filter["date"] = true;
        filter["date_time_txt"] = true;
        filter["month"] = true;
        filter["time_24"] = true;

        std::unique_ptr<DynamicJsonDocument> doc(new DynamicJsonDocument(2048));

        DeserializationError error = deserializeJson(*doc, jsonData, DeserializationOption::Filter(filter));
        if (error) return timeData;

        if(timeData.is_dst) {
            timeData.timezone_offset = (*doc)["timezone_offset_with_dst"];
        } else {
            timeData.timezone_offset = (*doc)["timezone_offset"];
        }
        timeData.day = (*doc)["date"].as<String>().substring(8, 10).toInt();
        timeData.hour = (*doc)["time_24"].as<String>().substring(0, 2).toInt();
        timeData.minute = (*doc)["time_24"].as<String>().substring(3, 5).toInt();
        timeData.dayOfWeek = (*doc)["date_time_txt"].as<std::string>();
        timeData.month = (*doc)["month"].as<int>();
    }
    catch (const std::exception& e) {
        Serial.println(e.what());
    }
    return timeData;
}