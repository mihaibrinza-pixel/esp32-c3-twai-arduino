#ifndef RGB_LED_MANAGER_H
#define RGB_LED_MANAGER_H

#include "config.h"



#define LED_ON 1U
#define LED_OFF 0U

namespace RgbLedManager {
  void init();
  /// @brief 
  /// @param pvParameters 
  void rgbMainTask(void* pvParameters); 
}

#endif


