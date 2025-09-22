#include "utils.h"

std::string capitalizeFirst(const std::string &text) {
    if (text.empty()) return text;

    std::string result = text;

    if ((unsigned char)result[0] >= 'a' && (unsigned char)result[0] <= 'z') {
        result[0] = result[0] - 'a' + 'A';
        return result;
    }

    unsigned char c0 = (unsigned char)result[0];
    unsigned char c1 = (unsigned char)result[1];
    if (c0 == 0xD0 && c1 >= 0xB0 && c1 <= 0xBF) {
        result[1] = c1 - 0x20;
    } else if (c0 == 0xD1 && c1 >= 0x80 && c1 <= 0x8F) {
        result[0] = 0xD0;
        result[1] = c1 + 0x20;
    } else if (c0 == 0xD1 && c1 == 0x91) {
        result[0] = 0xD0;
        result[1] = 0x81;
    }

    return result;
}

std::string getCurrentDate(const TimeData& timeData) {
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "%s, %d %s",
            getDayOfWeek(timeData.dayOfWeek).c_str(),
            timeData.day,
            getMonth(timeData.month).c_str());

    return std::string(buffer);
}

std::string getDayOfWeek(const std::string& dateTimeTxt) {
   if (dateTimeTxt.find("Mon") != std::string::npos) return "Понедельник";
   else if (dateTimeTxt.find("Tue") != std::string::npos) return "Вторник";
   else if (dateTimeTxt.find("Wed") != std::string::npos) return "Среда";
   else if (dateTimeTxt.find("Thu") != std::string::npos) return "Четверг";
   else if (dateTimeTxt.find("Fri") != std::string::npos) return "Пятница";
   else if (dateTimeTxt.find("Sat") != std::string::npos) return "Суббота";
   else if (dateTimeTxt.find("Sun") != std::string::npos) return "Воскресенье";
   else return dateTimeTxt;
}

std::string getMonth(int monthNum) {
    switch (monthNum) {
        case 1: return "Январь";
        case 2: return "Февраль";
        case 3: return "Март";
        case 4: return "Апрель";
        case 5: return "Май";
        case 6: return "Июнь";
        case 7: return "Июль";
        case 8: return "Август";
        case 9: return "Сентябрь";
        case 10: return "Октябрь";
        case 11: return "Ноябрь";
        case 12: return "Декабрь";
        default: return "Неизвестный месяц";
    }
}

std::string convertTimestampToDayOfWeek(long timestamp, int timezoneOffsetHours) {
   struct tm timeinfo;
   time_t rawtime = static_cast<time_t>(timestamp + timezoneOffsetHours * 3600);
   localtime_r(&rawtime, &timeinfo);
   
   const char* daysOfWeek[] = {
       "Воскресенье", "Понедельник", "Вторник", "Среда",
       "Четверг", "Пятница", "Суббота"
   };
   
   int dayIndex = timeinfo.tm_wday;
   return std::string(daysOfWeek[dayIndex]);
}

std::string convertTimestampToHours(long timestamp, int timezoneOffsetHours) {
   struct tm timeinfo;
   time_t rawtime = static_cast<time_t>(timestamp + timezoneOffsetHours * 3600);
   localtime_r(&rawtime, &timeinfo);
   
   char timeStr[6];
   strftime(timeStr, sizeof(timeStr), "%H", &timeinfo);
   return std::string(timeStr);
}

std::string convertTimestampToTime(long timestamp, int timezoneOffsetHours) {
    struct tm timeinfo;
    time_t rawtime = static_cast<time_t>(timestamp + timezoneOffsetHours * 3600);
    localtime_r(&rawtime, &timeinfo);
    
    char timeStr[6]; 
    strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
    return std::string(timeStr);
}