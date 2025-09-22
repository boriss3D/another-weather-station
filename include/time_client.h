#pragma once

#include "time_data.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Arduino.h>
#include "config.h"


class TimeClient {
    public:
        TimeData getTimeData();

    private:
        std::string makeRequest();
        TimeData parseTimeData(const std::string& jsonData);
};