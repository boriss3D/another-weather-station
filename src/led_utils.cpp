#include "led_utils.h"

void disableBuiltinLED() {
  if (LED_BUILTIN < GPIO_NUM_0 || LED_BUILTIN > GPIO_NUM_MAX) return;

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  gpio_hold_en(static_cast<gpio_num_t>(LED_BUILTIN));
  gpio_deep_sleep_hold_en();
}