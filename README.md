# Another Weather Station using a ESP32

A weather station project for ESP32 with an e-paper display, written in C++ using PlatformIO and Arduino framework. The device fetches weather and time data from online APIs, displays current and forecast information, and monitors battery and environmental conditions.

![Station](station.jpg)

[STL files on printables.com](https://www.printables.com/model/1083055-another-weather-station-using-a-esp32)

## Features

- Fetches current weather and 5-day forecast from OpenWeatherMap
- Displays sunrise, sunset, wind speed, humidity, pressure, visibility, and temperature
- Shows battery voltage and sensor readings (temperature, humidity)
- Automatic sleep mode during configurable hours to save power
- Uses BME280 sensor for local temperature and humidity
- E-paper display with custom icons and fonts
- Wi-Fi connection management

## Hardware Requirements

- ESP32 board (tested on DFRobot FireBeetle 2 ESP32-E)
- 7.5" e-paper display (GxEPD2_750_GDEY075T7)
- BME280 temperature/humidity sensor
- Battery (with voltage measurement support)
- Optional: additional sensors

## Getting Started

### 1. Clone the Repository

Clone project.

### 2. Configure API Keys and Wi-Fi
Edit include/config.h:

Set your Wi-Fi SSID and password
Add your OpenWeatherMap and Time API keys
### 3. Install PlatformIO
Install PlatformIO for VSCode or as a CLI tool.

### 4. Install Dependencies
Dependencies are managed via platformio.ini and will be installed automatically.

### 5. Build and Upload
Connect your ESP32 board and run:

Or use the PlatformIO extension in VSCode.

### File Structure
src/ — Main source code
include/ — Header files and icon bitmaps
lib/ — Optional libraries(optional)
test/ — Unit tests (optional)
platformio.ini — PlatformIO project configuration

### Customization
Change sleep hours in include/config.h with SLEEP_START_HOUR and SLEEP_END_HOUR
Modify display layout and icons in src/display_manager.cpp and include/icons.h

License
MIT License. See LICENSE for details.