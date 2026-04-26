// drivers/vga.c — VGA Textmodus-Treiber Implementierung
//
// Schreibt direkt in den VGA-Textpuffer bei 0xB8000.
// Kein Betriebssystem, kein libc — pure Hardware-Kommunikation.

#include "../include/drivers/vga.h"
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((uint16_t *)0xB8000)

// === Interner Zustand des Treibers ===
static size_t vga_row = 0;
static size_t vga_col = 0;
static uint8_t vga_color;
static uint16_t *vga_buf;

// === Hilfsfunktion: Cursor via I/O-Ports setzen ===
// VGA-Controller ist über Port 0x3D4/0x3D5 erreichbar
static void update_cursor(void)
{
    uint16_t pos = vga_row * VGA_WIDTH + vga_col;
    // Port-Zugriff via Inline-Assembly (kein I/O-Header verfügbar)
    __asm__ volatile(
        "outb %0, %1"
        : : "a"((uint8_t)0x0F), "Nd"((uint16_t)0x3D4));
    __asm__ volatile(
        "outb %0, %1"
        : : "a"((uint8_t)(pos & 0xFF)), "Nd"((uint16_t)0x3D5));
    __asm__ volatile(
        "outb %0, %1"
        : : "a"((uint8_t)0x0E), "Nd"((uint16_t)0x3D4));
    __asm__ volatile(
        "outb %0, %1"
        : : "a"((uint8_t)((pos >> 8) & 0xFF)), "Nd"((uint16_t)0x3D5));
}

void vga_init(void)
{
    vga_color = vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK);
    vga_buf = VGA_MEMORY;
    vga_clear();
}

void vga_clear(void)
{
    for (size_t y = 0; y < VGA_HEIGHT; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            vga_buf[y * VGA_WIDTH + x] = vga_entry(' ', vga_color);
    vga_row = 0;
    vga_col = 0;
    update_cursor();
}

void vga_set_color(uint8_t color)
{
    vga_color = color;
}

// Bildschirm um eine Zeile nach oben scrollen
static void vga_scroll(void)
{
    // Alle Zeilen eine Position nach oben kopieren
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            vga_buf[y * VGA_WIDTH + x] = vga_buf[(y + 1) * VGA_WIDTH + x];
    // Letzte Zeile mit Leerzeichen füllen
    for (size_t x = 0; x < VGA_WIDTH; x++)
        vga_buf[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', vga_color);
    vga_row = VGA_HEIGHT - 1;
}

void vga_putchar(char c)
{
    if (c == '\n')
    {
        // Newline: Spalte auf 0, Zeile erhöhen
        vga_col = 0;
        if (++vga_row == VGA_HEIGHT)
            vga_scroll();
    }
    else if (c == '\r')
    {
        vga_col = 0;
    }
    else if (c == '\t')
    {
        // Tab: auf nächste 8er-Grenze springen
        vga_col = (vga_col + 8) & ~7;
        if (vga_col >= VGA_WIDTH)
        {
            vga_col = 0;
            if (++vga_row == VGA_HEIGHT)
                vga_scroll();
        }
    }
    else if (c == '\b')
    { // Backspace
        if (vga_col > 0)
        {
            vga_col--;
            vga_buf[vga_row * VGA_WIDTH + vga_col] = vga_entry(' ', vga_color);
        }
    }
    else
    {
        // Normales Zeichen in den Puffer schreiben
        vga_buf[vga_row * VGA_WIDTH + vga_col] = vga_entry(c, vga_color);
        if (++vga_col == VGA_WIDTH)
        {
            vga_col = 0;
            if (++vga_row == VGA_HEIGHT)
                vga_scroll();
        }
    }
    update_cursor();
}

void vga_puts(const char *str)
{
    for (size_t i = 0; str[i] != '\0'; i++)
        vga_putchar(str[i]);
}

// === Minimales printf: unterstützt %s, %d, %u, %x, %c ===
static void print_int(int n)
{
    if (n < 0)
    {
        vga_putchar('-');
        n = -n;
    }
    if (n == 0)
    {
        vga_putchar('0');
        return;
    }
    char buf[16];
    int i = 0;
    while (n > 0)
    {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i--)
        vga_putchar(buf[i]);
}

static void print_uint(unsigned int n)
{
    if (n == 0)
    {
        vga_putchar('0');
        return;
    }
    char buf[16];
    int i = 0;
    while (n > 0)
    {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i--)
        vga_putchar(buf[i]);
}

static void print_hex(unsigned int n)
{
    const char *digits = "0123456789abcdef";
    vga_puts("0x");
    char buf[8];
    int i = 0;
    if (n == 0)
    {
        vga_putchar('0');
        return;
    }
    while (n > 0)
    {
        buf[i++] = digits[n & 0xF];
        n >>= 4;
    }
    while (i--)
        vga_putchar(buf[i]);
}

void vga_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    for (size_t i = 0; fmt[i] != '\0'; i++)
    {
        if (fmt[i] != '%')
        {
            vga_putchar(fmt[i]);
            continue;
        }
        switch (fmt[++i])
        {
        case 's':
            vga_puts(va_arg(args, const char *));
            break;
        case 'd':
            print_int(va_arg(args, int));
            break;
        case 'u':
            print_uint(va_arg(args, unsigned int));
            break;
        case 'x':
            print_hex(va_arg(args, unsigned int));
            break;
        case 'c':
            vga_putchar((char)va_arg(args, int));
            break;
        case '%':
            vga_putchar('%');
            break;
        default:
            vga_putchar('%');
            vga_putchar(fmt[i]);
            break;
        }
    }
    va_end(args);
}
