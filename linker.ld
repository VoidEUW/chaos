/* linker.ld — Beschreibt das Layout des fertigen Kernel-Binaries im Speicher.
   GRUB lädt den Kernel ab 1MB (0x100000). Sections werden in dieser Reihenfolge platziert. */

ENTRY(_start)

SECTIONS {
    . = 0x40000000;        /* ARM virt Ladeadresse */

    .text : {
        *(.text)
    }

    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .stack (NOLOAD) : {
        . = ALIGN(16);
        __stack_start = .;
        . += 0x10000;      /* 64KB Stack */
        __stack_top = .;
    }

    .bss : {
        __bss_start = .;   /* Symbol für boot.s */
        *(.bss)
        *(COMMON)
        __bss_end = .;     /* Symbol für boot.s */
    }
}
