// kernel/main.c — Kernel-Einstiegspunkt
//
// kernel_main() wird aus boot.asm aufgerufen, nachdem der Stack eingerichtet ist.

#include "../include/vga.h"
#include "../include/idt.h"
#include "../include/timer.h"
#include "../include/keyboard.h"
#include "../include/scheduler.h"
#include "../include/shutdown.h"

// === Demo-Prozesse ===
// Diese kleinen "Programme" zeigen, wie Nebenläufigkeit funktioniert.
// Jeder läuft auf seinem eigenen Stack und gibt die CPU via yield() ab.

static volatile uint32_t counter_a = 0;
static volatile uint32_t counter_b = 0;
static volatile uint32_t counter_c = 0;

// Prozess A: Hochzählen, alle N Ticks Ausgabe
void process_a(void)
{
    while (1)
    {
        counter_a++;
        if (counter_a % 500000 == 0)
        {
            vga_set_color(vga_entry_color(COLOR_LIGHT_GREEN, COLOR_BLACK));
            vga_printf("[A] counter=%u\n", counter_a);
        }
        scheduler_yield();
    }
}

// Prozess B: Fibonacci-Folge berechnen
void process_b(void)
{
    uint32_t a = 0, b = 1;
    uint32_t iteration = 0;
    while (1)
    {
        uint32_t c = a + b;
        a = b;
        b = c;
        counter_b++;
        if (counter_b % 200000 == 0)
        {
            vga_set_color(vga_entry_color(COLOR_LIGHT_BLUE, COLOR_BLACK));
            vga_printf("[B] fib(%u) = %u\n", iteration++, a);
            if (a > 1000000)
            {
                a = 0;
                b = 1;
                iteration = 0;
            }
        }
        scheduler_yield();
    }
}

// Prozess C: "Herzschlag" — meldet sich in regelmäßigen Abständen
void process_c(void)
{
    uint32_t beats = 0;
    uint32_t wait = 300000;
    while (1)
    {
        counter_c++;
        if (counter_c % wait == 0)
        {
            vga_set_color(vga_entry_color(COLOR_LIGHT_MAGENTA, COLOR_BLACK));
            vga_printf("[C] heartbeat #%u (uptime ~%u ticks)\n",
                       ++beats, timer_get_ticks());
        }
        scheduler_yield();
    }
}

// === Minimale Shell ===
// Liest Zeichen, baut einen Befehl zusammen, führt ihn aus.
#define CMD_MAX 80

static void shell_run_command(const char *cmd)
{
    // Whitespace überspringen
    while (*cmd == ' ')
        cmd++;

    if (cmd[0] == 'h' && cmd[1] == 'e' && cmd[2] == 'l' && cmd[3] == 'p')
    {
        vga_set_color(vga_entry_color(COLOR_WHITE, COLOR_BLACK));
        vga_puts("Befehle:\n");
        vga_puts("  help        - Diese Hilfe\n");
        vga_puts("  ps          - Prozessliste\n");
        vga_puts("  clear       - Bildschirm leeren\n");
        vga_puts("  uptime      - Timer-Ticks seit Boot\n");
        vga_puts("  counters    - Prozess-Counter anzeigen\n");
        vga_puts("  panic       - Absichtlicher Kernel Panic (zum Testen)\n");
    }
    else if (cmd[0] == 'p' && cmd[1] == 's')
    {
        scheduler_print_status();
    }
    else if (cmd[0] == 's' && cmd[1] == 'h' && cmd[2] == 'u' && cmd[3] == 't' && cmd[4] == 'd' && cmd[5] == 'o' && cmd[6] == 'w' && cmd[7] == 'n')
    {
        kernel_shutdown();
    }
    else if (cmd[0] == 'c' && cmd[1] == 'l')
    {
        vga_clear();
    }
    else if (cmd[0] == 'u')
    {
        vga_set_color(vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK));
        vga_printf("Uptime: %u ticks\n", timer_get_ticks());
    }
    else if (cmd[0] == 'c' && cmd[1] == 'o')
    {
        vga_set_color(vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK));
        vga_printf("Prozess A: %u  B: %u  C: %u\n",
                   counter_a, counter_b, counter_c);
    }
    else if (cmd[0] == 'p' && cmd[1] == 'a')
    {
        // Absichtlich ungültige Division auslösen
        volatile int x = 0;
        volatile int y = 1 / x; // Division by Zero → Exception 0 → Kernel Panic
        (void)y;
    }
    else if (cmd[0] == '\0')
    {
        // Leerer Befehl: nichts tun
    }
    else
    {
        vga_set_color(vga_entry_color(COLOR_LIGHT_RED, COLOR_BLACK));
        vga_printf("Unbekannt: '%s'\n", cmd);
    }
}

