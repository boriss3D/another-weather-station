#pragma once

#include <Arduino.h>

struct TimeData {
    boolean is_dst;
    int timezone_offset;
    int timezone_offset_with_dst;
    int day;
    int hour;
    int minute;
    std::string dayOfWeek;
    int month;
};