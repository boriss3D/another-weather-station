#pragma once

#include <Wire.h>
#include <Adafruit_BME280.h>
#include "config.h"

bool initSensor();
float readTemperature();
float readHumidity();
void shutdownSensor();