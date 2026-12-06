#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lcd5110lib.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "espmo.h"
#include "printing.h"






spi_device_handle_t spi;
uint8_t framebuffer[BUF_SIZE];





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


// Clear LCD
void clean(void)
{
    lcd_clear();
    lcd_update();
}

