# ChaOS - Ein Lernbetriebssystem

## Voraussetzungen

### macOS (einfachster Weg via Homebrew)

```bash
brew install aarch64-elf-gcc aarch64-elf-binutils

brew install qemu
```

## Bauen und Starten

```bash
# Klonen (oder entpacken)
cd chaos/

# Kernel bauen
make

# Direkt in QEMU starten
make run
```

## Projektstruktur

```
myos/
├── boot/
│   └── boot.asm          # CPU-Einstiegspunkt, Multiboot-Header, Stack
├── drivers/
│   ├── vga.c             # VGA Textmodus (0xB8000)
│   ├── keyboard.c        # PS/2 Keyboard via IRQ1
│   └── timer.c           # PIT Timer via IRQ0
├── kernel/
│   ├── kernel.c          # kernel_main(), Shell, Demo-Prozesse
│   ├── idt.c             # IDT-Setup, PIC-Remapping, Handler-Dispatch
│   ├── idt_asm.asm       # ISR/IRQ-Stubs (Assembly)
│   └── scheduler.c       # Round-Robin Scheduler, Context Switch
├── include/
│   ├── vga.h
│   ├── idt.h
│   ├── timer.h
│   ├── keyboard.h
│   └── scheduler.h
├── grub/
│   └── grub.cfg          # GRUB Bootmenü-Konfiguration
├── linker.ld             # Speicher-Layout des Kernels
└── Makefile
```

## Meilenstein-Roadmap

## Häufige Probleme