// include/scheduler.h — Kooperativer Round-Robin Scheduler
//
// Jeder Prozess bekommt seinen eigenen Stack. Beim "Context Switch"
// speichern wir die Register des aktuellen Prozesses und laden die
// des nächsten. Das ist das Herzstück von Multitasking!
//
// Wir verwenden hier kooperatives Multitasking (Prozesse rufen yield() auf).
// Preemptives Multitasking (Timer unterbricht) ist Meilenstein 2.

#pragma once
#include <stdint.h>

#define MAX_PROCESSES  8
#define STACK_SIZE     4096    // 4KB Stack pro Prozess

typedef enum {
    PROC_UNUSED  = 0,
    PROC_READY   = 1,
    PROC_RUNNING = 2,
    PROC_WAITING = 3,
} proc_state_t;

// Gespeicherter Register-Zustand eines Prozesses (CPU Context)
typedef struct {
    uint32_t eip;    // Instruction Pointer: wo weitermachen?
    uint32_t esp;    // Stack Pointer
    uint32_t ebp;    // Base Pointer
    uint32_t ebx;    // Callee-saved Register
    uint32_t esi;
    uint32_t edi;
    uint32_t eflags; // CPU-Flags (Interrupts aktiv?)
} cpu_context_t;

typedef struct {
    int          pid;           // Prozess-ID
    proc_state_t state;         // Zustand
    cpu_context_t context;      // Gespeicherter CPU-Zustand
    uint8_t      stack[STACK_SIZE];  // Prozess-Stack
    const char*  name;          // Name für Debugging
    uint32_t     ticks;         // Wie viele Timer-Ticks hat der Prozess bekommen?
} process_t;

void scheduler_init(void);
int  process_create(const char* name, void (*entry)(void));
void scheduler_yield(void);          // Freiwillig CPU abgeben
void scheduler_tick(void);           // Vom Timer-Interrupt aufgerufen (Preemption)
void scheduler_print_status(void);   // Alle Prozesse ausgeben
int  scheduler_current_pid(void);
