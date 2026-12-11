#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcd5110lib.h"
#include "espmo.h"
#include "espstorelib.h"
#include "espguiedit.h"


void app_main(void) {
    reset_idle_timer();
    // Initiate Stoarge (Function Of espstorelib)
    init_nvs();
    // Initiate Display (Function Of lcd5110)
    lcd_init();
    clean();
    // Boot Anim (Function Of espmo)
    animboot();
    while(true)
    {
    // Sleep Anim (Funtion Of espmo)
    animsleep();
    // Menu (Function Of espguiedit.c)
    MainMenu();
    // Updates Lcd Cache
    lcd_update();
    }

}

    

    

