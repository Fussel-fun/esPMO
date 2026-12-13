#ifndef PRINTING_H
#define PRINTING_H
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

extern const char *bullet;
extern const char *heart;
extern const char *flake;
extern const char *frame;
extern const char *qr_esplay;
extern const char *rudi;
extern const char *nut;
extern const char *Berlin;
extern const char *house;
extern const char *Spaceship;
extern const char *Alien;
extern const char *RudiDown;
extern const char *RudiUp;
extern const char *clouds;
extern const char *BGSpace;

extern uint8_t framebuffer[];

    void lcd_draw_pixel(int x, int y, int color);
    
    void lcd_printf(int x, int y, const char *fmt, ...);

    void lcd_printf_art(int start_x, int start_y, const char *fmt, ...);

    void lcd_printf_art_no_Trans(int start_x, int start_y, const char *fmt, ...);

    void BG_cloud(void);

#endif