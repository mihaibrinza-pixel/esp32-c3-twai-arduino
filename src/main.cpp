#include <Arduino.h>
#include "rgb_led_manager.h"
#include "can_manager.h"
#include "logger.h"
#include "config.h"
#include "scheduler_manager.h"


void setup() {
  SchedulerManager::init();
}


void loop() {
  // Nothing here! Tasks handle everything
}
