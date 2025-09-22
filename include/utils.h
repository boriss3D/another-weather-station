#pragma once

#include <string>
#include "display_manager.h"
#include "time_data.h"

std::string capitalizeFirst(const std::string &text);
std::string getCurrentDate(const TimeData& timeData);
std::string getDayOfWeek(const std::string& dateTimeTxt);
std::string getMonth(int monthNum);
std::string convertTimestampToDayOfWeek(long timestamp, int timezoneOffsetHours);
std::string convertTimestampToHours(long timestamp, int timezoneOffsetHours);
std::string convertTimestampToTime(long timestamp, int timezoneOffsetHours);