// kernel/main.c — Kernel-Einstiegspunkt
//
// kernel_main() wird aus boot.asm aufgerufen, nachdem der Stack eingerichtet ist.

#include "kernel/idt.h"
#include "kernel/scheduler.h"
#include "kernel/panic.h"
#include "kernel/shutdown.h"
#include "kernel/process.h"
#include "kernel/pmm.h"
#include "drivers/vga.h"
#include "drivers/keyboard.h"
#include "drivers/timer.h"
#include "lib/vfs.h"
#include "../user/sbin/shell/shell.h"

// === Kernel-Einstiegspunkt ===
void kernel_main(uint32_t multiboot_magic, void *multiboot_info)
{
    // (void)multiboot_info; // Noch nicht verwendet

    // 1. VGA-Treiber: ab jetzt können wir Text ausgeben
    vga_init();

    // Banner
    vga_set_color(vga_entry_color(COLOR_WHITE, COLOR_BLACK));
    vga_puts("  ___  ___ \n");
    vga_puts(" |   \\/ __|\n");
    vga_puts(" | |) \\__ \\\n");
    vga_puts(" |___/|___/  VoidOS v0.1\n");
    vga_puts("             ein Lern-Betriebssystem\n\n");

    // Multiboot-Check
    vga_set_color(vga_entry_color(COLOR_DARK_GREY, COLOR_BLACK));
    if (multiboot_magic == 0x2BADB002)
    {
        vga_puts("[OK] GRUB Multiboot erkannt\n");
    }
    else
    {
        kernel_panic("Kein Multiboot-Bootloader");
    }

    pmm_init((multiboot_info_t *)multiboot_info);
    vga_puts("[OK] PMM initialisiert\n");

    // 2. IDT: Interrupt-Tabelle einrichten
    vga_set_color(vga_entry_color(COLOR_DARK_GREY, COLOR_BLACK));
    idt_init();
    vga_puts("[OK] IDT initialisiert (256 Eintraege)\n");

    // 3. Timer: 100 Hz (alle 10ms ein Interrupt)
    timer_init(100);
    vga_puts("[OK] PIT Timer @ 100 Hz\n");

    // 4. Keyboard
    keyboard_init();
    vga_puts("[OK] PS/2 Keyboard bereit\n");

    // 5. Scheduler
    scheduler_init();
    vga_puts("[OK] Scheduler initialisiert\n");

    // 7. Interrupts aktivieren
    __asm__ volatile("sti");
    vga_puts("[OK] Interrupts aktiviert\n\n");

    // 8. Shell starten (läuft im Kernel-Kontext)
    // Die Hintergrundprozesse laufen durch timer-getriggerte yields.
    int pid_vfs = process_create("vfs", vfs_server);
    if (pid_vfs < 0)
    {
        kernel_panic("Konnte VFS-Server nicht erstellen!");
    }

    int pid_shell = process_create("shell", shell);
    if (pid_shell < 0)
    {
        kernel_panic("Konnte Shell-Prozess nicht erstellen!");
    }

    void *first = pmm_alloc_page();
    vga_printf("[pmm] first alloc: 0x%x\n", (uint32_t)first);
    pmm_free_page(first); // FIXME: alle 3 entfernen

    while (1)
    {
        scheduler_yield();
        __asm__ volatile("hlt");
    }
}