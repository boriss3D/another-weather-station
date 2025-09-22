#include "display_manager.h"

DisplayManager::DisplayManager()
    : display(GxEPD2_750_GDEY075T7(CS_PIN, DC_PIN, RST_PIN, BUSY_PIN))
{
    u8g2Fonts = U8G2_FOR_ADAFRUIT_GFX();
}

void DisplayManager::begin() {
    try {
        pinMode(PWR_PIN, OUTPUT);
        digitalWrite(PWR_PIN, HIGH);
        delay(200);
        
        SPI.end();
        SPI.begin(SCK_PIN, -1, MOSI_PIN, CS_PIN);
        
        display.init(115200, true, 2, false);
        
        display.setRotation(0);
        display.setFullWindow();
    
        u8g2Fonts.begin(display);
        u8g2Fonts.setForegroundColor(GxEPD_BLACK);
        u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    }
    catch (const std::exception& e) {
        digitalWrite(PWR_PIN, LOW);
        delay(200);
        throw;
    }
}

void DisplayManager::update(const WeatherData& weatherData, const TimeData& timeData, uint32_t batteryVoltage, float temp, float humidity) {
    try {
        display.firstPage();
        do {
            drawCurrentWeather(
                weatherData.current.temperature,
                weatherData.current.feels_like,
                weatherData.current.weather_icon,
                weatherData.current.description
            );

            drawCityAndDate(
                TOWN_NAME,
                getCurrentDate(timeData)
            );

            drawFiveDayForecast(weatherData.daily, timeData);

            draw24HourGraph(weatherData.hourly, timeData);

            drawStatusBar(
                convertTimestampToTime(weatherData.current.date, timeData.timezone_offset),
                batteryVoltage
            );

            drawInfoBlocks(
                convertTimestampToTime(weatherData.current.sunrise, timeData.timezone_offset),
                convertTimestampToTime(weatherData.current.sunset, timeData.timezone_offset),
                weatherData.current.wind_speed,
                weatherData.current.humidity,
                weatherData.current.visibility,
                weatherData.current.pressure,
                temp,
                humidity
            );

        } while (display.nextPage());

        display.powerOff();
        digitalWrite(PWR_PIN, LOW);
        delay(200);     
    }
    catch (const std::exception& e) {
        digitalWrite(PWR_PIN, LOW);
        delay(200);
        throw;
    }
}

void DisplayManager::drawCurrentWeather(int temp, int feelsLike, const std::string& condition, const std::string& description) {

    u8g2Fonts.setFont(u8g2_font_logisoso50_tf);
    std::string tempStr = std::to_string(temp) + "°";
    u8g2Fonts.setCursor(WEATHER_NOW_X + 165, WEATHER_NOW_Y + 100);
    u8g2Fonts.print(tempStr.c_str());
    int tempStrWidth = u8g2Fonts.getUTF8Width(tempStr.c_str());

    u8g2Fonts.setFont(u8g2_font_logisoso24_tf);
    const char* unit = "C";
    u8g2Fonts.setCursor(WEATHER_NOW_X + 165 + tempStrWidth + 5, WEATHER_NOW_Y + 70);
    u8g2Fonts.print(unit);
    int unitWidth = u8g2Fonts.getUTF8Width(unit);

    u8g2Fonts.setFont(u8g2_font_10x20_t_cyrillic);
    std::string feelsLikeStr = "Ощущается " + std::to_string(feelsLike);
    int feelsLikeStrWidth = u8g2Fonts.getUTF8Width(feelsLikeStr.c_str());
    int feelsLikeX = WEATHER_NOW_X + 165 + (tempStrWidth + unitWidth) / 2 - feelsLikeStrWidth / 2;
    int feelsLikeY = WEATHER_NOW_Y + 130;
    u8g2Fonts.setCursor(feelsLikeX, feelsLikeY);
    u8g2Fonts.print(feelsLikeStr.c_str());
    u8g2Fonts.setFont(u8g2_font_logisoso16_tf);
    u8g2Fonts.print("°");

    u8g2Fonts.setFont(u8g2_font_10x20_t_cyrillic);
    std::string displayDescription = capitalizeFirst(description);
    int descriptionWidth = u8g2Fonts.getUTF8Width(description.c_str());
    int descriptionX = feelsLikeX + (feelsLikeStrWidth - descriptionWidth) / 2;
    int descriptionY = WEATHER_NOW_Y + 25;
    u8g2Fonts.setCursor(descriptionX, descriptionY);
    u8g2Fonts.print(displayDescription.c_str());

    const unsigned char* icon = WeatherIconManager::getIcon(condition);
    if (icon) drawIcon(WEATHER_NOW_X + 5, WEATHER_NOW_Y + 20, WEATHER_ICON_SIZE, icon);
}

