# Makefile — myOS Build-System
#
# Voraussetzungen:
#   - i686-elf-gcc  (Cross-Compiler, kein Host-Toolchain!)
#   - i686-elf-ld   (Cross-Linker)
#   - nasm          (Assembler)
#   - grub-mkrescue + xorriso  (für das bootbare ISO)
#   - qemu-system-i386  (für den Test)
#
# Installation auf macOS:  brew install i686-elf-gcc i686-elf-binutils nasm xorriso
# Installation auf Ubuntu: Siehe README.md (Cross-Compiler selbst bauen oder PPA)

# === Toolchain ===
CC      := i686-elf-gcc
LD      := i686-elf-gcc
ASM     := nasm
MKISO   := grub-mkrescue

# === Flags ===
CFLAGS  := -std=gnu99 -ffreestanding -O2 -Wall -Wextra \
           -fno-stack-protector -fno-builtin -nostdlib \
           -I include

ASMFLAGS := -f elf32

LDFLAGS  := -ffreestanding -nostdlib -T linker.ld \
            -lgcc

# === Quelldateien ===
C_SRCS   := kernel/kernel.c \
             kernel/idt.c \
             kernel/scheduler.c \
             drivers/vga.c \
             drivers/keyboard.c \
             drivers/timer.c

ASM_SRCS := boot/boot.asm \
            kernel/idt_asm.asm

# Object-Dateien (in build/ ablegen)
C_OBJS   := $(patsubst %.c,   build/%.o, $(C_SRCS))
ASM_OBJS := $(patsubst %.asm, build/%.o, $(ASM_SRCS))
ALL_OBJS := $(ASM_OBJS) $(C_OBJS)

# === Targets ===
.PHONY: all iso run clean dirs

all: dirs build/myos.bin

# Binary aus Object-Dateien linken
build/myos.bin: $(ALL_OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(ALL_OBJS)
	@echo ">> Kernel gebaut: $@"
	@grub-file --is-x86-multiboot $@ && echo ">> Multiboot-Check: OK" || echo "!! Multiboot-Check: FEHLER"

# C-Dateien kompilieren
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Assembly-Dateien assemblieren
build/%.o: %.asm
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

# Bootbares ISO-Image erstellen
iso: build/myos.bin
	mkdir -p build/iso/boot/grub
	cp build/myos.bin build/iso/boot/myos.bin
	cp grub/grub.cfg  build/iso/boot/grub/grub.cfg
	$(MKISO) -o build/myos.iso build/iso
	@echo ">> ISO erstellt: build/myos.iso"

# In QEMU starten (ohne ISO, direkt das Binary — schneller)
run: build/myos.bin
	qemu-system-i386 \
		-kernel build/myos.bin \
		-m 32M \
		-no-reboot \
		-no-shutdown \
		-monitor stdio

# Mit ISO booten (realistischer — GRUB lädt)
run-iso: iso
	qemu-system-i386 \
		-cdrom build/myos.iso \
		-m 32M \
		-no-reboot \
		-no-shutdown

# Mit GDB-Stub (Debugger anschließen mit: gdb build/myos.bin → target remote :1234)
debug: build/myos.bin
	qemu-system-i386 \
		-kernel build/myos.bin \
		-m 32M \
		-no-reboot \
		-s -S &
	@echo ">> QEMU wartet auf GDB. Verbinden mit: gdb build/myos.bin -ex 'target remote :1234'"

dirs:
	@mkdir -p build/boot build/kernel build/drivers

clean:
	rm -rf build/
	@echo ">> Build-Verzeichnis geleert"
