#pragma once

#include <map>
#include <string>

class WeatherIconManager {
public:
    static const unsigned char* getIcon(const std::string& condition);
};