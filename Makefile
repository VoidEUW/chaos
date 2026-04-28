# Makefile — myOS Build-System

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
C_SRCS   := kernel/main.c \
             kernel/scheduler.c \
			 kernel/process.c \
			 kernel/panic.c \
			 kernel/pmm.c \
			 kernel/ipc.c \
			 kernel/shutdown.c \
			 kernel/spinlock.c \
             arch/x86/idt.c \
             drivers/vga.c \
             drivers/keyboard.c \
             drivers/timer.c \
			 lib/string.c \
			 lib/path.c \
			 lib/ulib.c \
			 user/sbin/shell/shell.c \
			 user/sbin/shell/commands.c \
			 user/sbin/shell/parser.c \
			 user/sbin/vfs/vfs.c \
			 user/bin/ls/ls.c \
			 user/bin/cat/cat.c \
			 user/bin/mkdir/mkdir.c \
			 user/bin/touch/touch.c \
			 user/bin/cd/cd.c \
			 user/bin/rm/rm.c \
			 user/bin/echo/echo.c

ASM_SRCS := arch/x86/boot/boot.asm \
            arch/x86/idt_asm.asm

# Object-Dateien (in build/ ablegen)
C_OBJS   := $(patsubst %.c,   build/%.o, $(C_SRCS))
ASM_OBJS := $(patsubst %.asm, build/%.o, $(ASM_SRCS))
ALL_OBJS := $(ASM_OBJS) $(C_OBJS)

# === Targets ===
.PHONY: all iso run clean dirs

all: dirs build/myos.bin

build/myos.bin: $(ALL_OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(ALL_OBJS)
	@echo ">> Kernel gebaut: $@"

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: %.asm
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

iso: build/myos.bin
	mkdir -p build/iso/boot/grub
	cp build/myos.bin build/iso/boot/myos.bin
	cp arch/x86/boot/grub/grub.cfg build/iso/boot/grub/grub.cfg
	$(MKISO) -o build/myos.iso build/iso
	@echo ">> ISO erstellt: build/myos.iso"

run: build/myos.bin
	qemu-system-i386 \
		-kernel build/myos.bin \
		-m 32M \
		-no-reboot \
		-no-shutdown \
		-monitor stdio \
		-display cocoa,zoom-to-fit=on \

run-iso: iso
	qemu-system-i386 \
		-cdrom build/myos.iso \
		-m 32M \
		-no-reboot \
		-no-shutdown

debug: build/myos.bin
	qemu-system-i386 \
		-kernel build/myos.bin \
		-m 32M \
		-no-reboot \
		-s -S &
	@echo ">> QEMU wartet auf GDB. Verbinden mit: gdb build/myos.bin -ex 'target remote :1234'"

dirs:
	@mkdir -p build/arch/x86/boot \
	           build/kernel \
	           build/drivers \
			   build/user/sbin

clean:
	rm -rf build/
	@echo ">> Build-Verzeichnis geleert"