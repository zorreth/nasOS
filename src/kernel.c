#include "str.h"
#include "terminal.h"

void kernel_main(void) {
  terminal_initialize();

  char buffer[32];
  int color = 0;

  for (int i = 0; i < 10000000; i++) {
    terminal_setcolor(color++);

    if (color == 15)
      color = 0;

    kitoa(i, buffer, 10);
    terminal_writestring(buffer);
  }
}
