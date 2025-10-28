
#include <Arduino.h>
#include "scheduler_manager.h"
//#include "SchedulerManager.h"
//#include "Logger.h"
//#include "CanManager.h"
//#include "RgbLedManager.h"


/*
void SchedulerManager::createTask(const char* name, void (*taskFunc)(void*), int priority = 1, int stackSize = 2048){
      BaseType_t result = xTaskCreate(
      taskFunc,
      name,
      stackSize,
      NULL,
      priority,
      NULL
    );
        if (result == pdPASS) {
            Serial.printf("Task '%s' created successfully\n", name);
        } else {
            Serial.printf("Failed to create task '%s'\n", name);
        }
    }

void SchedulerManager::init() {
        Logger::init();
        CanManager::init();
        RgbLedManager::init();
        SchedulerManager::createTask("RgbMainTask", RgbLedManager::rgbMainTask, 1, 2048);
        SchedulerManager::createTask("StatusTask", Logger::statusTask, 1, 2048);
        SchedulerManager::createTask("CanMainTask", CanManager::canMainTask, 1, 2048);
        SchedulerManager::createTask("CanRecvTask", CanManager::canReceiveTask, 1, 2048);
        Serial.println("SchedulerManager ready");
}*/

namespace SchedulerManager {
    // Optional: track task handles for cleanup or monitoring
    static TaskHandle_t rgbMainHandle = nullptr;
    static TaskHandle_t statusHandle  = nullptr;
    static TaskHandle_t canMainHandle = nullptr;
    static TaskHandle_t canRecvHandle = nullptr;

    void createTask(const char* name, TaskFunction_t taskFunc, int priority, int stackSize, TaskHandle_t* handle) {
        BaseType_t result = xTaskCreate(taskFunc, name, stackSize, NULL, priority, handle);
        if (result == pdPASS) {
            Serial.printf("Task '%s' created successfully\n", name);
        } else {
            Serial.printf("Failed to create task '%s'\n", name);
        }
    }

    void stopAll() {
        if (rgbMainHandle) vTaskDelete(rgbMainHandle);
        if (statusHandle)  vTaskDelete(statusHandle);
        if (canMainHandle) vTaskDelete(canMainHandle);
        if (canRecvHandle) vTaskDelete(canRecvHandle);
        Serial.println("All tasks stopped");
    }

    void SystemMonitorTask(void* parameter) {
        for (;;) {
            Serial.printf("[Monitor] Free heap: %u bytes\n", ESP.getFreeHeap());
            Serial.printf("[Monitor] RGB stack free: %u\n", uxTaskGetStackHighWaterMark(rgbMainHandle));
            Serial.printf("[Monitor] CAN RX stack free: %u\n", uxTaskGetStackHighWaterMark(canRecvHandle));
            vTaskDelay(pdMS_TO_TICKS(5000));
        }
    }

    void init() {
        Logger::init();
        CanManager::init();
        RgbLedManager::init();

        createTask("RgbMainTask", RgbLedManager::rgbMainTask, 2, 2048, &rgbMainHandle);
        createTask("StatusTask",   Logger::statusTask,        1, 2048, &statusHandle);
        createTask("CanMainTask",  CanManager::canMainTask,   2, 4096, &canMainHandle);
        createTask("CanRecvTask",  CanManager::canReceiveTask,1, 4096, &canRecvHandle);
       // createTask("MonitorTask", SystemMonitorTask, 1, 2048, nullptr);
       //

        Serial.println("SchedulerManager ready");
    }
}
