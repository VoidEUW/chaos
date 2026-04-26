// drivers/keyboard.c — PS/2 Keyboard-Treiber
//
// Die Tastatur sendet bei jedem Tastendruck einen "Scancode" über IRQ1 (INT 33).
// Wir übersetzen den Scancode in einen ASCII-Wert und legen ihn in einen
// Ringpuffer — dann kann jeder Code keyboard_getchar() aufrufen.

#include "../include/kernel/idt.h"
#include "../include/drivers/keyboard.h"
#include "../include/drivers/vga.h"

#define KEYBOARD_PORT  0x60    // PS/2 Data-Port
#define BUFFER_SIZE    256

// === Scancode → ASCII Tabelle (US-Layout) ===
// Index = Scancode, Wert = ASCII-Zeichen (0 = kein Zeichen)
static const char scancode_to_ascii[] = {
    0,    0,   '1', '2', '3', '4', '5', '6', '7', '8',
   '9',  '0', '-', '=',  8,  '\t','q', 'w', 'e', 'r',
   't',  'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,
   'a',  's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',
   '\'', '`',  0,  '\\','z', 'x', 'c', 'v', 'b', 'n',
   'm',  ',', '.', '/',  0,  '*',  0,  ' ',  0,
};

// Shift-Tabelle (wenn Shift gedrückt)
static const char scancode_to_ascii_shift[] = {
    0,    0,   '!', '@', '#', '$', '%', '^', '&', '*',
   '(',  ')', '_', '+',  8,  '\t','Q', 'W', 'E', 'R',
   'T',  'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', 0,
   'A',  'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',
   '"',  '~',  0,  '|', 'Z', 'X', 'C', 'V', 'B', 'N',
   'M',  '<', '>', '?',  0,  '*',  0,  ' ',  0,
};

// === Ringpuffer ===
static char    kb_buffer[BUFFER_SIZE];
static int     kb_read  = 0;
static int     kb_write = 0;
static int     shift_pressed = 0;

static void kb_buffer_push(char c) {
    int next = (kb_write + 1) % BUFFER_SIZE;
    if (next != kb_read) {    // Nur wenn Puffer nicht voll
        kb_buffer[kb_write] = c;
        kb_write = next;
    }
}

static char kb_buffer_pop(void) {
    if (kb_read == kb_write) return 0;
    char c = kb_buffer[kb_read];
    kb_read = (kb_read + 1) % BUFFER_SIZE;
    return c;
}

// === Keyboard IRQ-Handler ===
static void keyboard_callback(regs_t* regs) {
    (void)regs;
    uint8_t scancode;
    // Scancode vom Keyboard-Port lesen
    __asm__ volatile ("inb %1, %0" : "=a"(scancode) : "Nd"((uint16_t)KEYBOARD_PORT));

    // Bit 7 gesetzt = Taste losgelassen (key-up event)
    if (scancode & 0x80) {
        uint8_t released = scancode & 0x7F;
        if (released == 0x2A || released == 0x36)   // LShift / RShift
            shift_pressed = 0;
        return;
    }

    // Shift-Tasten erkennen
    if (scancode == 0x2A || scancode == 0x36) {
        shift_pressed = 1;
        return;
    }

    // Scancode → ASCII übersetzen
    if (scancode < sizeof(scancode_to_ascii)) {
        char c = shift_pressed
            ? scancode_to_ascii_shift[scancode]
            : scancode_to_ascii[scancode];
        if (c) kb_buffer_push(c);
    }
}

void keyboard_init(void) {
    register_interrupt_handler(33, keyboard_callback);   // IRQ1 = INT 33
}

int keyboard_has_input(void) {
    return kb_read != kb_write;
}

char keyboard_getchar(void) {
    while (!keyboard_has_input())
        __asm__ volatile ("hlt");   // CPU schlafen legen bis Interrupt
    return kb_buffer_pop();
}
