#include "../drivers/keyboard.h"
#include "../drivers/vga.h"
#include "../libc/str.h"
#include <stddef.h>

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t *terminal_buffer = (uint16_t *)VGA_MEMORY;

void terminal_initialize(void) {
  terminal_row = 0;
  terminal_column = 0;
  terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

  for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      const size_t index = y * VGA_WIDTH + x;
      terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
  }
}

void terminal_setcolor(uint8_t color) { terminal_color = color; }

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
  const size_t index = y * VGA_WIDTH + x;
  terminal_buffer[index] = vga_entry(c, color);
}

void terminal_scroll() {
  size_t terminal_buffer_size = VGA_WIDTH * VGA_HEIGHT;

  for (size_t i = VGA_WIDTH; i < terminal_buffer_size; i++) {
    terminal_buffer[i - VGA_WIDTH] = terminal_buffer[i];
  }

  for (size_t x = 0; x < VGA_WIDTH; x++) {
    terminal_putentryat(' ', terminal_color, x, VGA_HEIGHT - 1);
  }

  terminal_row = VGA_HEIGHT - 1;
}

void terminal_putchar(char c) {
  if (c == '\n') {
    terminal_column = 0;
    if (++terminal_row == VGA_HEIGHT)
      terminal_scroll();
    return;
  }

  if (c == '\b') {
    if (terminal_column > 2) {
      terminal_column--;
      terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
    }
    return;
  }

  terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
  if (++terminal_column == VGA_WIDTH) {
    terminal_column = 0;
    if (++terminal_row == VGA_HEIGHT)
      terminal_scroll();
  }
}

void terminal_write(const char *data, size_t size) {
  for (size_t i = 0; i < size; i++)
    terminal_putchar(data[i]);
}

void terminal_writestring(const char *data) {
  terminal_write(data, kstrlen(data));
}

char *read_input() {
  static char input[256];
  size_t input_length = 0;

  while (1) {
    if (!is_data_available())
      continue;

    uint8_t data_byte = get_data_byte();
    if (data_byte & 0x80)
      continue;

    char c = translate_data_byte(data_byte);

    if (!c)
      continue;

    terminal_putchar(c);

    if (c == '\r' || c == '\n') {
      input[input_length] = '\0';
      return input;
    }

    if (c == '\b') {
      if (input_length > 0) {
        input_length--;
      }
      continue;
    }

    if (input_length < sizeof(input) - 1)
      input[input_length++] = c;
  }
}
