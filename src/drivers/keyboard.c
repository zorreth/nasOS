#include "../cpu/io.h"

#include <stdbool.h>
#include <stdint.h>

bool is_data_available() {
  uint8_t status = inb(0x64);
  return status & (1 << 0);
}

uint8_t get_data_byte() { return inb(0x60); }