void DisplayManager::drawIcon(int x, int y, int size, const unsigned char* icon) {
    if (icon) display.drawBitmap(x, y, icon, size, size, GxEPD_BLACK);
}

void DisplayManager::drawCityAndDate(const std::string city, const std::string date) {

    u8g2Fonts.setFont(u8g2_font_inr27_t_cyrillic);
    int cityWidth = u8g2Fonts.getUTF8Width(city.c_str());
    u8g2Fonts.setCursor(CITY_BLOCK_X - 10 - cityWidth, CITY_BLOCK_Y + 30);
    u8g2Fonts.print(city.c_str());

    u8g2Fonts.setFont(u8g2_font_10x20_t_cyrillic);
    int dateWidth = u8g2Fonts.getUTF8Width(date.c_str());
    u8g2Fonts.setCursor(CITY_BLOCK_X - 10 - dateWidth, CITY_BLOCK_Y + 50);
    u8g2Fonts.print(date.c_str());
}

void DisplayManager::drawFiveDayForecast(const std::vector<DailyForecast>& daily, const TimeData& timeData) {
    
    const int blockWidth = FORECAST_W / 5;
    const int blockHeight = FORECAST_H;

    for (int i = 0; i < 5; i++) {

        int x = FORECAST_X + (i * blockWidth);
        int y = FORECAST_Y + (blockHeight);

        u8g2Fonts.setFont(u8g2_font_cu12_t_cyrillic);

        std::string dayOfTheWeek = convertTimestampToDayOfWeek(daily[i].date, timeData.timezone_offset);

        int weekDayWidth = u8g2Fonts.getUTF8Width(dayOfTheWeek.c_str());
        u8g2Fonts.setCursor(x + 25 - (weekDayWidth - FORECAST_ICON_SIZE) / 2, y - 110);
        u8g2Fonts.print(dayOfTheWeek.c_str());

        u8g2Fonts.setFont(u8g2_font_6x13_tf); 
        std::string tempStrMinMax = std::to_string(int(daily[i].min_temp)) + "°/" + std::to_string(int(daily[i].max_temp)) + "°";
        int minMaxWidth = u8g2Fonts.getUTF8Width(tempStrMinMax.c_str());
        u8g2Fonts.setCursor(x + 25 - (minMaxWidth - FORECAST_ICON_SIZE) / 2, y - 35);
        u8g2Fonts.print(tempStrMinMax.c_str());

        u8g2Fonts.setFont(u8g2_font_cu12_t_cyrillic);
        std::string tempStrPre = std::to_string(int(daily[i].precipitation_sum)) + "мм";
        int preMaxWidth = u8g2Fonts.getUTF8Width(tempStrPre.c_str());
        u8g2Fonts.setCursor(x + 25 - (preMaxWidth - FORECAST_ICON_SIZE) / 2, y - 20);
        u8g2Fonts.print(tempStrPre.c_str());

        if (daily[i].icon == "01d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_01d);
        } else if (daily[i].icon == "01n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_01n);
        } else if (daily[i].icon == "02d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_02d);
        } else if (daily[i].icon == "02n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_02n);
        } else if (daily[i].icon == "03d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_03d);
        } else if (daily[i].icon == "03n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_03n);
        } else if (daily[i].icon == "04d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_04d);
        } else if (daily[i].icon == "04n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_04n);
        } else if (daily[i].icon == "09d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_09d);
        } else if (daily[i].icon == "09n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_09n);
        } else if (daily[i].icon == "10d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_10d);
        } else if (daily[i].icon == "10n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_10n);
        } else if (daily[i].icon == "11d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_11d);
        } else if (daily[i].icon == "11n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_11n);
        } else if (daily[i].icon == "13d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_13d);
        } else if (daily[i].icon == "13n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_13n);
        } else if (daily[i].icon == "50d") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_50d);
        } else if (daily[i].icon == "50n") {
            drawIcon(x + 25, y - 100, FORECAST_ICON_SIZE, epd_bitmap_small_50n);
        }
    }
}

