#include "../cpu/io.h"

#include <stdbool.h>
#include <stdint.h>

bool is_data_available() {
  uint8_t status = inb(0x64);
  return status & (1 << 0);
}

uint8_t get_data_byte() { return inb(0x60); }

static const char scancode_table[128] = {
    0,   27,  '1',  '2',  '3',  '4', '5', '6',  '7', '8', '9', '0',
    '-', '=', '\b', '\t', 'q',  'w', 'e', 'r',  't', 'y', 'u', 'i',
    'o', 'p', '[',  ']',  '\n', 0,   'a', 's',  'd', 'f', 'g', 'h',
    'j', 'k', 'l',  ';',  '\'', '`', 0,   '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm',  ',',  '.',  '/', 0,   '*',  0,   ' '};

char translate_data_byte(uint8_t data_byte) {
  if (data_byte >= sizeof(scancode_table))
    return 0;

  return scancode_table[data_byte];
}
