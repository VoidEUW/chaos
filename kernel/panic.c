// kernel/panic.c — Panic-Handler

#include "../include/kernel/panic.h"
#include "../include/drivers/vga.h"

void kernel_panic(const char* message) {
    vga_set_color(vga_entry_color(COLOR_WHITE, COLOR_RED));
    vga_puts("\n\n  *** KERNEL PANIC ***\n  ");
    vga_puts(message);
    vga_puts("\n  System halted.");
    __asm__ volatile("cli; hlt");
}