void DisplayManager::draw24HourGraph(const std::vector<HourlyForecast>& hourly, const TimeData& timeData) {
    if (hourly.size() < 24) {
        return;
    }

    float minTemp = hourly[0].temp;
    float maxTemp = hourly[0].temp;
    for (const auto& forecast : hourly) {
        if (forecast.temp < minTemp) minTemp = forecast.temp;
        if (forecast.temp > maxTemp) maxTemp = forecast.temp;
    }

    minTemp = floor(minTemp / 5) * 5 - 5;
    maxTemp = ceil(maxTemp / 5) * 5 + 10;

    float maxPrecip = 0.0f;
    for (const auto& forecast : hourly) {
        if (forecast.precipitation_1h_sum > maxPrecip) maxPrecip = forecast.precipitation_1h_sum;
    }

    if (maxPrecip < 5) maxPrecip = 5;
    else maxPrecip = ceil(maxPrecip / 5) * 5 + 1;

    const int margin = 30;
    const int graphWidth = GRAPH_W - (2 * margin);
    const int graphHeight = GRAPH_H - (2 * margin);

    display.drawLine(
        GRAPH_X + margin, GRAPH_Y + GRAPH_H - margin,
        GRAPH_X + GRAPH_W - margin + 5, GRAPH_Y + GRAPH_H - margin,
        GxEPD_BLACK
    );

    const float xStep = graphWidth / 23.0;  

    const float precipScale = graphHeight / maxPrecip;
    const int barWidth = xStep * 0.8;
    const int lineSpacing = 3;
    for (int i = 0; i < 24; i++) {
        int barHeight = hourly[i].precipitation_1h_sum * precipScale;
        int x = GRAPH_X + margin + (i * xStep) - (barWidth / 2);
        int y = GRAPH_Y + GRAPH_H - margin - barHeight;
       
        for (int h = 0; h < barHeight; h += lineSpacing) {
            display.drawLine(x, y + h, x + barWidth, y + h, GxEPD_BLACK);
        }
    } 

    const float tempScale = graphHeight / (maxTemp - minTemp);
    for (int i = 0; i < 23; i++) {
        int x1 = GRAPH_X + margin + (i * xStep);
        int y1 = GRAPH_Y + GRAPH_H - margin - ((hourly[i].temp - minTemp) * tempScale);
        int x2 = GRAPH_X + margin + ((i + 1) * xStep);
        int y2 = GRAPH_Y + GRAPH_H - margin - ((hourly[i + 1].temp - minTemp) * tempScale);

        display.drawLine(x1, y1, x2, y2, GxEPD_BLACK);
    }

    u8g2Fonts.setFont(u8g2_font_6x13_tf);

    for (int i = 0; i < 24; i += 3) {

        std::string hour = convertTimestampToHours(hourly[i].date, timeData.timezone_offset);

        int x = GRAPH_X + margin + (i * xStep);
        u8g2Fonts.setCursor(x - 5, GRAPH_Y + GRAPH_H - margin + 15);
        u8g2Fonts.print(hour.c_str());
    }

    for (int t = floor(minTemp); t <= ceil(maxTemp); t += 5) {
        int y = GRAPH_Y + GRAPH_H - margin - ((t - minTemp) * tempScale);

        if(t > floor(minTemp))
            drawDottedLine(
            GRAPH_X + margin, y,
            GRAPH_X + GRAPH_W - margin + 5, y,
            5);

        char tempStr[5];
        snprintf(tempStr, sizeof(tempStr), "%d°", t);
        u8g2Fonts.setCursor(GRAPH_X, y + 5);
        u8g2Fonts.print(tempStr);
    }

    u8g2Fonts.setFont(u8g2_font_cu12_t_cyrillic);
    for (float t = 0; t <= maxPrecip; t += (maxPrecip <= 5) ? 1 : ceil(maxPrecip / 5)) {
        int y = GRAPH_Y + GRAPH_H - margin - (t * precipScale);
        char precipStr[10];
        snprintf(precipStr, sizeof(precipStr), "%.0fмм", t);
        u8g2Fonts.setCursor(GRAPH_X + 475, y + 5);
        u8g2Fonts.print(precipStr);
    }
}

