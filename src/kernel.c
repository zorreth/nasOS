#include "str.h"
#include "terminal.h"

void kernel_main(void) {
  terminal_initialize();

  char buffer[32];

  for (int i = 0; i <= 10000; i++) {
    kitoa(i, buffer, 10);
    terminal_writestring("number ");
    terminal_writestring(buffer);
    terminal_writestring("\n");
  }
}
