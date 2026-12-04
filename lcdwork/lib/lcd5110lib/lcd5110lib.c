#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "lcd5110lib.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "espmo.h"



#define BUTTON1 GPIO_NUM_13
#define BUTTON2 GPIO_NUM_14


// MainMenu/GUI
    int moveDown = 13;
    int pos = 0;
    int textstart =16;
    int courserpos = 0;

    // Rudi     
    int givenFood = -1;

    const char *heart =
        ".##...##.\n"
        "####.####\n"
        "######..#\n"
        "####...##\n"
        ".#######.\n"
        "..#####..\n"
        "...###...\n"
        "....#....";  

    const char *flake =
    ".#.#..#..#.#.\n"
    "..#...#...#..\n"
    "#..#..#..#..#\n"
    ".#..#####..#.\n"
    "#############\n"
    ".#..#####..#.\n"
    "#..#..#..#..#\n"
    "..#...#...#..\n"
    ".#.#..#..#.#.";
           
    const char *frame = 
    "###################################################################################\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "#.................................................................................#\n"
    "###################################################################################";

static const uint8_t font5x7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // ' ' (32)
    {0x00,0x00,0x5F,0x00,0x00}, // '!'
    {0x00,0x07,0x00,0x07,0x00}, // '"'
    {0x14,0x7F,0x14,0x7F,0x14}, // '#'
    {0x24,0x2A,0x7F,0x2A,0x12}, // '$'
    {0x23,0x13,0x08,0x64,0x62}, // '%'
    {0x36,0x49,0x55,0x22,0x50}, // '&'
    {0x00,0x05,0x03,0x00,0x00}, // '''
    {0x00,0x1C,0x22,0x41,0x00}, // '('
    {0x00,0x41,0x22,0x1C,0x00}, // ')'
    {0x14,0x08,0x3E,0x08,0x14}, // '*'
    {0x08,0x08,0x3E,0x08,0x08}, // '+'
    {0x00,0x50,0x30,0x00,0x00}, // ','
    {0x08,0x08,0x08,0x08,0x08}, // '-'
    {0x00,0x60,0x60,0x00,0x00}, // '.'
    {0x20,0x10,0x08,0x04,0x02}, // '/'
    {0x3E,0x51,0x49,0x45,0x3E}, // '0'
    {0x00,0x42,0x7F,0x40,0x00}, // '1'
    {0x42,0x61,0x51,0x49,0x46}, // '2'
    {0x21,0x41,0x45,0x4B,0x31}, // '3'
    {0x18,0x14,0x12,0x7F,0x10}, // '4'
    {0x27,0x45,0x45,0x45,0x39}, // '5'
    {0x3C,0x4A,0x49,0x49,0x30}, // '6'
    {0x01,0x71,0x09,0x05,0x03}, // '7'
    {0x36,0x49,0x49,0x49,0x36}, // '8'
    {0x06,0x49,0x49,0x29,0x1E}, // '9'
    {0x00,0x36,0x36,0x00,0x00}, // ':'
    {0x00,0x56,0x36,0x00,0x00}, // ';'
    {0x08,0x14,0x22,0x41,0x00}, // '<'
    {0x14,0x14,0x14,0x14,0x14}, // '='
    {0x00,0x41,0x22,0x14,0x08}, // '>'
    {0x02,0x01,0x51,0x09,0x06}, // '?'
    {0x32,0x49,0x79,0x41,0x3E}, // '@'
    {0x7E,0x11,0x11,0x11,0x7E}, // 'A'
    {0x7F,0x49,0x49,0x49,0x36}, // 'B'
    {0x3E,0x41,0x41,0x41,0x22}, // 'C'
    {0x7F,0x41,0x41,0x22,0x1C}, // 'D'
    {0x7F,0x49,0x49,0x49,0x41}, // 'E'
    {0x7F,0x09,0x09,0x09,0x01}, // 'F'
    {0x3E,0x41,0x49,0x49,0x7A}, // 'G'
    {0x7F,0x08,0x08,0x08,0x7F}, // 'H'
    {0x00,0x41,0x7F,0x41,0x00}, // 'I'
    {0x20,0x40,0x41,0x3F,0x01}, // 'J'
    {0x7F,0x08,0x14,0x22,0x41}, // 'K'
    {0x7F,0x40,0x40,0x40,0x40}, // 'L'
    {0x7F,0x02,0x0C,0x02,0x7F}, // 'M'
    {0x7F,0x04,0x08,0x10,0x7F}, // 'N'
    {0x3E,0x41,0x41,0x41,0x3E}, // 'O'
    {0x7F,0x09,0x09,0x09,0x06}, // 'P'
    {0x3E,0x41,0x51,0x21,0x5E}, // 'Q'
    {0x7F,0x09,0x19,0x29,0x46}, // 'R'
    {0x46,0x49,0x49,0x49,0x31}, // 'S'
    {0x01,0x01,0x7F,0x01,0x01}, // 'T'
    {0x3F,0x40,0x40,0x40,0x3F}, // 'U'
    {0x1F,0x20,0x40,0x20,0x1F}, // 'V'
    {0x3F,0x40,0x38,0x40,0x3F}, // 'W'
    {0x63,0x14,0x08,0x14,0x63}, // 'X'
    {0x07,0x08,0x70,0x08,0x07}, // 'Y'
    {0x61,0x51,0x49,0x45,0x43}, // 'Z'
    {0x00,0x7F,0x41,0x41,0x00}, // '['
    {0x02,0x04,0x08,0x10,0x20}, // '\'
    {0x00,0x41,0x41,0x7F,0x00}, // ']'
    {0x04,0x02,0x01,0x02,0x04}, // '^'
    {0x40,0x40,0x40,0x40,0x40}  // '_'
};

