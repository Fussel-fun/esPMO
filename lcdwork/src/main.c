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
#include <time.h>
#include "espmo.h"


#define BUTTON1 GPIO_NUM_13
#define BUTTON2 GPIO_NUM_14



void app_main(void) {
    reset_idle_timer();
    init_nvs();
    srand(time(NULL));
    lcd_init();
    clean();
    animboot();
    initButton();
    while(true)
    {
    animsleep();
    MainMenu();
    returnTomenu();
    lcd_update();
    }

    // Menu
}

    

    

