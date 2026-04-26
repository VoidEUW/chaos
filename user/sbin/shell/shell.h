// shell/shell.h — Shell-Funktionen

#pragma once

#define CMD_MAX 80

typedef struct
{
    const char *name;
    void (*fn)(void);
    int as_process; // 1 = process_create, 0 = direkt aufrufen
    int has_arg;
} command_t;

extern char proc_arg[256];
extern command_t commands[];

void shell(void);
void shell_run_command(const char *cmd);