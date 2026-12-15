#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcd5110lib.h"
#include "espmo.h"
#include "espstorelib.h"
#include "espguiedit.h"
#include "xmas.h"
#include "printing.h"

void app_main(void) {
    reset_idle_timer();
    // Initiate Stoarge (Function Of espstorelib)
    init_nvs();
    // Initiate Display (Function Of lcd5110)
    lcd_init();
    clean();
    // Boot Anim (Function Of espmo)
    animboot();
    lcd_clear();
    lcd_printf(20,20, "HELOOW!!");
    lcd_update();
    sleep(2);
    lcd_clear();
    print_Fee();
    lcd_update();
    sleep(2);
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

    

    