const char *qr_esplay =
    "####################################################################################\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#.....#######...#.##.#...##.#######.......#####..####.####..#......###..#...#......#\n"
    "#.....#.....#.#.#..######.#.#.....#.......#.....#.....#...#.#.....#...#..#.#.......#\n"
    "#.....#.###.#.....##.#...#..#.###.#.......####...###..####..#.....#####...#........#\n"
    "#.....#.###.#.###.#.#.##..#.#.###.#.......#.........#.#.....#.....#...#...#........#\n"
    "#.....#.###.#..#......#.###.#.###.#.......#####.####..#.....#####.#...#...#........#\n"
    "#.....#.....#.##.##..##...#.#.....#................................................#\n"
    "#.....#######.#.#.#.#.#.#.#.#######................................................#\n"
    "#..............###..##....#..............#######################################...#\n"
    "#.....#####.####.#...#.#..##.#.#.#.................................................#\n"
    "#......###.#..#.#.###.#####.###...#................................................#\n"
    "#......#.#..###.#..###........#....................................................#\n"
    "#......#####.#....##.##.###....#.#.........####..###...###..#...#..................#\n"
    "#.....#..####.###.#.#..##......##.........#.....#.....#...#.##..#..................#\n"
    "#.....##..#..#........###.#####...#........###..#.....#####.#.#.#..................#\n"
    "#.....#.##..#######..#....##..###.............#.#.....#...#.#..##..................#\n"
    "#.....#####.....##..##...######..#........####...###..#...#.#...#..................#\n"
    "#.....#....##.#.##...###.#.#.#.##..................................................#\n"
    "#.....####.#.####.#####.##.####.#.#................................................#\n"
    "#.....#.#.#.##.....#####..#.###.#..........###...###..####..#####..................#\n"
    "#.....#....#...##.##....#.###....#........#.....#...#.#...#.#......................#\n"
    "#.....#.#.###...#.#.####.######.###.......#.....#...#.#...#.####...................#\n"
    "#.............###....##...#...#####.......#.....#...#.#...#.#......................#\n"
    "#.....#######.##.##..##..##.#.###..........###...###..####..#####..................#\n"
    "#.....#.....#...##..###..##...#..#.................................................#\n"
    "#.....#.###.#.#..#...#.#..#####.#..................................................#\n"
    "#.....#.###.#.#.#.#########....####........###..#####.#####.#...#.#...#.####.......#\n"
    "#.....#.###.#.##...#####.#########........#.......#.....#...#...#.#...#.#...#......#\n"
    "#.....#.....#.#.#.##..#.#.##.#.#.#........#.###...#.....#...#####.#...#.####.......#\n"
    "#.....#######.##..#.#..###..###.#.........#...#...#.....#...#...#.#...#.#...#......#\n"
    "#..........................................###..#####...#...#...#..###..####.......#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "#..................................................................................#\n"
    "####################################################################################";


