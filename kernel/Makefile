include ../variables.mk

PREFIX = kernel_

C_SOURCES = $(wildcard *.c)
ASM_SOURCES = $(wildcard *.asm)

C_OBJS = $(patsubst %.c,../$(BUILD_DIR)/$(PREFIX)%.o,$(C_SOURCES))
ASM_OBJS = $(patsubst %.asm,../$(BUILD_DIR)/$(PREFIX)%_asm.o,$(ASM_SOURCES))

DRIVER_SRC := $(shell find ../drivers -name '*.c')
DRIVER_OBJ := $(addprefix ../$(BUILD_DIR)/driver_, $(notdir $(DRIVER_SRC:.c=.o)))
KERNEL_OBJS = $(ASM_OBJS) $(C_OBJS) $(DRIVER_OBJ)

all: ../$(BIN_DIR)/kernel.bin

../$(BUILD_DIR)/$(PREFIX)%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

../$(BUILD_DIR)/$(PREFIX)%_asm.o: %.asm
	$(ASM) $(ASM_FLAGS) $< -o $@

../$(BIN_DIR)/kernel.bin: $(KERNEL_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^ ../$(BUILD_DIR)/libc.a
