#ifndef NOKIA5110_H
#define NOKIA5110_H

#include <stdint.h>

// Pin-Belegung (ESP32 DOIT DevKit V1 -> Nokia 5110)
#define PIN_MOSI 23   // DIN
#define PIN_CLK  18   // CLK
#define PIN_CS  15    // CE
#define PIN_DC  4    // DC
#define PIN_RST 2    // RST

#define LCD_W 84
#define LCD_H 48
#define BUF_SIZE (LCD_W * LCD_H / 8)

// Öffentliche Funktionen der Library

// Starte LCD SCREEN
void lcd_init(void);
// Clear SCREEN buffer and SetCourser TO row 1 Pos 1
void lcd_clear(void);
// Updates SCREEN buffer in Function
void lcd_update(void);
//Clean SCREEN
void clean (void);
// Draws singel pixel
void lcd_draw_pixel(int x, int y, int color);
// Print Whole PixelArt
void lcd_printf_art(int start_x, int start_y, const char *fmt, ...);

// Print Ascii Letter To LCD 
void lcd_printf(int x, int y, const char *fmt, ...);

//IO
void initButton();
int ReadButton1(gpio_num_t button);

//STORAGE 

// Load String 
void load_string_nvs(const char* key, char* out_value, size_t max_len);

//Store String
void save_string_nvs(const char* key, const char* value);

// init Storage 
void init_nvs(void);

// Read Int
int32_t load_int_nvs(const char* key, int32_t default_value);

// Write Int
void save_int_nvs(const char* key, int32_t value);

// GAMES 
void playsnowdoge(void);
void feedrudi(void);
void spaceattack(void);

//OS
void MainMenu(void);
//Return To Menu
int returnTomenu(void);

#endif
