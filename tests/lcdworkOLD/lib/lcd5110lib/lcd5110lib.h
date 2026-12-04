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
// Clear SCREEN and SetCourser TO row 1 Pos 1
void lcd_clear(void);
// Clears SCREEN in Function
void lcd_update(void);
// Draws singel pixel
void lcd_draw_pixel(int x, int y, int color);
// Print Whole PixelArt
void lcd_printf_art(int start_x, int start_y, const char *fmt, ...);

// Print Ascii Letter To LCD 
void lcd_printf(int x, int y, const char *fmt, ...);
#endif
