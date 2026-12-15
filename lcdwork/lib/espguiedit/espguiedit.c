#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "espstorelib.h"
#include "lcd5110lib.h"
#include "printing.h"
#include "espguiedit.h"
#include "espio.h"
#include "espmo.h"
#include "rudi.h"


// OS
// MainMenu/GUI
    int moveDown = 13;
    int pos = 0;
    int textstart =16;
    int courserpos = 0;


void playsnowdoge(void);
void spaceattack(void);
void feedrudi(void);

void MainMenu()
{

    lcd_clear();
    lcd_printf_art(0,pos, "%s", flake);
    lcd_printf(textstart,pos, "SnowDoge");
    lcd_printf(textstart,pos, "SnowDoge");
    lcd_printf(textstart,pos + moveDown, "Spaceattack");
    lcd_printf(textstart,pos + moveDown * 2, "rudi");
    lcd_printf(textstart,pos+ moveDown *3, "Help");
    lcd_update();
    initButton();
    while(true)
    {
    if(ReadButton1(BUTTON1) == 1)
    {
        vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen    
        courserpos ++;
        if(courserpos > 3)
        {
            courserpos = 0;
        }
        clean();
        lcd_printf(textstart,pos, "SnowDoge");
        lcd_printf(textstart,pos + moveDown, "Spaceattack");
        lcd_printf(textstart,pos + moveDown * 2, "rudi");
        lcd_printf(textstart,pos+ moveDown *3, "Help");
        lcd_printf_art(0,pos  + moveDown * courserpos, "%s", flake);
        lcd_update();
    }
    if (ReadButton1(BUTTON2) == 1 && courserpos == 0)
    {
        vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen    
         reset_idle_timer();
        clean();
        courserpos = 0;
        playsnowdoge();
        reset_idle_timer();
    }else if(ReadButton1(BUTTON2)== 1 && courserpos == 1)
    {
        vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen   
        reset_idle_timer(); 
        clean();
        courserpos = 0;
        spaceattack();
        lcd_update();
        sleep(3);
        clean();
        lcd_printf(0,pos + moveDown * courserpos, "Press 1 and 2\n\nFor Menu" );
        lcd_update();
        returnTomenu();
        reset_idle_timer();

    }else if(ReadButton1(BUTTON2) == 1 && courserpos == 2)
    {
        reset_idle_timer();
         vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen
        clean();
        courserpos = 0;
        feedrudi();
        reset_idle_timer();
    }else if(ReadButton1(BUTTON2) == 1 && courserpos == 3)
    {
        reset_idle_timer();
        clean();
        courserpos = 0;
        lcd_printf_art(0, 0, "%s", qr_esplay);
        lcd_update();
        sleep(5);
        clean();
        lcd_printf(0,pos + moveDown, "Press 1 and 2\n\nFor Menu" );
        lcd_update();
        returnTomenu();
        reset_idle_timer();
    }
    lcd_printf_art(0, 0, "%s", frame);
    animsleep();
    }


}

int returnTomenu(void)
{
    if(ReadButton1(BUTTON1) == 1 && ReadButton1(BUTTON2) == 1)
    {
        vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen
        clean();
        MainMenu();
        return 1;
    }
    return 0;
}



