CC = clang
LD = ld.lld
ASM = nasm

BOOT_DIR = boot
KERNEL_DIR = kernel
LIB_DIR = lib
BUILD_DIR = build
BIN_DIR = bin
DRIVER_DIR = drivers

ASM_FLAGS = -f elf32
CFLAGS = -target i386-pc-none-elf -ffreestanding -m32 -nostdlib \
         -fno-stack-protector -fno-pic -Wall -Wextra -I../include \
		 -I../include/lib
# LDFLAGS = -m elf_i386 -nostdlib -Ttext=0x1000 --oformat binary
LDFLAGS = -m elf_i386 -nostdlib -T ../linker.ld --oformat binary
