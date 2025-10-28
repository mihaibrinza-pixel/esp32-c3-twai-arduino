#ifndef SCHEDULER_MANAGER_H
#define SCHEDULER_MANAGER_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "can_manager.h"
#include "rgb_led_manager.h"
#include "scheduler_manager.h"
#include "config.h"
#include "logger.h"

namespace SchedulerManager {
  void init();
  //void createTask(const char* name, void (*taskFunc)(void*), int priority, int stackSize); 
  void createTask(const char* name, TaskFunction_t taskFunc, int priority, int stackSize, TaskHandle_t* handle);
}

#endif
