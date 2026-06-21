# Iron Harvest: Advance - GBA RTS Game
# devkitARM Makefile

# Toolchain
PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
AS      := $(PREFIX)as
OBJCOPY := $(PREFIX)objcopy

# devkitARM paths
DEVKITARM ?= /opt/devkitpro/devkitARM
LIBGBA   := $(DEVKITARM)/lib
LIBGBASDK := $(DEVKITARM)/../libgba

# GBA hardware flags
ARCH    := -mthumb-interwork -mthumb
CPU     := -mcpu=arm7tdmi

# Optimization
CFLAGS  := $(CPU) $(ARCH) -O2 -Wall -ffreestanding -nostdlib -fno-builtin
CFLAGS  += -Iinclude -Isrc/engine -Isrc/game -Isrc/game/units -Isrc/game/buildings
CFLAGS  += -Isrc/game/ai -Isrc/game/pathfinding -Isrc/assets -Isrc/data
CFLAGS  += -DGBA

# Linker flags
LDFLAGS := $(ARCH) -T linker.ld -nostdlib -lgba

# Source files
ENGINE_SRC := $(wildcard src/engine/*.c)
GAME_SRC   := $(wildcard src/game/*.c) $(wildcard src/game/units/*.c) $(wildcard src/game/buildings/*.c)
GAME_SRC   += $(wildcard src/game/ai/*.c) $(wildcard src/game/pathfinding/*.c)
ASSET_SRC  := $(wildcard src/assets/*.c)
DATA_SRC   := $(wildcard src/data/*.c)
MAIN_SRC   := src/main/main.c

ALL_SRC    := $(MAIN_SRC) $(ENGINE_SRC) $(GAME_SRC) $(ASSET_SRC) $(DATA_SRC)

# Object files
OBJ := $(ALL_SRC:.c=.o)

# Output
TARGET := iron_harvest
ROM    := $(TARGET).gba
ELF    := $(TARGET).elf

.PHONY: all clean

all: $(ROM)

$(ROM): $(ELF)
	$(OBJCOPY) -O binary $(ELF) $(ROM)
	@echo "Built: $(ROM)"
	@ls -la $(ROM)

$(ELF): $(OBJ) linker.ld
	$(CC) $(LDFLAGS) -o $(ELF) $(OBJ) $(LIBGBA)/libgba.a
	@echo "Linked: $(ELF)"

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(ELF) $(ROM)
	@echo "Cleaned build files"

# Print size info
size: $(ELF)
	$(PREFIX)size $(ELF)