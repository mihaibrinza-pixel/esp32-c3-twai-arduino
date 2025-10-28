#include "rgb_led_manager.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/// @brief 
Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void RgbLedManager::init() {
  led.begin();           // Inițializăm LED-ul
  led.show();            // Oprim toate LED-urile la început
  void rgbMainTask(void* pvParameters); 
}
uint32_t colors[3] = {
    led.Color(255, 0, 0),   // roșu
    led.Color(0, 255, 0),   // verde
    led.Color(0, 0, 255)    // albastru
};

void RgbLedRotatio(void){
    static int colorIndex = 0; // se păstrează între apeluri
    // setează culoarea curentă
    led.setPixelColor(0, colors[colorIndex]);
    led.show();

    // avansează la următoarea culoare (ciclic)
    colorIndex = (colorIndex + 1) % 3;
    //Serial.printf("[Status Task] Culoarea schimbată la index %d\n", colorIndex);
    // dormi EXACT 900ms (periodicitate stabilă)
    vTaskDelay(pdMS_TO_TICKS(900));
}

void RgbfadeAllLeds(void){
    const int steps = 30;          // număr de trepte pentru fade
    static int currentStep = 0;    // pasul curent (persistă între apeluri)
    static bool fadingUp = true;   // direcția curentă
    const uint8_t r = 255, g = 255, b = 255; // culoarea de bază

    led.begin();

    // rulează permanent
    while (true) {
        unsigned long startTime = millis(); // pentru monitorizare execuție

        // calculează intensitatea pentru pasul curent
        float brightness = (float)currentStep / steps;

        // actualizează LED-urile instantaneu
        for (int i = 0; i < NUM_LEDS; i++) {
            led.setPixelColor(i, led.Color(r * brightness, g * brightness, b * brightness));
        }
        led.show();

        // actualizează direcția
        if (fadingUp) {
            currentStep++;
            if (currentStep >= steps) fadingUp = false;
        } else {
            currentStep--;
            if (currentStep <= 0) fadingUp = true;
        }

        // vezi cât a durat taskul efectiv (debug)
        unsigned long elapsed = millis() - startTime;
        //Serial.printf("[LED Task] Execution: %lu ms\n", elapsed);

        // dormi EXACT 100ms (periodicitate stabilă)
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
// rgbMainTask
void RgbLedManager::rgbMainTask(void* pvParameters) {
    (void) pvParameters;
    while (true) {
        //fadeAllLeds(255, 255, 255, 2000); // fade alb (2 sec)
        RgbfadeAllLeds();
       // RgbLedRotatio();
        vTaskDelay(pdMS_TO_TICKS(100));   // mică pauză între cicluri
    }
}