// include/vga.h — VGA Textmodus-Treiber
//
// Der VGA-Textpuffer liegt bei physikalischer Adresse 0xB8000.
// Jedes Zeichen belegt 2 Bytes: [ASCII-Code][Farb-Attribut]
// Farb-Attribut: Bits 7-4 = Hintergrundfarbe, Bits 3-0 = Vordergrundfarbe
// Bildschirmgröße: 80 Spalten × 25 Zeilen = 2000 Zeichen

#pragma once
#include <stdint.h>

// Farbdefinitionen (VGA 4-Bit Palette)
typedef enum {
    COLOR_BLACK         = 0,
    COLOR_BLUE          = 1,
    COLOR_GREEN         = 2,
    COLOR_CYAN          = 3,
    COLOR_RED           = 4,
    COLOR_MAGENTA       = 5,
    COLOR_BROWN         = 6,
    COLOR_LIGHT_GREY    = 7,
    COLOR_DARK_GREY     = 8,
    COLOR_LIGHT_BLUE    = 9,
    COLOR_LIGHT_GREEN   = 10,
    COLOR_LIGHT_CYAN    = 11,
    COLOR_LIGHT_RED     = 12,
    COLOR_LIGHT_MAGENTA = 13,
    COLOR_LIGHT_BROWN   = 14,  // Eigentlich: Gelb
    COLOR_WHITE         = 15,
} vga_color_t;

// Erstellt ein Farb-Attribut aus Vorder- und Hintergrundfarbe
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | (bg << 4);
}

// Erstellt einen vollständigen VGA-Eintrag (ASCII + Farbe)
static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | ((uint16_t)color << 8);
}

void vga_init(void);
void vga_putchar(char c);
void vga_puts(const char* str);
void vga_set_color(uint8_t color);
void vga_clear(void);
void vga_printf(const char* fmt, ...);   // Minimales printf (nur %s, %d, %x, %c)
