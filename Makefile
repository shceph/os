include variables.mk

all: $(BIN_DIR)/os.img

$(BIN_DIR)/boot.bin: $(BOOT_DIR)/boot.asm
	@mkdir -p $(BIN_DIR)
	@mkdir -p $(BUILD_DIR)
	$(ASM) -f bin $< -o $@

DRIVER_SRC := $(shell find drivers -name '*.c')
DRIVER_OBJ := $(addprefix driver_, $(notdir $(DRIVER_SRC:.c=.o)))
KERNEL_SOURCES := $(wildcard kernel/*.c) $(wildcard kernel/*.asm)
$(BIN_DIR)/kernel.bin: $(BUILD_DIR)/libc.a $(KERNEL_SOURCES) $(BUILD_DIR)/$(DRIVER_OBJ)
	$(MAKE) -C $(KERNEL_DIR)

LIB_SOURCES := $(wildcard lib/*.c)
$(BUILD_DIR)/libc.a:
	$(MAKE) -C $(LIB_DIR)

$(BUILD_DIR)/$(DRIVER_OBJ): $(DRIVER_SRC)
	$(MAKE) -C $(DRIVER_DIR)

$(BIN_DIR)/os.img: $(BIN_DIR)/boot.bin $(BIN_DIR)/kernel.bin
	dd if=$(BIN_DIR)/boot.bin > $@
	dd if=$(BIN_DIR)/kernel.bin >> $@
	dd if=/dev/zero bs=512 count=8 >> $@

run: $(BIN_DIR)/os.img
	qemu-system-i386 -drive format=raw,file=$<,index=0,media=disk -d int -serial stdio

clean:
	rm -rf $(BIN_DIR) $(BUILD_DIR)

.PHONY: all clean run
