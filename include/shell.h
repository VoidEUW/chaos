// Include/shell.h — Shell-Funktionen

#pragma once

#define CMD_MAX 80

extern char proc_arg[256];

void shell(void);
void shell_run_command(const char *cmd);