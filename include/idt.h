// include/idt.h — Interrupt Descriptor Table (IDT)
//
// Die IDT ist eine Tabelle, die der CPU sagt: "Wenn Interrupt N auftritt,
// springe zu dieser Funktion." Ohne IDT würde die CPU bei jedem Interrupt
// einfach abstürzen (Triple Fault → Reboot).
//
// Wichtige Interrupt-Nummern:
//   0-31  = CPU-Exceptions (Division by Zero, Page Fault, etc.)
//   32-47 = Hardware-IRQs vom PIC (Timer = IRQ0 = INT 32, Keyboard = IRQ1 = INT 33)
//   48+   = Software-Interrupts (frei verwendbar)

#pragma once
#include <stdint.h>

// Ein einzelner Eintrag in der IDT (8 Bytes)
typedef struct __attribute__((packed)) {
    uint16_t base_low;      // Bits 0-15 der Handler-Adresse
    uint16_t selector;      // Code-Segment-Selektor (immer 0x08 für Kernel-Code)
    uint8_t  reserved;      // Muss 0 sein
    uint8_t  flags;         // Typ + Privileglevel (0x8E = Interrupt Gate, Ring 0)
    uint16_t base_high;     // Bits 16-31 der Handler-Adresse
} idt_entry_t;

// Zeiger-Struktur für die LIDT-Instruktion
typedef struct __attribute__((packed)) {
    uint16_t limit;         // Größe der IDT in Bytes minus 1
    uint32_t base;          // Physikalische Adresse der IDT
} idt_ptr_t;

// Register-Zustand der CPU zum Zeitpunkt des Interrupts
// (wird von den ASM-Stubs auf dem Stack abgelegt)
typedef struct {
    uint32_t ds;                        // Data Segment
    uint32_t edi, esi, ebp, esp_dummy;  // pusha-Werte
    uint32_t ebx, edx, ecx, eax;
    uint32_t int_no;                    // Interrupt-Nummer
    uint32_t err_code;                  // Fehlercode (0 wenn keiner)
    uint32_t eip, cs, eflags, useresp, ss;  // Von der CPU automatisch gepusht
} regs_t;

// Callback-Typ für Interrupt-Handler
typedef void (*isr_handler_t)(regs_t*);

void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);
void register_interrupt_handler(uint8_t n, isr_handler_t handler);
