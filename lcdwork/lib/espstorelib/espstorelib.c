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
