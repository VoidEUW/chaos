// kernel/scheduler.c — Round-Robin Scheduler mit Context Switching
//
// Das ist das spannendste Stück Code im ganzen Kernel.
// context_switch() speichert die Register von Prozess A auf dessen Stack
// und lädt die Register von Prozess B — ab diesem Moment läuft B weiter,
// als wäre nie unterbrochen worden.

#include "../include/scheduler.h"
#include "../include/vga.h"
#include <stddef.h>
#include <stdint.h>

static process_t processes[MAX_PROCESSES];
static int current_proc = -1;    // Index des laufenden Prozesses (-1 = Kernel)
static int num_procs    = 0;

// Context Switch via Inline-ASM
// Wir nutzen einen Stack-basierten Ansatz:
static void __attribute__((noinline)) switch_context(process_t* old_p, process_t* new_p) {
    // Aktuellen Stack-Pointer und Instruction-Pointer sichern (via C-Konvention)
    // GCC stellt sicher, dass beim Rücksprung aus dieser Funktion der
    // Stack-Frame korrekt aufgebaut ist. Wir manipulieren ihn direkt.
    __asm__ volatile (
        // Callee-saved Register sichern
        "push %%ebp\n"
        "push %%ebx\n"
        "push %%esi\n"
        "push %%edi\n"
        "pushf\n"

        // ESP des alten Prozesses speichern
        "mov %%esp, %0\n"

        // ESP des neuen Prozesses laden
        "mov %1, %%esp\n"

        // Register wiederherstellen
        "popf\n"
        "pop %%edi\n"
        "pop %%esi\n"
        "pop %%ebx\n"
        "pop %%ebp\n"

        : "=m"(old_p->context.esp)
        : "m"(new_p->context.esp)
        : "memory"
    );
    // Rückkehr hier: neuer Prozess läuft jetzt, da sein Stack geladen ist
}

void scheduler_init(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].state = PROC_UNUSED;
        processes[i].pid   = -1;
        processes[i].ticks = 0;
    }
    num_procs = 0;
}

// Einstiegspunkt-Wrapper: Wenn ein Prozess fertig ist, entfernen wir ihn
static void (*process_entries[MAX_PROCESSES])(void);

static void process_wrapper(void) {
    // Aktuellen Prozess finden und seine Entry-Funktion aufrufen
    int idx = current_proc;
    process_entries[idx]();

    // Entry-Funktion ist zurückgekehrt: Prozess beenden
    processes[idx].state = PROC_UNUSED;
    vga_set_color(vga_entry_color(COLOR_DARK_GREY, COLOR_BLACK));
    vga_printf("[PID %d '%s' beendet]\n", processes[idx].pid, processes[idx].name);

    // Zum nächsten Prozess wechseln
    scheduler_yield();
}

int process_create(const char* name, void (*entry)(void)) {
    if (num_procs >= MAX_PROCESSES) return -1;

    // Freien Slot finden
    int idx = -1;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == PROC_UNUSED) { idx = i; break; }
    }
    if (idx < 0) return -1;

    process_t* p = &processes[idx];
    p->pid   = idx + 1;
    p->state = PROC_READY;
    p->name  = name;
    p->ticks = 0;
    process_entries[idx] = entry;

    // Stack initialisieren: STACK_SIZE Bytes, wächst nach unten
    // Wir legen den Stack so auf, dass process_wrapper() als Rücksprungadresse
    // erscheint — wenn die Entry-Funktion fertig ist, landen wir dort.
    uint32_t stack_top = (uint32_t)p->stack + STACK_SIZE;
    stack_top -= 4;
    *((uint32_t*)stack_top) = 0;  // Fake-Rücksprungadresse für process_wrapper

    // ESP so setzen, als wäre process_wrapper() gerade gestartet worden
    // und hätte bereits die callee-saved Register auf den Stack gelegt
    stack_top -= 5 * 4;  // 5 Register: EFLAGS, EDI, ESI, EBX, EBP
    p->context.esp = stack_top;

    // EIP = Einstiegspunkt des Prozesses (process_wrapper)
    // (wird beim ersten switch_context() als Rückkehr verwendet)
    // Wir initialisieren den Mini-Stack-Frame:
    uint32_t* s = (uint32_t*)stack_top;
    s[0] = 0x202;                          // EFLAGS: IF (Interrupts) gesetzt
    s[1] = 0;                              // EDI
    s[2] = 0;                              // ESI
    s[3] = 0;                              // EBX
    s[4] = 0;                              // EBP
    // Rücksprungadresse für den switch_context()-ret
    stack_top -= 4;
    *((uint32_t*)stack_top) = (uint32_t)process_wrapper;
    p->context.esp = stack_top;

    num_procs++;
    return p->pid;
}

// Nächsten READY-Prozess finden (Round-Robin)
static int find_next_ready(void) {
    int start = (current_proc + 1) % MAX_PROCESSES;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        int idx = (start + i) % MAX_PROCESSES;
        if (processes[idx].state == PROC_READY || processes[idx].state == PROC_RUNNING)
            return idx;
    }
    return -1;
}

void scheduler_yield(void) {
    int next = find_next_ready();
    if (next < 0 || next == current_proc) return;

    int old = current_proc;
    if (old >= 0 && processes[old].state == PROC_RUNNING)
        processes[old].state = PROC_READY;

    processes[next].state = PROC_RUNNING;
    current_proc = next;

    if (old >= 0)
        switch_context(&processes[old], &processes[next]);
    // Beim allerersten Aufruf (old == -1): direkt zum neuen Prozess
}

void scheduler_tick(void) {
    if (current_proc >= 0)
        processes[current_proc].ticks++;
    scheduler_yield();
}

int scheduler_current_pid(void) {
    return current_proc >= 0 ? processes[current_proc].pid : 0;
}

void scheduler_print_status(void) {
    static const char* state_names[] = {"unused", "ready", "running", "waiting"};
    vga_set_color(vga_entry_color(COLOR_LIGHT_CYAN, COLOR_BLACK));
    vga_puts("\n=== Prozesse ===\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == PROC_UNUSED) continue;
        vga_set_color(vga_entry_color(
            processes[i].state == PROC_RUNNING ? COLOR_LIGHT_GREEN : COLOR_LIGHT_GREY,
            COLOR_BLACK
        ));
        vga_printf("  PID %d  %-12s  %s  ticks=%u\n",
            processes[i].pid,
            processes[i].name,
            state_names[processes[i].state],
            processes[i].ticks
        );
    }
    vga_set_color(vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK));
}
