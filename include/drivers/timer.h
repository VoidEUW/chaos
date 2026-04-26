// include/timer.h — PIT (Programmable Interval Timer) Treiber
//
// Der PIT sendet in konfigurierbaren Intervallen einen IRQ0 (INT 32).
// Das ist die Grundlage für preemptives Multitasking:
// Jedes Mal wenn der Timer feuert, kann der Scheduler einen anderen Prozess wählen.

#pragma once

#include "../lib/types.h"

void    timer_init(uint32_t hz);    // hz = Interrupts pro Sekunde (z.B. 100 = alle 10ms)
uint32_t timer_get_ticks(void);     // Wie oft hat der Timer seit Boot gefeuert?
void    timer_sleep(uint32_t ms);   // Aktiv warten (busy-wait) in Millisekunden
