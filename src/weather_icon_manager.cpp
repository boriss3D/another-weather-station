#include "weather_icon_manager.h"
#include "icons.h"

namespace {
const std::map<std::string, const unsigned char*> iconMap = {
    {"01d", epd_bitmap_01d}, {"01n", epd_bitmap_01n},
    {"02d", epd_bitmap_02d}, {"02n", epd_bitmap_02n},
    {"03d", epd_bitmap_03d}, {"03n", epd_bitmap_03n},
    {"04d", epd_bitmap_04d}, {"04n", epd_bitmap_04n},
    {"09d", epd_bitmap_09d}, {"09n", epd_bitmap_09n},
    {"10d", epd_bitmap_10d}, {"10n", epd_bitmap_10n},
    {"11d", epd_bitmap_11d}, {"11n", epd_bitmap_11n},
    {"13d", epd_bitmap_13d}, {"13n", epd_bitmap_13n},
    {"50d", epd_bitmap_50d}, {"50n", epd_bitmap_50n}
};
}

const unsigned char* WeatherIconManager::getIcon(const std::string& condition) {
    auto it = iconMap.find(condition);
    return it != iconMap.end() ? it->second : nullptr;
}