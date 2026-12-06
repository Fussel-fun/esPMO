#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcd5110lib.h"
#include "espmo.h"
#include "espstorelib.h"
#include "espguiedit.h"


void app_main(void) {
    reset_idle_timer();
    init_nvs();
    lcd_init();
    clean();
    animboot();
    while(true)
    {
    // Slee
    animsleep();
    // Menu
    MainMenu();
    lcd_update();
    }

}

    

    

