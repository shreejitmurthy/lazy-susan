
# Project
TARGET := susan
BUILD_DIR := build

# Compilers
CC := clang
CFLAGS := -std=c11 -Wall -Wextra -O2
OBJCFLAGS := -Wall -Wextra -O2

# Include directories
INCLUDES := -Ivendor -Ivendor/fontstash/src -Ivendor/cglm/include

# Sources
C_SOURCES := src/main.c
OBJC_SOURCES :=

# Platform-specific configuration
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    OBJC_SOURCES += src/sokol.m
    LDFLAGS += -framework Cocoa \
               -framework QuartzCore \
               -framework Metal \
               -framework MetalKit
else ifeq ($(OS),Windows_NT)
    C_SOURCES += src/sokol.c
    LDLIBS += -ld3d11 -ldxgi
else
    C_SOURCES += src/sokol.c
endif

# Object files
C_OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJC_OBJECTS := $(patsubst %.m,$(BUILD_DIR)/%.o,$(OBJC_SOURCES))
OBJECTS := $(C_OBJECTS) $(OBJC_OBJECTS)

# Build rules
.PHONY: all clean run

all: $(BUILD_DIR)/$(TARGET)

$(BUILD_DIR)/$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS) $(LDLIBS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.o: %.m
	@mkdir -p $(dir $@)
	$(CC) $(OBJCFLAGS) $(INCLUDES) -c $< -o $@

run: all
	./$(BUILD_DIR)/$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