void playsnowdoge(void)
{
   
    //PLAYER
    // Heart Position 
    int x = 40;
    int y = 30;
    // Heart Speed
    int speedx = 2;
    int speedxrev = -2;
    //int speedy = 2;
    
    // Moving Ticks (Speed)
    int pase = 120;
    const int Respawnpase = 120;
    // Heart Scale 
    int sizeW = 8;
    int sizeH = 9; 

    int score = 0;
    int scorecount = 0;
    int Hscore = load_int_nvs("highscore", 0);
    int ButtonLast = 0; // Cached Button Input
    
    //ENEMY
    int enemsizeW =13;
    int enemsizeH =9;

    int enemposY = 0;
    int enemposX[3] = {13, 50, 70}; 
    int fallspeed = 1;

    int randSpawnmax = 71;
    int randSpawnmin = 0;
    int Spawn = 0;
    int SpawnMax = 2;


    // Making It Difficult 
    int SpeedUp = 15;
    int SpeedUpTimer = 20;
    int nextSpeedUp = 20;

clean();

for(int i = 0; i < SpawnMax; i++)
{
randSpawnmax = enemposX[i] + enemsizeW;
Spawn = rand() % (randSpawnmax - randSpawnmin + 1 ) + randSpawnmin;
enemposX[i] = Spawn;
if(i > 1 &&  enemposX[i] + enemsizeW == enemposX[i-1] + enemsizeW)
{
Spawn = rand() % (randSpawnmax - randSpawnmin + 1 ) + randSpawnmin;
enemposX[i] = Spawn;
}
}

while (true)
{
lcd_clear();
        lcd_printf_art(0, 0, "%s", frame);
        if(score >= nextSpeedUp)
        {
            pase -= SpeedUp;
            nextSpeedUp += SpeedUpTimer;
        }
// GET PLAYER INPUT 

    int B1state = gpio_get_level(BUTTON1);
    int B2state = gpio_get_level(BUTTON2);
    if (B1state == 0)
    {
    ButtonLast = 1;
    vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
    } 
    
    if (B2state == 0)
    {
    ButtonLast = 2;
    vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
    }
    B1state = gpio_get_level(BUTTON1);
    B2state = gpio_get_level(BUTTON2);
// Set Player Dir 
    if (ButtonLast == 1)
    {
        x += speedx;
    }else if (ButtonLast == 2)
    {
        x += speedxrev;
    }

        // CALC AND GET SCORE 
        if(x != 15 || y != 15)
        {
            scorecount++;
        }
        score = scorecount / 2;
        
        if(score > Hscore)
        {
            Hscore = score;
            save_int_nvs("highscore", Hscore);
        }
            //GRAPHIC
        lcd_printf(3 , 40, "SCORE: %i", score);
        lcd_printf(LCD_W - 20, 40, "%i", Hscore);
        // print Player
        lcd_printf_art(x, y, "%s", heart);
        // print BG
        BG_cloud();
        //Print Falling Flake (ENEMY)
        enemposY += fallspeed;
        for(int i = 0; i < SpawnMax; i++)
        {
            lcd_printf_art(enemposX[i], enemposY, "%s", flake);
        }
        // Print Frame 
        lcd_printf_art(0,0, "%s", frame);
        // Get Random Spawn 
        if(enemposY + enemsizeH >= LCD_H - 8 )
        {
            for(int spawnCount = 0; spawnCount < SpawnMax; spawnCount++)
            {
            Spawn = rand() % (randSpawnmax - randSpawnmin + 1) + randSpawnmin;
            enemposX[spawnCount] = Spawn;
            enemposY = 0;
            lcd_printf_art(enemposX[spawnCount], enemposY, "%s", flake);
            }
        }

        lcd_update();

// Check If Game Is Over 
   
// 1. Game Over Lest Right
        if (x <= 0 || x + sizeW >= LCD_W) {
            lcd_clear();
            lcd_printf(15,20, "GAME OVER");
            lcd_printf(22, 30, "SCORE:%i", score);
            lcd_printf_art(12, 30, "%s", heart);
            lcd_update();
            sleep(3);


            score = 0;
            scorecount = 0;
            enemposY = 0;
            x = 40;
            y = 30;
            nextSpeedUp = 20;
            pase = Respawnpase;
        }
// 2. Game Over top and bottom edges
        if (y <= 0 || y + sizeH >= LCD_H) {
            lcd_clear();
            lcd_printf(15,20, "GAME OVER");
            lcd_printf(22, 30, "SCORE:%i", score);
            lcd_printf_art(12, 30, "%s", heart);
            lcd_update();
            sleep(3);
            score = 0;
            scorecount = 0;
            enemposY = 0;
            x = 40;
            y = 30;
            nextSpeedUp = 20;
            pase = Respawnpase;
        }

// 3. Hit Flake (Hit Enemy)
    for(int i = 0; i < SpawnMax; i++)
    {
        if(x < enemposX[i]+ enemsizeW &&
    x + sizeW > enemposX[i] &&
    y < enemposY + enemsizeH &&
    y + sizeH > enemposY)
        {
            lcd_clear();
            lcd_printf(15,20, "GAME OVER");
            lcd_printf(22, 30, "SCORE:%i", score);
            lcd_printf_art(12, 30, "%s", heart);
            lcd_update();

            sleep(3);
            score = 0;
            scorecount = 0;
            enemposY = 0;
            x = 40;
            y = 30;
            nextSpeedUp = 20;
            pase = Respawnpase;

        }
    }

vTaskDelay(pdMS_TO_TICKS(pase));
if(returnTomenu() == 1)
{
    clean();
    return;
}
}
}








