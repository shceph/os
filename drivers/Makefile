include ../variables.mk

PREFIX = driver_

SRC_FILES := $(shell find -name '*.c')
OBJ_FILES := $(addprefix ../$(BUILD_DIR)/$(PREFIX), $(notdir $(SRC_FILES:.c=.o)))

$(OBJ_FILES): $(SRC_FILES)
	$(CC) $(CFLAGS) -c $< -o $@