void DisplayManager::drawDottedLine(int x1, int y1, int x2, int y2, int dotSpacing) {
  int totalLength = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
  float angle = atan2(y2 - y1, x2 - x1);

  for (int i = 0; i <= totalLength; i += dotSpacing) {
    int dotX = x1 + cos(angle) * i;
    int dotY = y1 + sin(angle) * i;
    display.drawPixel(dotX, dotY, GxEPD_BLACK);
  }
}

void DisplayManager::drawStatusBar(const std::string lastUpdate, uint32_t voltage) {
    
    u8g2Fonts.setFont(u8g2_font_6x13_t_cyrillic);
    u8g2Fonts.setCursor(STATUS_X + 5, STATUS_Y + 15);
    u8g2Fonts.print("Обновлено: ");
    u8g2Fonts.print(lastUpdate.c_str());
    u8g2Fonts.setCursor(STATUS_X + 155, STATUS_Y + 15);
    u8g2Fonts.print("Напряжение: ");
    u8g2Fonts.print(voltage / 1000.0, 2);
    u8g2Fonts.print(" В");
}

void DisplayManager::drawInfoBlocks(
    const std::string sunrise,
    const std::string sunset,
    float windSpeed,
    int humidity,
    int visibility,
    int pressure,
    float bmeTemp,
    int bmeHumidity
) {

    const int blockWidth = INFO_BLOCK_W / 4;
    const int blockHeight = INFO_BLOCK_H / 2;

    u8g2Fonts.setFont(u8g2_font_cu12_t_cyrillic);

    struct InfoBlock {
        const char* title;
        char value[20];
    };

    InfoBlock blocks[8] = {
        {"Восход", ""},
        {"Влажность", ""},
        {"Ветер", ""},
        {"Температура", ""},
        {"Закат", ""},
        {"Давление", ""},
        {"Видимость", ""},
        {"Влажность", ""}
    };

    strncpy(blocks[0].value, sunrise.c_str(), 19);
    snprintf(blocks[1].value, 19, "%d%%", humidity);
    snprintf(blocks[2].value, 19, "%.1f м/с", windSpeed);
    snprintf(blocks[3].value, 19, "%.1f°", bmeTemp);
    strncpy(blocks[4].value, sunset.c_str(), 19);
    snprintf(blocks[5].value, 19, "%d мм", pressure);
    snprintf(blocks[6].value, 19, "%d км", visibility / 1000);
    snprintf(blocks[7].value, 19, "%d%%", bmeHumidity);

    for (int i = 0; i < 8; i++) {
        int row = i % 4;
        int col = i / 4;
        int x = INFO_BLOCK_X + (col * blockWidth);
        int y = INFO_BLOCK_Y + (row * blockHeight);

        u8g2Fonts.setCursor(x + 5, y + 15);
        u8g2Fonts.print(blocks[i].title);

        u8g2Fonts.setCursor(x + 5, y + 35);
        u8g2Fonts.print(blocks[i].value);

        if (i == 0) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_sunrise);
        } else if (i == 1) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_humidity);
        } else if (i == 2) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_wind);
        } else if (i == 3) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_home_temp);
        } else if (i == 4) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_sunset);
        } else if (i == 5) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_pressure);
        } else if (i == 6) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_visibility);
        } else if (i == 7) {
            drawIcon(x - 40, y + 5, INFO_ICON_SIZE, epd_bitmap_home_humidity);
        }
    }
}