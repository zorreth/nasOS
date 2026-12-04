.PHONY: all build

all: build

build:
	mkdir -p ./out

	i686-elf-as ./src/boot.s -o ./out/boot.o
	i686-elf-gcc -c ./src/kernel.c -o ./out/kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -T ./src/linker.ld -o ./out/nasOS -ffreestanding -O2 -nostdlib ./out/boot.o ./out/kernel.o -lgcc

	qemu-system-i386 -kernel ./out/nasOS
