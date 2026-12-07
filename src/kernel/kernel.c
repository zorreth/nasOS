#include "../drivers/keyboard.h"
#include "../terminal/terminal.h"
#include <stdint.h>

void kernel_main(void) {
  terminal_initialize();
  terminal_writestring("> ");

  while (1) {
    if (!is_data_available())
      continue;

    uint8_t data_byte = get_data_byte();
    if (data_byte & 0x80)
      continue;

    char c = translate_data_byte(data_byte);

    if (!c)
      continue;

    if (c == '\r') {
      continue;
    }

    terminal_putchar(c);
  }
}
