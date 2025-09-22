#include "battery_monitor.h"

static const float REFERENCE_VOLTAGE = 3.3f;
static const int ADC_RESOLUTION = 4095;
static const float VOLTAGE_DIVIDER_RATIO = 2.156f;

uint32_t readBatteryVoltage() {
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  int raw = analogRead(BATTERY_ADC_PIN);
  float voltage = raw * REFERENCE_VOLTAGE / ADC_RESOLUTION * VOLTAGE_DIVIDER_RATIO;
  return static_cast<uint32_t>(voltage * 1000);
}

BatteryState checkBattery(uint32_t& voltageMv) {
  voltageMv = readBatteryVoltage();

  if (voltageMv <= CRIT_LOW_BATTERY_VOLTAGE) return BATTERY_CRITICAL;
  if (voltageMv <= VERY_LOW_BATTERY_VOLTAGE) return BATTERY_VERY_LOW;
  if (voltageMv <= LOW_BATTERY_VOLTAGE) return BATTERY_LOW;

  return BATTERY_OK;
}