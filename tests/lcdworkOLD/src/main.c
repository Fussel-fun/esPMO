#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "lcd5110lib.h"
#include "esp_timer.h"

#define BUTTON1 GPIO_NUM_13


void app_main(void) {

    // Konfiguration für den GPIO-Pin BUTTON 1festlegen
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON1) | (1ULL << BUTTON2),
        .mode = GPIO_MODE_INPUT,               // Als Eingang setzen
        .pull_up_en = GPIO_PULLUP_ENABLE,      // Internen Pull-up aktivieren
        .pull_down_en = GPIO_PULLDOWN_DISABLE, // Pull-down deaktivieren
        .intr_type = GPIO_INTR_DISABLE         // Keine Interrupts nutzen
    };
    gpio_config(&io_conf);

    // Heart Position 
    int x = 10;
    int y = 10;
    // Heart Speed
    int speedx = 2;
    int speedy = 1;
    
    // Moving Ticks (Speed)
    int pase = 240;
    // Heart Scale 
    int sizeW =8;
    int sizeH =9; 
    
    const char *heart =
        ".##...##.\n"
        "####.####\n"
        "######..#\n"
        "####...##\n"
        ".#######.\n"
        "..#####..\n"
        "...###...\n"
        "....#....";  
    
lcd_init();
lcd_clear();
lcd_update();   

while (true)
{
    int B1state = gpio_get_level(BUTTON1);
    while (B1state == 0) {
    lcd_clear();
    lcd_printf(4, 4, "HELLOOO! Button One");
    lcd_update();
    B1state = gpio_get_level(BUTTON1);
    }
    vTaskDelay(pdMS_TO_TICKS(50));




    lcd_clear();
    lcd_printf_art(x, y, "%s", heart);
    lcd_update();
    x += speedx;
    y += speedy;

          // 3. Bounce off left and right edges
        if (x <= 0 || x + sizeW >= LCD_W) {
            speedx = -speedx;
        }

        // 4. Bounce off top and bottom edges
        if (y <= 0 || y + sizeH >= LCD_H) {
            speedy = -speedy;
        }

        // 5. Control movement speed (smaller = faster)
        vTaskDelay(pdMS_TO_TICKS(pase));
}
/*
// GAME LOOP
while(true)
{
    // Enable Buttons 
    // BUTTON 1 LEFT RIGHT 
    // If BUTTON 1 Is pressed Change Dir 
    // Check if Player Moves Up Or Down 
     // If So Stop Vertical
    speedx = -speedx;
    // BUTTON 2 UP DOWN
    //  If BUTTON 2 Is pressed Change Dir 
    // Check if Player Moves Horizontal
     // If So Stop Horizontal
    speedy = -speedy;


    lcd_clear();
    lcd_printf_art(x, y, "%s", heart);
    lcd_update();
    // Print Heart 
        // If Player Hits Boarder 
    // Length 
    if (x <= 0 || x + sizeW >= LCD_W) {
            // Clear SCREEN 
            lcd_clear();
            lcd_update();
            // Print GAME OVER string
            // print "PRESS Button to Restart"
            // if Button is pressed Go Back To Start State (Start Possitive pressed Dir)
    }
    }
    // High
    if (y <= 0 || y + sizeH >= LCD_H) {
            // Clear SCREEN 
            lcd_clear();
            lcd_update();

            // While Button Isnt Pressesd 
            
            // Print GAME OVER string
            // print "PRESS Button to Restart"
            // if Button is pressed Go Back To Start State (Start Possitive pressed Dir)
    }
    // Set Pase 
    vTaskDelay(pdMS_TO_TICKS(pase));
}
    */
}

    

    

