#pragma once

#include <Arduino.h>
#include "battery_monitor.h"

#define REGULAR_SLEEP_MIN            60
#define VERY_LOW_BATTERY_SLEEP_MIN   30
#define LOW_BATTERY_SLEEP_MIN        10

void handleBatterySleep(BatteryState state);
void handleBatterySleepOK();