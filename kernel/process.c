// kernel/process.c — Prozessmanagement

#include "kernel/scheduler.h"
#include "kernel/process.h"
#include "kernel/pmm.h"
#include "drivers/vga.h"
#include "lib/string.h"

process_t processes[MAX_PROCESSES];
int current_proc = -1; // Index des laufenden Prozesses (-1 = Kernel)
int num_procs = 0;
spinlock_t proc_lock = {0}; // 0 = nicht gesperrt

// Einstiegspunkt-Wrapper: Wenn ein Prozess fertig ist, entfernen wir ihn
static void (*process_entries[MAX_PROCESSES])(void);

static void process_wrapper(void)
{
    int idx = current_proc;
    int pid = processes[idx].pid;
    const char *name = processes[idx].name;

    process_entries[idx]();

    spinlock_acquire(&proc_lock);
    processes[idx].state = PROC_UNUSED;
    processes[idx].pid = -1;
    num_procs--;
    spinlock_release(&proc_lock);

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
    p->stack = (uint8_t *)pmm_alloc_page();

    // cwd vom Parent erben
    if (current_proc >= 0)
        strncpy(p->cwd, processes[current_proc].cwd, sizeof(p->cwd));
    else
        strncpy(p->cwd, "/", sizeof(p->cwd));

    if (!p->stack)
        return -1;
    memset(p->stack, 0, PAGE_SIZE);

    uint32_t stack_top = (uint32_t)p->stack + PAGE_SIZE;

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

void process_stop(int pid)
{
    // Prozess per PID finden
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].pid == pid)
        {
            pmm_free_page(processes[i].stack);
            processes[i].stack = NULL;
            processes[i].state = PROC_UNUSED;
            processes[i].pid = -1;
            num_procs--;
            // Falls dieser Prozess gerade läuft
            if (current_proc == i)
                scheduler_yield();
            return;
        }
    }
}

void process_wait(int pid)
{
    while (1)
    {
        int found = 0;
        for (int i = 0; i < MAX_PROCESSES; i++)
        {
            if (processes[i].pid == pid && processes[i].state != PROC_UNUSED)
            {
                found = 1;
                break;
            }
        }
        if (!found)
            return; // Prozess beendet
        scheduler_yield();
    }
}

int process_find_by_name(const char *name)
{
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].state != PROC_UNUSED && strcmp(processes[i].name, name) == 0)
        {
            return processes[i].pid;
        }
    }
    return -1; // Nicht gefunden
}