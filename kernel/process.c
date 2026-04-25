// kernel/process.c — Prozessmanagement

#include "../include/scheduler.h"
#include "../include/process.h"
#include "../include/vga.h"
#include "../include/string.h"

process_t processes[MAX_PROCESSES];
int current_proc = -1; // Index des laufenden Prozesses (-1 = Kernel)
int num_procs = 0;

// Einstiegspunkt-Wrapper: Wenn ein Prozess fertig ist, entfernen wir ihn
static void (*process_entries[MAX_PROCESSES])(void);

static void process_wrapper(void)
{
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

int process_create(const char *name, void (*entry)(void))
{
    if (num_procs >= MAX_PROCESSES)
        return -1;

    // Freien Slot finden
    int idx = -1;
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].state == PROC_UNUSED)
        {
            idx = i;
            break;
        }
    }
    if (idx < 0)
        return -1;

    process_t *p = &processes[idx];
    p->pid = idx + 1;
    p->state = PROC_READY;
    p->name = name;
    p->ticks = 0;
    process_entries[idx] = entry;

    uint32_t stack_top = (uint32_t)p->stack + STACK_SIZE;

    *((uint32_t *)(stack_top -= 4)) = (uint32_t)process_wrapper; // Rücksprung
    *((uint32_t *)(stack_top -= 4)) = 0;                         // EBP
    *((uint32_t *)(stack_top -= 4)) = 0;                         // EBX
    *((uint32_t *)(stack_top -= 4)) = 0;                         // ESI
    *((uint32_t *)(stack_top -= 4)) = 0;                         // EDI
    *((uint32_t *)(stack_top -= 4)) = 0x202;                     // EFLAGS

    p->context.esp = stack_top;

    num_procs++;
    return p->pid;
}

void process_stop(int pid) {
    // Prozess per PID finden
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            processes[i].state = PROC_UNUSED;
            num_procs--;
            // Falls dieser Prozess gerade läuft
            if (current_proc == i)
                scheduler_yield();
            return;
        }
    }
}

int process_find_by_name(const char* name) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state != PROC_UNUSED && strcmp(processes[i].name, name) == 0) {
            return processes[i].pid;
        }
    }
    return -1; // Nicht gefunden
}