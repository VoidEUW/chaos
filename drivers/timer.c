// drivers/timer.c — PIT Treiber

#include "../include/kernel/idt.h"
#include "../include/kernel/scheduler.h"
#include "../include/drivers/timer.h"

#define PIT_CHANNEL0   0x40    // Kanal 0 Data-Port
#define PIT_COMMAND    0x43    // Command-Port
#define PIT_BASE_FREQ  1193182 // PIT-Basistaktfrequenz in Hz

static volatile uint32_t tick_count = 0;
static uint32_t  ticks_per_ms = 1;

static void timer_callback(regs_t* regs) {
    (void)regs;
    tick_count++;
    // Preemptiver Context Switch: Scheduler entscheidet ob gewechselt wird
    scheduler_tick();
}

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void timer_init(uint32_t hz) {
    uint32_t divisor = PIT_BASE_FREQ / hz;
    ticks_per_ms     = hz / 1000;
    if (ticks_per_ms == 0) ticks_per_ms = 1;

    // PIT konfigurieren: Kanal 0, Lobyte/Hibyte, Rate Generator (Modus 2)
    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, divisor & 0xFF);          // Low-Byte
    outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF);   // High-Byte

    register_interrupt_handler(32, timer_callback);   // IRQ0 = INT 32
}

uint32_t timer_get_ticks(void) {
    return tick_count;
}

void timer_sleep(uint32_t ms) {
    uint32_t target = tick_count + ms * ticks_per_ms;
    while (tick_count < target)
        __asm__ volatile ("hlt");
}
