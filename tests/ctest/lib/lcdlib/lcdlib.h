#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

void lcd_init(int mosi, int clk, int dc, int rst, int cs);
void lcd_clear(void);
void lcd_send(const uint8_t *data, size_t len, bool is_data);
void lcd_cmd(uint8_t cmd);
void lcd_print(const char *text);