const char *rudi =
    "......................................................................\n"
    "......................................................................\n"
    "............................##########................................\n"
    "..........................##############..............................\n"
    ".........................################.............................\n"
    "........................######..##########............................\n"
    ".......................######....##########...........................\n"
    "...................##########.##.###########..........................\n"
    "...............##############.##.############.........................\n"
    "............##################################........................\n"
    "..........#####################################.......................\n"
    "............####################################......................\n"
    "...............##################################.....................\n"
    "...................###############################....................\n"
    ".......................############################...................\n"
    "........................############################..................\n"
    ".........................############################.................\n"
    "..........................############################................\n"
    "...........................############################...............\n"
    "............................############################..............\n"
    ".............................############################.............\n"
    "..............................############################............\n"
    "...............................############################...........\n"
    "................................############################..........\n"
    ".................................###########################..........\n"
    "..................................#####################..###..........\n"
    "...................................##############.........##..........\n"
    "..................................###.......###.......................\n"
    "................................######....######......................\n"
    "......................................................................\n";

    const char *rudi2 =
    "......................................................................\n"
    "......................................................................\n"
    "......................................................................\n"
    "......................................................................\n"
    "......................................................................\n"
    "............................##########................................\n"
    "..........................##############..............................\n"
    ".........................################.............................\n"
    "........................######..##########............................\n"
    ".......................######....##########...........................\n"
    "...................##########.##.###########..........................\n"
    "...............##############.##.############.........................\n"
    "............##################################........................\n"
    "..........#####################################.......................\n"
    "............####################################......................\n"
    "...............##################################.....................\n"
    "...................###############################....................\n"
    ".......................############################...................\n"
    "........................############################..................\n"
    "...........................############################...............\n"
    "............................############################..............\n"
    ".............................############################.............\n"
    "..............................############################............\n"
    "...............................############################...........\n"
    "................................############################..........\n"
    ".................................###########################..........\n"
    "..................................#####################..###..........\n"
    "...................................##############.........##..........\n"
    "..................................###.......###.......................\n"
    "................................######....######......................\n"
    "......................................................................\n";

    const char *nut =
    "....#####....\n"
    "..#########..\n"
    ".####...####.\n"
    "####.....####\n"
    "####......###\n"
    "#####........\n"
    ".#####.......\n"
    "..#####......\n"
    "...###.......";


spi_device_handle_t spi;
uint8_t framebuffer[BUF_SIZE];

// OS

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
        playsnowdoge();
        reset_idle_timer();
    }else if(ReadButton1(BUTTON2)== 1 && courserpos == 1)
    {
        vTaskDelay(pdMS_TO_TICKS(200)); // Kurzes Entprellen   
        reset_idle_timer(); 
        clean();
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
        feedrudi();
        reset_idle_timer();
    }else if(ReadButton1(BUTTON2) == 1 && courserpos == 3)
    {
        reset_idle_timer();
        clean();
        lcd_printf_art(0, 0, "%s", qr_esplay);
        lcd_update();
        sleep(5);
        clean();
        lcd_printf(0,pos + moveDown, "Press 1 and 2\n\nFor Menu" );
        lcd_update();
        returnTomenu();
        reset_idle_timer();
    }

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


// Button
void initButton()
{
       // Konfiguration für den GPIO-Pin BUTTON 1festlegen
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON1) | (1ULL << BUTTON2),
        .mode = GPIO_MODE_INPUT,               // Als Eingang setzen
        .pull_up_en = GPIO_PULLUP_ENABLE,      // Internen Pull-up aktivieren
        .pull_down_en = GPIO_PULLDOWN_DISABLE, // Pull-down deaktivieren
        .intr_type = GPIO_INTR_DISABLE         // Keine Interrupts nutzen
    };
    gpio_config(&io_conf);
    
}

// 
int ReadButton1(gpio_num_t button)
{
    if (gpio_get_level(button) == 0) 
    {
        vTaskDelay(pdMS_TO_TICKS(20));
        if (gpio_get_level(button) == 0) 
        {
            return 1;
        }
    }
    return 0;
}
// LCD
void lcd_send(const uint8_t *data, int len, int is_data) {
    gpio_set_level(PIN_DC, is_data);
    spi_transaction_t t = {
        .length = len * 8,
        .tx_buffer = data
    };
    spi_device_polling_transmit(spi, &t);
}


void lcd_cmd(uint8_t cmd) {
    lcd_send(&cmd, 1, 0);
    }
void lcd_draw_pixel(int x, int y, int color) {
    if (x < 0 || x >= LCD_W || y < 0 || y >= LCD_H) return;
    int index = x + (y / 8) * LCD_W;
    if (color)
        framebuffer[index] |= (1 << (y % 8));
    else
        framebuffer[index] &= ~(1 << (y % 8));
}

