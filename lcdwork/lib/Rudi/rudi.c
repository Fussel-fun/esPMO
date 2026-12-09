#include <stdio.h>
#include "espstorelib.h"
#include "printing.h"
#include "lcd5110lib.h"
#include"espio.h"
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <unistd.h>
#include <stdlib.h>
#include "rudi.h"


void feedrudi(void)
{
        // Rudi     
    int moveDown = 17;
    int pos = 0;
    int givenFood = -1;
    int rudipase = 240;
    int nutposY = 48;
    int nutposX = 0;
    int nutsizeH = 9;
    int throwspeed = 2;
    int nutrandSpawnmax = 48;
    int nutrandSpawnmin = 1;
    int Spawn = 0;
    int pressed = 0;
    int hunger = 100;
    int fun = 0;
    int friendslvl = 0;
    init_nvs();
    givenFood = load_int_nvs("FeedRudi", givenFood);
    hunger = load_int_nvs("RudiHunger", hunger);
    fun = load_int_nvs("RudiFun", fun);

    while(true)
    {
        lcd_clear();
        // Get Random Nut Spawn 
        Spawn = rand() % (nutrandSpawnmax - nutrandSpawnmin + 1) + nutrandSpawnmin;
        lcd_printf_art(nutposX, nutposY, "%s", nut);
        lcd_printf_art(nutposX, nutposY, "%s", nut);
        
        // Print To Screen
        lcd_printf_art(nutposX, nutposY, "%s", nut);
        lcd_printf_art(0, 15, "%s", rudi);  
        lcd_update();
        // If BT 1 Is Pressed Define Spwan Position and Set Pressed To True (1) 
        if(ReadButton1(BUTTON1) == 1)
        {
            clean();
            nutposX = Spawn;
            nutposY = 0;
            pressed = 1;
        // Else if BT 2 Is Pressed View Stats  
        } else if(ReadButton1(BUTTON2) == 1) {
        vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
        clean();
        int exit = 0;
        // While Exit == Flase (0)
        while(exit == 0){
        vTaskDelay(pdMS_TO_TICKS(20));
        lcd_clear();
        // Print Stats 
        lcd_printf(0, pos, "Hunger:Friend:\n%i/100 %i", hunger, friendslvl);
        lcd_printf(0, pos + moveDown, "Fun:\n%i/100", fun);
        lcd_printf(0, pos + moveDown *1.5, "\nBTN 1 to Play");
        lcd_update();
            // If Button 1 is Pressed and Hunger is over 60 
            if(ReadButton1(BUTTON1) == 1 && hunger > 60)
            {
                lcd_clear();
                // Tell User That Rudi Is Hungry 
                lcd_printf(5, pos + moveDown, "Rudi Has\n   Hunger!");
                lcd_update();
                // For 3 Seconds 
                sleep(3);
            }
            // Else If BT 1 is Pressed and unger is under 60
            else if(ReadButton1(BUTTON1) == 1 && hunger < 60)
            {
            // Change Stats 
            hunger += 3;
            fun += 10;
            save_int_nvs("RundiHunger", hunger);
            save_int_nvs("RudiFun", fun);
            // Start Flappy Rudi
            flappy_rudi();
            lcd_update();
            // Else If B2 Is Pressed Set Exit To true 
            }else if(ReadButton1(BUTTON2) == 1){
            exit = 1;
        }        
        }

        }
    // If Pressed Move Down 
    if(pressed == 1){
    nutposY += throwspeed;
    }
    // if Nut Hit Rudi Reset Nut 
    if(nutposY + nutsizeH >= LCD_H - 27)
    {
        clean();
        // Add Nut To Food 
        givenFood++;
        // Subtract Hunger 
        hunger -= 6;
        // Get Spawn 
        nutposX = Spawn;
        nutposY = 0;
        // Save Files 
        save_int_nvs("FeedRudi", givenFood);
        save_int_nvs("RundiHunger", hunger);
        clean();
        // Reset pressed State
        pressed = 0;
    }

        // Update Lcd And Set Game Pase 
        lcd_update();
        vTaskDelay(pdMS_TO_TICKS(rudipase));
        // If BT 1 and BT 2 Pressed Exit to Menu
        if(returnTomenu() == 1)
            {
            clean();
            return;
            }
        }
}

// Falppy Rudi Game Loop 
void flappy_rudi(void)
{
    int posX = 20;
    int posY = 24;
    int playerH = 15;
    int playerW = 15;
    int live = 1;
    int maxhouse = 4; 
    int Sprite_H = 32;
    int Sprite_W = 16;
    int house_max_hight = 10;
    int house_min_hight = 25;
    int housePosX[4] = {90, 120, 140, 160};
    int housePosY[4] = {16, 16, 16, 16}; 

    int speedmult = 1;
    int speedupif = 10;
    int housecount = 0;
    int gamepase = 80;



    lcd_clear();
    for(int i = 0; i <= maxhouse -1 ; i++)
    {
        housePosY[i] = rand() % (house_max_hight - house_min_hight + 1) + house_min_hight;
    }
    while (live == 1)
    {
    lcd_clear();
        lcd_printf_art(0, 0, "%s", frame);
        if(housecount == speedupif)
        {
            gamepase -= speedmult;
        }
        // Move Tube 
        for(int i = 0; i <= maxhouse -1; i++)
        {
            housePosX[i]--;
            lcd_printf_art(housePosX[i], housePosY[i], "%s", house);
            if(housePosX[i] <= 0)
            {
                housePosY[i] = rand() % (house_max_hight - house_min_hight + 1) + house_min_hight;
                housePosX[i] = 90;
                housecount++;
            }
        }


        // Move Rudi 
        posY = flappy_movement(posY);
        lcd_printf_art(posX, posY, "%s", RudiDown);
        if(posY + playerH / 2 == LCD_H || posY == 0 - playerH / 2)
        {
            live = 0;
            lcd_clear();
            lcd_printf(15, 15, "GAME OVER");
            lcd_update();
            sleep(3);
            feedrudi();
        }
        // Go Back If Player Hits House 
        for (int i = 0; i <= maxhouse -1; i++)
        {
        if(posX < housePosX[i] + Sprite_H &&
                posX + playerH> housePosX[i] &&
                posY < housePosY[i] + Sprite_W &&
                posY + playerW > housePosY[i])
        {
            live = 0;
            lcd_clear();
            lcd_printf(15, 15, "GAME OVER");
            lcd_update();
            sleep(3);
            feedrudi();
        }
        }

    lcd_update();
    vTaskDelay(pdMS_TO_TICKS(gamepase));
            if(returnTomenu() == 1)
        {
        clean();
        return;
        }

    }
}
/*
// Hunger Bar Geht Runter Bei Jedem Gestarteten Spiel (Das Nicht Leer Sein Zum Spielen)
void hunger_bar(void)
{
    // If Food Gets Given -15 Hunger 
    //print bar +1 Section
    // If Food is MAX Nuts = -0 hunger 
    // If Play Gets Pressed Hunger +15
    // hunger Is Max Print Feed To Play 

}
    */

int flappy_movement (int posY)
{

    // If Button One Gets Pressesed Move up for 0,5 sec then Fall 
    if (ReadButton1(BUTTON1) == 1)
    {
        vTaskDelay(pdMS_TO_TICKS(5));
        for(int i = 0; i < 4; i++)
        {
         posY--;
        }

    }
    // Else Fall (Move Down)
    posY ++;

    return posY;
}

