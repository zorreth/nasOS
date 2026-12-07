.PHONY: all build

all: build

build:
	mkdir -p ./out

	i686-elf-as ./src/kernel/boot.s -o ./out/boot.o
	i686-elf-gcc -c ./src/kernel/kernel.c -o ./out/kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/terminal/terminal.c -o ./out/terminal.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/drivers/keyboard.c -o ./out/keyboard.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/libc/str.c -o ./out/str.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -T ./src/kernel/linker.ld -o ./out/nasOS -ffreestanding -O2 -nostdlib ./out/*.o -lgcc

	qemu-system-i386 -display cocoa,zoom-to-fit=on -kernel ./out/nasOS
