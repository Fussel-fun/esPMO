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
// Rudi Varialble 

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
int hunger = 50;
int fun = 0;
int friendslvl = 0;

// Enable Storage Function 
init_nvs();
// Load All Files
givenFood = load_int_nvs("FeedRudi", givenFood);
hunger = load_int_nvs("RudiHunger", hunger);
fun = load_int_nvs("RudiFun", fun);
friendslvl = load_int_nvs("RudiFriend", friendslvl);


// Clear Screen 
lcd_clear();
    // Enter Game Loop 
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

            // If BT 1 Is Pressed Define Spwan Position and Set Pressed To True (1) 
            if(ReadButton1(BUTTON1) == 1)
            {
                vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
                clean();
                nutposX = Spawn;
                nutposY = 0;
                pressed = 1;
        // Else if BT 2 Is Pressed View Stats  
        } else if(ReadButton1(BUTTON2) == 1) {
            vTaskDelay(pdMS_TO_TICKS(50)); // 20 ms Entprellzeit (Debounce)
            int exit = 0;
            lcd_clear();
                // While Exit == Flase (0)
                while(exit == 0){
                    
        
                // Print Stats 
                lcd_printf(0, pos, "Hunger:Friend:\n%i/100 %i", hunger, friendslvl);
                lcd_printf(0, pos + moveDown, "Fun:\n%i/100", fun);
                lcd_printf(0, pos + moveDown *1.5, "\nBTN 1 to Play");
                lcd_update();
                    // If Button 1 is Pressed and Hunger is over 60 
                    if(ReadButton1(BUTTON1) == 1 && hunger >= 90)
                    {
                    vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
                    lcd_clear();
                
                    // Tell User That Rudi Is Hungry 
                    lcd_printf(10, pos + moveDown, "Rudi Has\n Hunger!");
                    lcd_update();
                    // For 3 Seconds 
                    sleep(3);
            }
            // Else If BT 1 is Pressed and unger is under 60
            else if(ReadButton1(BUTTON1) == 1 && hunger <= 60)
            {
            vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
            // Change Stats 
            // Add Hunger And Save To File 
            hunger += 3;
                if(hunger >= 101)
                {
                    hunger = 100;
                }
            save_int_nvs("RudiHunger", hunger);
            
            // Add Fun And Save To File 
            fun += 15;
                if(fun >= 101)
                {
                    fun = 100;
                }
            save_int_nvs("RudiFun", fun);

            if(hunger <= 20 && fun >= 90)
            {
            friendslvl++;
            save_int_nvs("RudiFriend", friendslvl);
            }

            // Start Flappy Rudi
            vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
            flappy_rudi();
            lcd_update();

            // Else If B2 Is Pressed Set Exit To true 
            }else if(ReadButton1(BUTTON2) == 1){
                vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
                lcd_clear();
                exit = 1;
            }        
        }
    }
    // If Pressed Move Down 
    if(pressed == 1){
        vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
        nutposY += throwspeed;
        // if Nut Hit Rudi Reset Nut 
        if(nutposY + nutsizeH >= LCD_H - 27)
        {
            clean();
            // Add Nut To Food 
            givenFood++;
            // Subtract Hunger And Safe To File 
            hunger -= 10;
            if(hunger <= 0)
            {
                hunger = 0;
            }
            save_int_nvs("RudiHunger", hunger);
            // Substract Fun And Save To File 
            fun -= 5;
            if(fun <= 0)
            {
                fun = 0;
            }
            save_int_nvs("RudiFun", fun);
        // Get Spawn 
        nutposX = Spawn;
        nutposY = 0;
        // Save Given Food
        save_int_nvs("FeedRudi", givenFood);
        clean();
        // Reset pressed State
        pressed = 0;
    }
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

    BG_cloud();
    if(housecount >= speedupif)
    {
        gamepase -= speedmult;
        housecount = 0;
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
            lcd_printf_art(0, 0, "%s", frame);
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
            lcd_printf_art(0, 0, "%s", frame);
            lcd_update();
            sleep(3);
            feedrudi();
        }
    }
    lcd_printf_art(0, 0, "%s", frame);
    lcd_update();
    vTaskDelay(pdMS_TO_TICKS(gamepase));
        if(returnTomenu() == 1)
        {
            clean();
            return;
        }

    }
}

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

