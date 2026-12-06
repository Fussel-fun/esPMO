#ifndef ESPSTORE_H
#define ESPSTORE_H



int32_t load_int_nvs(const char* key, int32_t default_value);

void save_int_nvs(const char* key, int32_t value);

void load_string_nvs(const char* key, char* out_value, size_t max_len);

void save_string_nvs(const char* key, const char* value);

void init_nvs(void);

#endif