void spaceattack(void)
{
    int Px = 15;         // Vertikale Position (Oben/Unten: 0..48)
    int Py = 4;          // Horizontale Position (Links/Rechts: 0..84)
    int PlayerH = 7;
    int PlayerW = 7;

    int score = 0;
   int hscorespace = 0;


    int enemY[5] = {0};   // Horizontal Pos 3 Gegner 
    int enemX[5] = {0};  // Vertikale Positionen der 3 Gegner
    int EnemH = 7;
    int EnemW = 7;
    int SpawnMax = 5;
    float enemSpeed = 2.5;
    int Respawnpase = 80;
    int pase = 120;

    int bullX = 0;
    int bullY = 100;     // Startet außerhalb des Bildschirms, bis geschossen wird
    int bulletspeed = 4;
    int bullW = 8;
    int bullH = 8;
    
    int laststateB1 = 0;
    int move = 2;

    // Zufallsgrenzen für die vertikale Höhe (damit Gegner im Rahmen bleiben)
    int randSpawnminX = 2;
    int randSpawnmaxX = LCD_H - EnemH - 2;
    int randSpawnminY = 80;
    int randSpawnmaxY = LCD_W + EnemH;
 
    int BgMove = 0;
    const char *bullet =
        "......\n"
        "######\n"
        "######\n"
        "......";

    // Startpositionen der Gegner einmalig auswürfeln
    for (int spawnCount = 0; spawnCount < SpawnMax; spawnCount++)
    {
                enemX[spawnCount] = rand() % (randSpawnmaxX - randSpawnminX + 1) + randSpawnminX;
                enemY[spawnCount] = rand() % (randSpawnmaxY - randSpawnminY + 1) + randSpawnminY;
    }
        init_nvs();
    hscorespace = load_int_nvs("ScoreSpace", hscorespace);
    while (true)
    {
        clean();
        lcd_printf_art(BgMove,0, "%s", BGSpace);
        // Move Background 
        BgMove -= 3;
        if(BgMove <= -90)
        {
            BgMove = 0;
        }

        lcd_printf_art(0, 0, "%s", frame);
        int B1state = ReadButton1(BUTTON1);
        int B2state = ReadButton1(BUTTON2);

        // Richtung (Hoch/Runter) wechseln
        if (B1state == 1 && laststateB1 == 0)
        {
            move = -move;
        }
        laststateB1 = B1state;

        // Schießen
        if (B2state == 1)
        {
            bullY = Py + PlayerW;
            bullX = Px + 2;
        }

        // Bewegungen aktualisieren GEGNER (Gegner fliegt nach LINKS, Kugel nach RECHTS)

       for(int spawnCount = 0; spawnCount < SpawnMax; spawnCount++) 
       {
               enemY[spawnCount] -= enemSpeed;
                       // Wenn Gegner links angekommen ist -> rechts bei 84 neu spawnen!
                if (enemY[spawnCount] + EnemW <= 0)
                {
                enemY[spawnCount] = 84;
                    for (int spawnCount = 0; spawnCount < SpawnMax; spawnCount++)
                    {  
                    enemX[spawnCount] = rand() % (randSpawnmaxX - randSpawnminX + 1) + randSpawnminX;
                    enemY[spawnCount] = rand() % (randSpawnmaxY - randSpawnminY + 1) + randSpawnminY;
                    }
                }
       } 

       // Update Player
        bullY += bulletspeed;
        Px += move;


        // Check Bullet 

        for(int i = 0; i < SpawnMax; i++)
        {
            if(bullX < enemX[i] + EnemH && bullX +bullH > enemX[i] && bullY <enemY[i] +EnemW && bullY +bullW > enemY[i])
            {
                bullY = 100;
                enemX[i] = -50;
                score++;
                if (score > hscorespace)
                { 
                    hscorespace = score;
                    save_int_nvs("ScoreSpace", hscorespace);
                }
            }
        }

        // Alles zeichnen
        if (bullY  <= LCD_W + bullW) {
            lcd_printf_art(bullY, bullX, "%s", bullet);
        }
        lcd_printf_art(Py, Px, "%s", Spaceship);

        for (int i = 0; i < SpawnMax; i++)
        {
            lcd_printf_art(enemY[i], enemX[i], "%s", Alien);
        }
        lcd_printf(4,4, "Hits: %i", score);
        


        // Game Over: Oben oder unten an den Rand gestoßen
        if (Px <= -PlayerH / 2 || Px + PlayerH >= LCD_H + PlayerH / 2)
        {
            lcd_clear();
            lcd_printf(15, 20, "GAME OVER");
            lcd_printf(22, 30, "BEST:%i", hscorespace);
            lcd_printf_art(12, 30, "%s", heart);
            lcd_printf_art(0, 0, "%s", frame);
            lcd_update();
            vTaskDelay(pdMS_TO_TICKS(30));

            score = 0;
            Px = 15;
            Py = 4;
            pase = Respawnpase;
             for(int spawnCount = 0; spawnCount < SpawnMax; spawnCount++)
            {
                enemY[spawnCount] = rand() % (randSpawnmaxY - randSpawnminY + 1) + randSpawnminY;
                enemY[spawnCount] = 0;   // Horizontal Pos 3 Gegner 
            }

        }

        // Game Over: Vom Gegner getroffen
        for (int i = 0; i < SpawnMax; i++)
        {
            if (Px < enemX[i] + EnemH &&
                Px + PlayerH > enemX[i] &&
                Py < enemY[i] + EnemW &&
                Py + PlayerW > enemY[i])
            {
                lcd_clear();
                lcd_printf(15, 20, "GAME OVER");
                lcd_printf(22, 30, "BEST:%i", hscorespace);
                lcd_printf_art(12, 30, "%s", heart);
                lcd_printf_art(0, 0, "%s", frame);
                lcd_update();
                vTaskDelay(pdMS_TO_TICKS(3000));
                score = 0;
                Px = 15;
                Py = 4;

                pase = Respawnpase;
                                for(int spawnCount = 0; spawnCount  < SpawnMax; spawnCount++)
                {
                    enemY[spawnCount] = rand() % (randSpawnmaxY - randSpawnminY + 1) + randSpawnminY;   // Horizontal Pos 3 Gegner 
                    enemX[spawnCount] = rand() % (randSpawnmaxX - randSpawnminX + 1) + randSpawnminX;
                }
            }
        }
        
        lcd_printf_art(0, 0, "%s", frame);
        lcd_update();
        vTaskDelay(pdMS_TO_TICKS(pase));
        if(returnTomenu() == 1)
        {
        clean();
        return;
        }
    }
}
