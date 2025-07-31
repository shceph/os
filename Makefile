CC = clang
LD = ld.lld
ASM = nasm

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

ASM_FLAGS = -f elf32
CFLAGS = -target i386-pc-none-elf -ffreestanding -m32 -nostdlib \
         -fno-stack-protector -fno-pic -Wall -Wextra
LDFLAGS = -m elf_i386 -nostdlib -Ttext=0x1000 --oformat binary

all: $(BIN_DIR)/os.img

$(BIN_DIR)/boot.bin: $(SRC_DIR)/boot.asm
	@mkdir -p $(BIN_DIR)
	$(ASM) -f bin $< -o $@

$(BUILD_DIR)/kernel_asm.o: $(SRC_DIR)/kernel.asm
	@mkdir -p $(BUILD_DIR)
	$(ASM) $(ASM_FLAGS) $< -o $@

$(BUILD_DIR)/kernel_c.o: $(SRC_DIR)/kernel.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/kernel.bin: $(BUILD_DIR)/kernel_asm.o $(BUILD_DIR)/kernel_c.o
	$(LD) $(LDFLAGS) -o $@ $^

$(BIN_DIR)/os.img: $(BIN_DIR)/boot.bin $(BIN_DIR)/kernel.bin
	@mkdir -p $(BIN_DIR)
	dd if=$(BIN_DIR)/boot.bin >> $@
	dd if=$(BIN_DIR)/kernel.bin >> $@
	dd if=/dev/zero bs=512 count=8 >> $@

run: $(BIN_DIR)/os.img
	qemu-system-i386 -drive format=raw,file=$<,index=0,media=disk

clean:
	rm -rf $(BIN_DIR) $(BUILD_DIR)

.PHONY: all clean run
