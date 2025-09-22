#pragma once

#include <Arduino.h>
#include "config.h"

#define CRIT_LOW_BATTERY_VOLTAGE     3300
#define VERY_LOW_BATTERY_VOLTAGE     3450
#define LOW_BATTERY_VOLTAGE          3600

enum BatteryState {
  BATTERY_OK,
  BATTERY_LOW,
  BATTERY_VERY_LOW,
  BATTERY_CRITICAL
};

BatteryState checkBattery(uint32_t& voltageMv);