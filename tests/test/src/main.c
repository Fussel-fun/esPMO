#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"

#define LED = 2;

int app_main(void)
{
  gpio_reset_pin(LED);                        // Reset Pin To Choosen Value 

  gpio_set_direction(LED, GPIO_MODE_OUTPUT);  // Set To in Or OutPut

  while(true)                                 // Loop For Ever 
  {
    int state = gpio_get_level(LED);          // Read State Of Pin
    
    if (LED == 0)                         // If Led Off
    {
      gpio_set_level(LED, 1);              // Turn Led On And Wait 3 Sec
      sleep(3);
    }
    else if (LED == 1)
    {
      gpio_set_level(LED, 0);             // Else Turn Off and Wait 3 Sec
      sleep(3);
    }
    return(0);
  }
}