void lcd_update(void) {
    lcd_cmd(0x80); // X = 0
    lcd_cmd(0x40); // Y = 0
    lcd_send(framebuffer, BUF_SIZE, 1);
}

void lcd_clear(void) {
    lcd_cmd(0x80); // X = 0
    lcd_cmd(0x40); // Y = 0
    memset(framebuffer, 0, BUF_SIZE);
}

// Printf-Funktion für Pixel-Art
void lcd_printf_art(int start_x, int start_y, const char *fmt, ...) {
    const size_t buf_size = 10000;
    char *buf = (char *)malloc(10000);
    if (!buf) return;

    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, buf_size, fmt, args);
    va_end(args);

    int x = start_x;
    int y = start_y;

    for (int i = 0; *(buf + i) != '\0'; i++) {
        char c = *(buf + i );
        if (c == '\n') {
            x = start_x;
            y++;
        } else {
            if (c == '#' || c == '1') {
                lcd_draw_pixel(x, y, 1);
            } else if (c == '.' || c == '0') {
                lcd_draw_pixel(x, y, 0);
            }
            x++;
        }
    }

    free(buf);
}

void lcd_init(void) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIN_DC) | (1ULL << PIN_RST),
        .mode = GPIO_MODE_OUTPUT
    };
    gpio_config(&io_conf);

    spi_bus_config_t buscfg = {
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1
    };
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 2 * 1000 * 1000, // 2 MHz
        .mode = 0,
        .spics_io_num = PIN_CS,
        .queue_size = 1
    };

    spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
    spi_bus_add_device(SPI2_HOST, &devcfg, &spi);

    // Hardware-Reset
    gpio_set_level(PIN_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_set_level(PIN_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(50));

    // PCD8544 Initialisierung
    lcd_cmd(0x21); // Erweiterter Befehlssatz
    lcd_cmd(0xB8); // Kontrast (bei Bedarf 0xB0 bis 0xCF testen)
    lcd_cmd(0x04); // Temperaturkoeffizient
    lcd_cmd(0x14); // Bias 1:48
    lcd_cmd(0x20); // Standard-Befehlssatz
    lcd_cmd(0x0C); // Normaler Modus
}


// Kompakter 5x7 ASCII-Font (Zeichen 32 ' ' bis 95 '_')


static void lcd_draw_char(int x, int y, char c) {
    // Kleinbuchstaben automatisch in Großbuchstaben umwandeln
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c < 32 || c > 95) c = '?';

    const uint8_t *glyph = font5x7[c - 32];
    for (int col = 0; col < 5; col++) {
        uint8_t line = glyph[col];
        for (int row = 0; row < 7; row++) {
            if (line & (1 << row)) {
                lcd_draw_pixel(x + col, y + row, 1);
            }
        }
    }
}

void lcd_printf(int x, int y, const char *fmt, ...) {
    char *buf = (char *)malloc(256);
    if (!buf) return;

    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, 256, fmt, args);
    va_end(args);

    int cur_x = x;
    int cur_y = y;

    for (int i = 0; *(buf + i) != '\0'; i++) {
        char c = *(buf + i);
        if (c == '\n') {
            cur_x = x;
            cur_y += 8; // 7px Zeichenhöhe + 1px Zeilenabstand
        } else {
            lcd_draw_char(cur_x, cur_y, c);
            cur_x += 6; // 5px Zeichenbreite + 1px Abstand
        }
    }
    free(buf);
}


// Clear LCD
void clean(void)
{
    lcd_clear();
    lcd_update();
}
// STORAGE
void init_nvs(void) {
    esp_err_t ret = nvs_flash_init();
    if(ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        nvs_flash_erase();
        nvs_flash_init();
    }
}

void save_string_nvs(const char* key, const char* value){
    nvs_handle_t handle;
    if (nvs_open("storage", NVS_READWRITE, &handle) == ESP_OK)
    {
        nvs_set_str(handle, key, value);
        nvs_commit(handle);
        nvs_close(handle);
    }
}

void load_string_nvs(const char* key, char* out_value, size_t max_len){
    nvs_handle_t handle;
    if(nvs_open("storage", NVS_READONLY, &handle) == ESP_OK){
        nvs_get_str(handle, key, out_value, &max_len);
        nvs_close(handle);
    }
}


