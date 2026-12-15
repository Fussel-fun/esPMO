#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcd5110lib.h"
#include "espmo.h"
#include "espstorelib.h"
#include "espguiedit.h"
#include "xmas.h"
#include "printing.h"

int firstboot = 0;

void app_main(void) {
    reset_idle_timer();
    // Initiate Stoarge (Function Of espstorelib)
    init_nvs();
// Set First Boot For CheckSum
    firstboot = load_int_nvs("firstboot", firstboot);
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
    // Check For Fist Boot 
    if(firstboot == 0)
    {
    lcd_clear();
    lcd_printf(15, 15, " I Hope\nThat you\n  Enjoy");
    lcd_update();
    sleep(4);
    lcd_clear();
    lcd_printf(10, 15, "This Little\n  Project\n     <3");
    lcd_update();
    sleep(4);
    firstboot = 1;
    save_int_nvs("firstboot", firstboot);
    }

    // Reset First boot
    /*
    if(firstboot == 1)
    {
        firstboot = 0;
        save_int_nvs("firstboot", firstboot);
    }
    */
    // Starting Mainloop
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