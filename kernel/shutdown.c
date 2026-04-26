// sbin/shutdown.c — Shutdown-Programm

#include "../include/kernel/idt.h"
#include "../include/drivers/vga.h"

void kernel_shutdown(void)
{
    vga_set_color(vga_entry_color(COLOR_LIGHT_CYAN, COLOR_BLACK));
    vga_puts("\n\n  *** SYSTEM SHUTDOWN ***\n");
    vga_puts("  Das System wird jetzt heruntergefahren.\n");
    vga_puts("  Alle Prozesse werden gestoppt, und die CPU wird in einen sicheren Zustand versetzt.\n");

    // Hier könntest du noch weitere Aufräumarbeiten machen, z.B. alle Prozesse beenden,
    // offene Dateien schließen, etc. In diesem einfachen OS reicht es aber, die CPU zu stoppen.

    __asm__ volatile("cli; hlt"); // Interrupts deaktivieren und CPU anhalten
                                  // Sicherheitsnetz falls hlt unterbrochen wird
    while (1)
    {
    }
}