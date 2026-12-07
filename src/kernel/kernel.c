#include "../terminal/terminal.h"

void kernel_main(void) {
  terminal_initialize();

  while (1) {
    terminal_writestring("> ");

    const char *input = read_input();
    terminal_writestring(input);
    terminal_writestring("\n");
  }
}
