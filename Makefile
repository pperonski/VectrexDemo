# Vectrex build with CMOC
#
#   make          build the cartridge image
#   make run      build and start it in MAME
#   make clean    remove build output
 
TARGET    := demo.bin
 
SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
 
CC        := cmoc
CFLAGS    := --vectrex -O0 -I$(INC_DIR)
LDFLAGS   := --vectrex
 
EMU       := mame
EMUFLAGS  := vectrex -window -cart
 
# Sources from the project root (e.g. main.c) and from src/
SRCS := $(wildcard *.c) $(wildcard $(SRC_DIR)/*.c)
OBJS := $(addprefix $(BUILD_DIR)/,$(notdir $(SRCS:.c=.o)))
 
# Let make find each .c in either directory
vpath %.c . $(SRC_DIR)
HDRS := $(wildcard $(INC_DIR)/*.h)
 
ifeq ($(strip $(SRCS)),)
ifeq ($(filter clean,$(MAKECMDGOALS)),)
$(error No .c files found in './' or '$(SRC_DIR)/' (current directory: $(CURDIR)))
endif
endif
 
.PHONY: all run clean
 
all: $(TARGET)
 
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
 
# Every object is rebuilt when any header changes (simple and safe)
$(BUILD_DIR)/%.o: %.c $(HDRS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<
 
$(BUILD_DIR):
	mkdir -p $@
 
run: $(TARGET)
	$(EMU) $(EMUFLAGS) $(TARGET) -sound pulse -wavwrite test.wav
 
clean:
	rm -rf $(BUILD_DIR) $(TARGET) *.map *.lst *.link