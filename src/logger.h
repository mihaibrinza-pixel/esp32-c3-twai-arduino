#ifndef LOGGER_H
#define LOGGER_H
#include <Arduino.h>
#include "config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/// @brief 
namespace Logger {
  void init();
  void statusTask(void* pvParameters);
  void log(const char* message);
}

#endif
