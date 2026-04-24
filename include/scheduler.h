// include/scheduler.h — Kooperativer Round-Robin Scheduler
//
// Jeder Prozess bekommt seinen eigenen Stack. Beim "Context Switch"
// speichern wir die Register des aktuellen Prozesses und laden die
// des nächsten. Das ist das Herzstück von Multitasking!
//
// Wir verwenden hier kooperatives Multitasking (Prozesse rufen yield() auf).
// Preemptives Multitasking (Timer unterbricht) ist Meilenstein 2.

#pragma once

void scheduler_init(void);
void scheduler_yield(void);          // Freiwillig CPU abgeben
void scheduler_tick(void);           // Vom Timer-Interrupt aufgerufen (Preemption)
void scheduler_print_status(void);   // Alle Prozesse ausgeben
int  scheduler_current_pid(void);
