
// LCD PURE C
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "lcdlib.h"

void lcd_print(const char *text);
 
#define PIN_MOSI 23  // DIN / DIR
#define PIN_CLK  18  // CLK
#define PIN_DC   4   // DC
#define PIN_RST  2   // RST
#define PIN_CE   15  // CE

// Define BitmapArray and FrameBuffer 

#define LCD_WIDTH 84
#define LCD_HEIGHT 48
#define LCD_BANKS (LCD_HEIGHT / 8) // 0-5 Zeilen 



// Main Funktion
void app_main(void) {
const char *text = "HELOOOO Wass gehhht";
const char *textline2 = "you good ?";
lcd_init(PIN_MOSI, PIN_CLK, PIN_DC, PIN_RST, PIN_CE);
    lcd_clear();
    lcd_print(text);
    lcd_cmd(0x83);
    lcd_cmd(0x40);
    lcd_print(textline2);


    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


/*

Blinking LEDS Test 

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"

#define LED GPIO_NUM_2
#define EXTERNLED GPIO_NUM_15

int app_main(void)
{
  gpio_reset_pin(LED);                        // Reset Pin To Choosen Value 
  gpio_reset_pin(EXTERNLED);

  gpio_set_direction(LED, GPIO_MODE_OUTPUT);  // Set To in Or OutPut
  gpio_set_direction(EXTERNLED, GPIO_MODE_OUTPUT);
  while(true)                                 // Loop For Ever 
  {

        gpio_set_level(LED, 1);              // Turn Led On And Wait 3 Sec
        sleep(3);
        gpio_set_level(EXTERNLED, 0);
        sleep(3);
        gpio_set_level(LED, 0);             // Else Turn Off and Wait 3 Sec
        sleep(3);
        gpio_set_level(EXTERNLED, 1);
        sleep(3);
    }
    return(0);
}
    */