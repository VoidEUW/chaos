// kernel/scheduler.c — Round-Robin Scheduler mit Context Switching
//
// Das ist das spannendste Stück Code im ganzen Kernel.
// context_switch() speichert die Register von Prozess A auf dessen Stack
// und lädt die Register von Prozess B — ab diesem Moment läuft B weiter,
// als wäre nie unterbrochen worden.

#include "../include/kernel/scheduler.h"
#include "../include/kernel/process.h"
#include "../include/drivers/vga.h"
#include "../include/lib/types.h"

// Context Switch via Inline-ASM
// Wir nutzen einen Stack-basierten Ansatz:
static void __attribute__((noinline)) switch_context(process_t *old_p, process_t *new_p)
{
    __asm__ volatile(
        "push %%ebp\n"
        "push %%ebx\n"
        "push %%esi\n"
        "push %%edi\n"
        "pushf\n"

        "mov %%esp, %0\n"
        "mov %1, %%esp\n"

        "popf\n"
        "pop %%edi\n"
        "pop %%esi\n"
        "pop %%ebx\n"
        "pop %%ebp\n"
        "ret\n"

        : "=m"(old_p->context.esp)
        : "m"(new_p->context.esp)
        : "memory");
}

void scheduler_init(void)
{
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        processes[i].state = PROC_UNUSED;
        processes[i].pid = -1;
        processes[i].ticks = 0;
    }
    num_procs = 0;
    current_proc = -1;
}

// Nächsten READY-Prozess finden (Round-Robin)
static int find_next_ready(void)
{
    int start = (current_proc + 1) % MAX_PROCESSES;
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        int idx = (start + i) % MAX_PROCESSES;
        if (processes[idx].state == PROC_READY || processes[idx].state == PROC_RUNNING)
            return idx;
    }
    return -1;
}

void scheduler_yield(void)
{
    int next = find_next_ready();
    if (next < 0 || next == current_proc)
        return;

    int old = current_proc;
    if (old >= 0 && processes[old].state == PROC_RUNNING)
        processes[old].state = PROC_READY;

    processes[next].state = PROC_RUNNING;
    current_proc = next;

    if (old >= 0)
    {
        switch_context(&processes[old], &processes[next]);
    }
    else
    {
        // Erster Switch: kein alter Prozess, direkt zum neuen springen
        __asm__ volatile(
            "mov %0, %%esp\n"
            "popf\n"
            "pop %%edi\n"
            "pop %%esi\n"
            "pop %%ebx\n"
            "pop %%ebp\n"
            "ret\n"
            : : "m"(processes[next].context.esp)
            : "memory");
    }
}

void scheduler_tick(void)
{
    if (current_proc >= 0)
        processes[current_proc].ticks++;
    scheduler_yield();
}

int scheduler_current_pid(void)
{
    return current_proc >= 0 ? processes[current_proc].pid : 0;
}

void scheduler_print_status(void)
{
    static const char *state_names[] = {"unused", "ready", "running", "waiting"};
    vga_set_color(vga_entry_color(COLOR_LIGHT_CYAN, COLOR_BLACK));
    vga_puts("\n=== Prozesse ===\n");
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].state == PROC_UNUSED)
            continue;
        vga_set_color(vga_entry_color(
            processes[i].state == PROC_RUNNING ? COLOR_LIGHT_GREEN : COLOR_LIGHT_GREY,
            COLOR_BLACK));
        vga_printf("  PID %d  %-12s  %s  ticks=%u\n",
                   processes[i].pid,
                   processes[i].name,
                   state_names[processes[i].state],
                   processes[i].ticks);
    }
    vga_set_color(vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK));
}
