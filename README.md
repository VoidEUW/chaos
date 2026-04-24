# myOS — Ein Lern-Betriebssystem in C

Ein minimales 32-Bit x86-Betriebssystem zum Verstehen der Kernkonzepte.
Läuft ausschließlich in QEMU — kein echter Rechner nötig oder gefährdet.

## Was ist drin?

| Komponente        | Datei                        | Was du lernst                          |
|-------------------|------------------------------|----------------------------------------|
| Bootloader        | `boot/boot.asm`              | Multiboot, Stack-Init, Real→Protected  |
| VGA-Treiber       | `drivers/vga.c`              | Memory-mapped I/O, Hardware-Zugriff    |
| IDT + PIC         | `kernel/idt.c`, `idt_asm.asm`| Interrupts, Exceptions, PIC-Remapping  |
| Timer (PIT)       | `drivers/timer.c`            | Hardware-Timer, Preemption             |
| Keyboard          | `drivers/keyboard.c`         | Scancodes, Ringpuffer, IRQ-Handler     |
| Scheduler         | `kernel/scheduler.c`         | Context Switching, Round-Robin         |
| Shell             | `kernel/kernel.c`            | Kernel-Space Programme                 |

## Voraussetzungen

### macOS (einfachster Weg via Homebrew)
```bash
# Cross-Compiler (kompiliert i686-elf Code, kein macOS-ABI!)
brew install i686-elf-gcc i686-elf-binutils

# Assembler und QEMU
brew install nasm qemu

# Für ISO-Erstellung (optional)
brew install xorriso
```

### Ubuntu / Debian
```bash
# Nasm und QEMU aus dem Paketmanager
sudo apt install nasm qemu-system-x86 xorriso

# Cross-Compiler: entweder selbst bauen (OSDev Wiki: GCC Cross-Compiler)
# oder das i686-elf-gcc PPA nutzen:
sudo add-apt-repository ppa:midipix/toolchain
sudo apt update
sudo apt install i686-elf-gcc i686-elf-binutils
```

### Arch Linux
```bash
sudo pacman -S nasm qemu-system-x86 xorriso
# Cross-Compiler aus dem AUR:
yay -S cross-i686-elf-gcc cross-i686-elf-binutils
```

## Bauen und Starten

```bash
# Klonen (oder entpacken)
cd myos/

# Kernel bauen
make

# Direkt in QEMU starten (kein ISO — schneller zum Testen)
make run

# Bootbares ISO erstellen und mit GRUB starten
make iso
make run-iso

# Mit GDB debuggen
make debug
# In einem anderen Terminal:
gdb build/myos.bin -ex "target remote :1234"
```

## Shell-Befehle (wenn das OS läuft)

| Befehl     | Funktion                                    |
|------------|---------------------------------------------|
| `help`     | Alle Befehle anzeigen                       |
| `ps`       | Prozessliste mit Zustand und Tick-Zähler    |
| `clear`    | Bildschirm leeren                           |
| `uptime`   | Timer-Ticks seit Boot                       |
| `counters` | Zähler der drei Hintergrundprozesse         |
| `panic`    | Absichtlichen Kernel Panic auslösen (Demo!) |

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

Das ist Meilenstein 1 (alles läuft). Nächste Schritte:

- **M2 — Speicherverwaltung**: Physischer Allocator (Buddy System oder Bitmap),
  dann virtueller Speicher mit Paging (CR3-Register, Page Tables)
- **M3 — User Space**: Privilege Level wechseln (Ring 0 → Ring 3),
  System Calls via Software-Interrupt (INT 0x80)
- **M4 — Filesystem**: Einfaches In-Memory-Filesystem (wie ein RAM-Disk),
  dann ext2 oder FAT auf einem virtuellen Disk-Image
- **M5 — ELF-Loader**: ELF-Binaries aus dem Filesystem laden und als Prozess starten

## Wichtige Ressourcen

- **OSDev Wiki** (https://wiki.osdev.org) — Die wichtigste Referenz überhaupt
- **James Molloy's Kernel Tutorial** — Klassischer Einstieg (ähnliche Architektur)
- **Intel IA-32 Manuals** — Primärquelle für alles hardware-nahe
- **Bran's Kernel Tutorial** — Gut für IDT/PIC-Verständnis

## Häufige Probleme

**"Multiboot-Check: FEHLER"**: Linker.ld oder boot.asm falsch konfiguriert.
Stelle sicher, dass der `.multiboot`-Abschnitt an Adresse 1M beginnt.

**QEMU startet, aber schwarzer Bildschirm**: VGA-Treiber schreibt möglicherweise
an die falsche Adresse. Prüfe ob `0xB8000` korrekt als `uint16_t*` gecastet ist.

**Compiler-Fehler "undefined reference to..."**: Fehlende Quelldatei im Makefile.
Alle `.c` Dateien müssen in `C_SRCS` stehen.

**"i686-elf-gcc not found"**: Cross-Compiler nicht installiert oder nicht im PATH.
Auf macOS: `export PATH="/usr/local/opt/i686-elf-gcc/bin:$PATH"` in `.zshrc`.