void shell(void)
{
    char cmd[CMD_MAX];
    int pos = 0;

    vga_set_color(vga_entry_color(COLOR_LIGHT_GREY, COLOR_BLACK));
    vga_puts("\nTipp: 'help' eingeben und Enter druecken.\n\n");

    while (1)
    {
        // Prompt ausgeben
        vga_set_color(vga_entry_color(COLOR_LIGHT_GREEN, COLOR_BLACK));
        vga_puts("VoidOS> ");
        vga_set_color(vga_entry_color(COLOR_WHITE, COLOR_BLACK));

        pos = 0;
        while (1)
        {
            char c = keyboard_getchar();

            if (c == '\n')
            {
                vga_putchar('\n');
                cmd[pos] = '\0';
                break;
            }
            else if (c == 8 && pos > 0)
            { // Backspace
                pos--;
                vga_putchar(8);
                vga_putchar(' ');
                vga_putchar(8);
            }
            else if (c >= 32 && pos < CMD_MAX - 1)
            {
                cmd[pos++] = c;
                vga_putchar(c);
            }
        }

        shell_run_command(cmd);
    }
}

// === Kernel-Einstiegspunkt ===
void kernel_main(uint32_t multiboot_magic, void *multiboot_info)
{
    (void)multiboot_info; // Noch nicht verwendet

    // 1. VGA-Treiber: ab jetzt können wir Text ausgeben
    vga_init();

    // Banner
    vga_set_color(vga_entry_color(COLOR_WHITE, COLOR_BLACK));
    vga_puts("  ___  ___ \n");
    vga_puts(" |   \\/ __|\n");
    vga_puts(" | |) \\__ \\\n");
    vga_puts(" |___/|___/  VoidOS v0.1\n");
    vga_puts("             ein Lern-Betriebssystem\n\n");

    // Multiboot-Check
    vga_set_color(vga_entry_color(COLOR_DARK_GREY, COLOR_BLACK));
    if (multiboot_magic == 0x2BADB002)
    {
        vga_puts("[OK] GRUB Multiboot erkannt\n");
    }
    else
    {
        vga_set_color(vga_entry_color(COLOR_LIGHT_RED, COLOR_BLACK));
        vga_puts("[!!] Kein Multiboot-Bootloader!\n");
    }

    // 2. IDT: Interrupt-Tabelle einrichten
    vga_set_color(vga_entry_color(COLOR_DARK_GREY, COLOR_BLACK));
    idt_init();
    vga_puts("[OK] IDT initialisiert (256 Eintraege)\n");

    // 3. Timer: 100 Hz (alle 10ms ein Interrupt)
    timer_init(100);
    vga_puts("[OK] PIT Timer @ 100 Hz\n");

    // 4. Keyboard
    keyboard_init();
    vga_puts("[OK] PS/2 Keyboard bereit\n");

    // 5. Scheduler
    scheduler_init();
    vga_puts("[OK] Scheduler initialisiert\n");

    // 6. Demo-Prozesse erstellen
    // int pid_a = process_create("counter-A", process_a);
    // int pid_b = process_create("fibonacci", process_b);
    // int pid_c = process_create("heartbeat", process_c);
    // vga_printf("[OK] Prozesse gestartet: PID %d, %d, %d\n", pid_a, pid_b, pid_c);

    // 7. Interrupts aktivieren
    __asm__ volatile("sti");
    vga_puts("[OK] Interrupts aktiviert\n\n");

    // 8. Shell starten (läuft im Kernel-Kontext)
    // Die Hintergrundprozesse laufen durch timer-getriggerte yields.
    shell();

    // Sollte nie erreicht werden
    __asm__ volatile("cli; hlt");
}