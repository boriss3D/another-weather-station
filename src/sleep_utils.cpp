#include "sleep_utils.h"

void handleBatterySleep(BatteryState state) {
  if (state == BATTERY_OK) return;

  if (state == BATTERY_CRITICAL) esp_deep_sleep_start();

  uint64_t sleepSec = (state == BATTERY_VERY_LOW)
                    ? VERY_LOW_BATTERY_SLEEP_MIN * 60ULL
                    : LOW_BATTERY_SLEEP_MIN * 60ULL;

  esp_sleep_enable_timer_wakeup(sleepSec * 1000000ULL);
  esp_deep_sleep_start();
}

void handleBatterySleepOK() {
  esp_sleep_enable_timer_wakeup(REGULAR_SLEEP_MIN * 60ULL * 1000000ULL);
  esp_deep_sleep_start();
}