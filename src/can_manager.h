#ifndef CAN_MANAGER_H
#define CAN_MANAGER_H
#include <Arduino.h>
#include "driver/twai.h"
#include "driver/twai.h"
#include "logger.h"
#include "config.h"

namespace CanManager {
  /// @brief Init CAN TWAI funtion
  void init();
  /// @brief 
void canMainTask(void* pvParameters);
void canReceiveTask(void* pvParameters);
}

#endif
