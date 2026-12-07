#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>

bool is_data_available();
uint8_t get_data_byte();
char translate_data_byte(uint8_t data_byte);

#endif
