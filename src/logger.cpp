#include "logger.h"
#include <Arduino.h>

  void Logger::init() {
    Serial.begin(115200);
    while (!Serial) {
        delay(10);
    }
    Serial.println("Logger initialized");
  }

    // Sample task: print status
  void Logger::statusTask(void* pvParameters) {
    while (true) {
      Serial.println("-System running-");
      vTaskDelay(pdMS_TO_TICKS(2000));
    }
  }
  void Logger::log(const char* message) {
    Serial.println(message);
  }
