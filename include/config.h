#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include "driver/twai.h"    
#include <Adafruit_NeoPixel.h>

#define CAN_TX_PIN GPIO_NUM_4
#define CAN_RX_PIN GPIO_NUM_5


// Definim pinul și câți LED-uri avem (de obicei 1)
#define LED_PIN    8     // Schimbă dacă nu funcționează
#define NUM_LEDS   1




#endif
