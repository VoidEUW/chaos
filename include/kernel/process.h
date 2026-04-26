// Include/process.h — Prozessmanagement

#pragma once

#include "../lib/types.h"
#include "spinlock.h"
#include "ipc.h"

#define MAX_PROCESSES 8
#define STACK_SIZE 8192 // 8KB

typedef enum
{
    PROC_UNUSED = 0,
    PROC_READY = 1,
    PROC_RUNNING = 2,
    PROC_WAITING = 3,
} proc_state_t;

// Gespeicherter Register-Zustand eines Prozesses (CPU Context)
typedef struct
{
    uint32_t eip; // Instruction Pointer: wo weitermachen?
    uint32_t esp; // Stack Pointer
    uint32_t ebp; // Base Pointer
    uint32_t ebx; // Callee-saved Register
    uint32_t esi;
    uint32_t edi;
    uint32_t eflags; // CPU-Flags (Interrupts aktiv?)
} cpu_context_t;

typedef struct
{
    int pid;                    // Prozess-ID
    proc_state_t state;         // Zustand
    cpu_context_t context;      // Gespeicherter CPU-Zustand
    uint8_t stack[STACK_SIZE];  // Prozess-Stack
    const char *name;           // Name für Debugging
    uint32_t ticks;             // Wie viele Timer-Ticks hat der Prozess bekommen?
    message_queue_t *msg_queue; // Nachrichten-Warteschlange für IPC
} process_t;

// include/process.h
extern process_t processes[MAX_PROCESSES];
extern int num_procs;
extern int current_proc;
extern spinlock_t proc_lock;

int process_create(const char *name, void (*entry)(void));
void process_stop(int pid);
void process_wait(int pid); // blockiert bis Prozess mit pid beendet ist
int process_find_by_name(const char *name);