// 1. int dauerhaft speichern
void save_int_nvs(const char* key, int32_t value) {
    nvs_handle_t my_handle;
    if (nvs_open("storage", NVS_READWRITE, &my_handle) == ESP_OK) {
        nvs_set_i32(my_handle, key, value);
        nvs_commit(my_handle); // Schreibt den Wert dauerhaft in den Flash
        nvs_close(my_handle);
    }
}

// 2. int wieder auslesen (gibt default_value zurück, falls noch nichts gespeichert ist)
int32_t load_int_nvs(const char* key, int32_t default_value) {
    nvs_handle_t my_handle;
    int32_t value = default_value;
    if (nvs_open("storage", NVS_READONLY, &my_handle) == ESP_OK) {
        nvs_get_i32(my_handle, key, &value);
        nvs_close(my_handle);
    }
    return value;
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
    int spawnCount = 0;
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
        // Print Frame 
        lcd_printf_art(0,0, "%s", frame);
        lcd_printf(3 , 40, "SCORE: %i", score);
        lcd_printf_art(x, y, "%s", heart);
        lcd_printf(LCD_W - 20, 40, "%i", Hscore);


        //Print Falling Flake (ENEMY)
        
        // Get Random Spawn 
        enemposY += fallspeed;
        for(int i = 0; i < SpawnMax; i++)
        {
            lcd_printf_art(enemposX[i], enemposY, "%s", flake);
        }
        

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

void feedrudi(void)
{
    int rudipase = 240;
    int nutposY = 48;
    int nutposX = 0;
    int nutsizeH = 9;
    int throwspeed = 2;
    int nutrandSpawnmax = 48;
    int nutrandSpawnmin = 1;
    int Spawn = 0;
    int pressed = 0;

    init_nvs();
    givenFood = load_int_nvs("FeedRudi", givenFood);
    while(true)
    {
        lcd_clear();

        Spawn = rand() % (nutrandSpawnmax - nutrandSpawnmin + 1) + nutrandSpawnmin;
        lcd_printf_art(nutposX, nutposY, "%s", nut);
        lcd_printf_art(nutposX, nutposY, "%s", nut);
        
        if(nutposY + nutsizeH >= LCD_H - 27)
            {
            clean();
            givenFood++;
            nutposX = Spawn;
            nutposY = 0;
            save_int_nvs("FeedRudi", givenFood);
            clean();
            pressed = 0;
            }

        if(ReadButton1(BUTTON1) == 1)
        {
            clean();
            nutposX = Spawn;
            nutposY = 0;
            pressed = 1;
        }

        if(ReadButton1(BUTTON2) == 1)
        {
        vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms Entprellzeit (Debounce)
        clean();
        lcd_printf(0, pos + moveDown, "Food Given:\n%i", givenFood);
        // vertrauens stuffen coming soon
        lcd_update();
        sleep(3);
        }
               // Get Random Spawn 
        if(pressed == 1)
        {
        nutposY += throwspeed;
        }


        lcd_printf_art(0, 15, "%s", rudi);  
        lcd_printf_art(nutposX, nutposY, "%s", nut);
    
        lcd_update();
        vTaskDelay(pdMS_TO_TICKS(rudipase));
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
    int PlayerH = 8;
    int PlayerW = 10;

    int score = 0;
   int hscorespace = 0;


    int enemY[3] = {0};   // Horizontal Pos 3 Gegner 
    int enemX[3] = {0};  // Vertikale Positionen der 3 Gegner
    int EnemH = 8;
    int EnemW = 10;
    int SpawnMax = 3;
    int enemSpeed = 2;
    int Respawnpase = 120;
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
        lcd_printf_art(0, 0, "%s", frame);
        if (bullY  <= LCD_W + bullW) {
            lcd_printf_art(bullY, bullX, "%s", bullet);
        }
        lcd_printf_art(Py, Px, "%s", heart);

        for (int i = 0; i < SpawnMax; i++)
        {
            lcd_printf_art(enemY[i], enemX[i], "%s", flake);
        }
        lcd_printf(4,4, "Hits: %i", score);
        


        // Game Over: Oben oder unten an den Rand gestoßen
        if (Px <= -PlayerH / 2 || Px + PlayerH >= LCD_H + PlayerH / 2)
        {
            lcd_clear();
            lcd_printf(15, 20, "GAME OVER");
            lcd_printf(22, 30, "BEST:%i", hscorespace);
            lcd_printf_art(12, 30, "%s", heart);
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

        lcd_update();
        vTaskDelay(pdMS_TO_TICKS(pase));
        if(returnTomenu() == 1)
        {
        clean();
        return;
        }
    }
}
