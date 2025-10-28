#include <Arduino.h>
#include "can_manager.h"

static twai_message_t message;

void CanManager::init(){
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN, CAN_RX_PIN, TWAI_MODE_NORMAL);
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
    Logger::log("TWAI driver install failed");
    return;
  }

  if (twai_start() != ESP_OK) {
    Logger::log("TWAI start failed");
    return;
  }

  Logger::log("TWAI CAN Started");
}


/// @brief This function sends a test CAN message
void sendTestMessage(){
  message.identifier = 0x123;
  message.extd = 0;
  message.rtr = 0;
  message.data_length_code = 4;
  message.data[0] = 0xDE;
  message.data[1] = 0xAD;
  message.data[2] = 0xBE;
  message.data[3] = 0xEF;

  if (twai_transmit(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
    Logger::log("CAN message sent");
  } else {
    Logger::log("CAN transmit failed");
  }
}

/// @brief function main CAN task for sending test messages
/// @param pvParameters 
void CanManager::canMainTask(void* pvParameters) {
  while (true) {
    sendTestMessage();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

/// @brief function for receiving CAN messages
/// @param parameter 
void CanManager::canReceiveTask(void* parameter) {
  twai_message_t msg;
    while (true) {
      if (twai_receive(&msg, pdMS_TO_TICKS(1000)) == ESP_OK) {
        Serial.printf("Received message: ID=0x%03X DLC=%d Data=", msg.identifier, msg.data_length_code);
        for (int i = 0; i < msg.data_length_code; i++) {
          Serial.printf("%02X ", msg.data[i]);}
            Serial.println();
          }
          vTaskDelay(pdMS_TO_TICKS(10)); // small delay to yield CPU
    }
}