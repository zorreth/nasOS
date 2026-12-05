#include "../cpu/io.h"
#include "../libc/str.h"
#include "../terminal/terminal.h"

void kernel_main(void) {
  terminal_initialize();

  char buf[32];

  while (1) {
    uint8_t status = inb(0x60);
    kitoa(status, buf, 10);
    terminal_writestring(buf);
    terminal_writestring("\n");
  }
}
