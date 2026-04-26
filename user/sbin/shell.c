// sbin/shell.c — Einfaches Shell-Programm

#include "../../include/kernel/scheduler.h"
#include "../../include/kernel/process.h"
#include "../../include/kernel/panic.h"
#include "../../include/kernel/shutdown.h"
#include "../../include/drivers/vga.h"
#include "../../include/drivers/keyboard.h"
#include "../../include/drivers/timer.h"
#include "../../include/lib/string.h"
#include "../bin/ls/ls.h"
#include "../bin/cat/cat.h"
#include "../bin/touch/touch.h"
#include "../bin/mkdir/mkdir.h"
#include "shell.h"

static int vfs_pid = -1; // global in der Datei
char proc_arg[256];      // Argument für nächsten Prozess

void shell_run_command(const char *cmd)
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
        vga_puts("  panic       - Absichtlicher Kernel Panic (zum Testen)\n");
        vga_puts("  ls      - Liste der Dateien\n");
        vga_puts("  cat  - Datei ausgeben\n");
        vga_puts("  touch       - Datei anlegen\n");
        vga_puts("  mkdir        - Verzeichnis anlegen\n");
        vga_puts("  shutdown     - Herunterfahren\n");
    }
    else if (cmd[0] == 'p' && cmd[1] == 's')
    {
        scheduler_print_status();
    }
    else if (cmd[0] == 'l' && cmd[1] == 's')
    {
        // "ls" Befehl: Einfach den ls-Prozess starten
        int pid = process_create("ls", ls_main);
        process_wait(pid);
    }
    else if (cmd[0] == 'c' && cmd[1] == 'a' && cmd[2] == 't')
    {
        strncpy(proc_arg, cmd + 4, sizeof(proc_arg)); // Pfad speichern
        int pid = process_create("cat", cat_main);
        process_wait(pid);
    }
    else if (cmd[0] == 't' && cmd[1] == 'o' && cmd[2] == 'u' && cmd[3] == 'c' && cmd[4] == 'h')
    {
        strncpy(proc_arg, cmd + 6, sizeof(proc_arg)); // Pfad speichern
        int pid = process_create("touch", touch_main);
        process_wait(pid);
    }
    else if (cmd[0] == 'm' && cmd[1] == 'k' && cmd[2] == 'd' && cmd[3] == 'i' && cmd[4] == 'r')
    {
        strncpy(proc_arg, cmd + 6, sizeof(proc_arg)); // Pfad speichern
        int pid = process_create("mkdir", mkdir_main);
        process_wait(pid);
    }
    else if (cmd[0] == 's' && cmd[1] == 'h' && cmd[2] == 'u' && cmd[3] == 't' && cmd[4] == 'd' && cmd[5] == 'o' && cmd[6] == 'w' && cmd[7] == 'n')
    {
        kernel_shutdown();
    }
    else if (cmd[0] == 'c' && cmd[1] == 'l')
    {
        vga_clear();
    }
    else if (cmd[0] == 'p' && cmd[1] == 'a' && cmd[2] == 'n' && cmd[3] == 'i' && cmd[4] == 'c')
    {
        kernel_panic("Absichtlicher Panic durch 'panic'-Befehl");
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
    vfs_pid = process_find_by_name("vfs");
    if (vfs_pid < 0)
    {
        vga_puts("[!!] VFS-Server nicht gefunden!\n");
        return;
    }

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