include ../variables.mk

PREFIX = lib_

C_SOURCES = $(wildcard *.c)
ASM_SOURCES = $(wildcard *.asm)

C_OBJS = $(patsubst %.c,../$(BUILD_DIR)/$(PREFIX)%.o,$(C_SOURCES))
ASM_OBJS = $(patsubst %.asm,../$(BUILD_DIR)/$(PREFIX)%.o,$(ASM_SOURCES))

LIB_OBJS = $(C_OBJS) $(ASM_OBJS)

all: ../$(BUILD_DIR)/libc.a

../$(BUILD_DIR)/$(PREFIX)%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

../$(BUILD_DIR)/$(PREFIX)%.o: %.asm
	$(ASM) $(ASM_FLAGS) $< -o $@

../$(BUILD_DIR)/libc.a: $(LIB_OBJS)
	ar rcs $@ $^
