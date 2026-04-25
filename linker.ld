/* linker.ld — Beschreibt das Layout des fertigen Kernel-Binaries im Speicher.
   GRUB lädt den Kernel ab 1MB (0x100000). Sections werden in dieser Reihenfolge platziert. */

ENTRY(_start)

SECTIONS {
    . = 1M;                     /* Startadresse: 1 MB — GRUB-Konvention */

    .text ALIGN(4K) : {         /* Code-Segment: alle .text Sections */
        kernel_start = .;    /* ← Punkt wo Kernel anfängt */
        *(.multiboot)           /* Multiboot-Header MUSS ganz am Anfang stehen! */
        *(.text)
    }

    .rodata ALIGN(4K) : {       /* Read-only Daten (String-Literale, const) */
        *(.rodata)
    }

    .data ALIGN(4K) : {         /* Initialisierte globale/statische Variablen */
        *(.data)
    }

    .bss ALIGN(4K) : {          /* Uninitialisierte Variablen — werden auf 0 gesetzt */
        *(COMMON)
        *(.bss)
        kernel_end = .;      /* ← Punkt wo Kernel aufhört */
    }
}
