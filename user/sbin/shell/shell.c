// shell/shell.c — Einfaches Shell-Programm

#include "kernel/process.h"
#include "lib/ulib.h"
#include "lib/string.h"
#include "shell.h"

static int vfs_pid = -1; // global in der Datei
char proc_arg[256];      // Argument für nächsten Prozess

void shell_run_command(const char *cmd)
{
    token_t tokens[MAX_TOKENS];
    int count = tokenize(cmd, tokens);

    if (count == 0)
        return;

    proc_arg[0] = '\0';

    char name[32];
    int i = 0;
    while (cmd[i] && cmd[i] != ' ' && i < 31)
    {
        name[i] = cmd[i];
        i++;
    }
    name[i] = '\0';

    if (cmd[i] == ' ')
        strncpy(proc_arg, cmd + i + 1, sizeof(proc_arg));

    for (int j = 0; commands[j].name; j++)
    {
        if (strcmp(name, commands[j].name) == 0)
        {
            if (commands[j].as_process)
            {
                int pid = process_create(name, commands[j].fn);
                process_wait(pid);
            }
            else
            {
                commands[j].fn();
            }
            return;
        }
    }

    write(STDERR, "Unbekannt: '", 12);
    write(STDERR, name, strlen(name));
    write(STDERR, "'\n", 2);
}

void shell(void)
{
    flush_input();

    vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDERR, "[!!] VFS-Server nicht gefunden!\n", 32);
        return;
    }

    char cmd[CMD_MAX];
    int pos = 0;

    write(STDOUT, "\nTipp: 'help' eingeben und Enter druecken.\n\n", 43);

    while (1)
    {
        write(STDOUT, "VoidOS> ", 8);

        pos = 0;
        while (1)
        {
            char c = getchar();

            if (c == '\n')
            {
                write(STDOUT, "\n", 1);
                cmd[pos] = '\0';
                break;
            }
            else if (c == 8 && pos > 0)
            {
                pos--;
                write(STDOUT, "\b \b", 3);
            }
            else if (c >= 32 && pos < CMD_MAX - 1)
            {
                cmd[pos++] = c;
                write(STDOUT, &c, 1);
            }
        }

        shell_run_command(cmd);
    }
}