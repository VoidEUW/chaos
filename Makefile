# Makefile — ChaOS Build-System

# === Toolchain ===
CC      := aarch64-elf-gcc
AS     := aarch64-elf-as
LD      := aarch64-elf-ld

# === Flags ===
CFLAGS  := -std=gnu99 -ffreestanding -nostdlib \
           -fno-stack-protector -fno-builtin -nostdlib \
           -I include

ASFLAGS :=

LDFLAGS  := -T linker.ld \

# === Quelldateien ===
AS_SRCS := arch/aarch64/boot/boot.s \
		   arch/aarch64/vectors.s

C_SRCS   := arch/aarch64/exceptions.c \
			kernel/main.c \
			drivers/uart.c

# Object-Dateien (in build/ ablegen)
C_OBJS   := $(patsubst %.c,   build/%.o, $(C_SRCS))
AS_OBJS := $(patsubst %.s, build/%.o, $(AS_SRCS))
ALL_OBJS := $(AS_OBJS) $(C_OBJS)

# === Targets ===
.PHONY: all dirs run clean

all: dirs build/chaos.bin
	@echo "[MAKE] ChaOS >> Finished"


dirs:
	@echo "[MAKE] ChaOS >> MKDIR build"
	@mkdir -p build/drivers
	@mkdir -p build/kernel
	@mkdir -p build/lib
	@mkdir -p build/arch/aarch64/boot

build/%.o: %.s
	@echo "[MAKE] ChaOS >> AS"
	$(AS) $(ASFLAGS) -c $< -o $@

build/%.o: %.c
	@echo "[MAKE] ChaOS >> GCC $(CFLAGS)"
	$(CC) $(CFLAGS) -c $< -o $@

build/chaos.bin: $(ALL_OBJS)
	@echo "[MAKE] ChaOS >> LD"
	$(LD) $(LDFLAGS) -o $@ $(ALL_OBJS)

run: build/chaos.bin
	qemu-system-aarch64 \
		-machine virt \
		-cpu cortex-a57 \
		-kernel build/chaos.bin \
		-nographic \
		-serial mon:stdio \
		-d int 2>&1 | head -50

clean:
	@echo "[MAKE] ChaOS >> Build-Verzeichnis leeren"
	rm -rf build/
	@echo "[MAKE] ChaOS >> Finished"