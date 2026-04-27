// user/lib/ulib.h

#pragma once

#include "types.h"

#define STDIN 0
#define STDOUT 1
#define STDERR 2

#define IPC_BUF_SIZE 256

typedef int ssize_t;
extern char proc_arg[256]; // temporär, bis argv fertig ist

// POSIX-kompatible Schnittstelle
// FIXME: intern noch direkte Kernel-Aufrufe, später via Syscalls

ssize_t write(int fildes, const void *buf, uint32_t nbyte);
int open(const char *path, int flags);
int close(int fd);
void exit(int code);
int waitpid(int pid);
char *realpath(const char *path, char *out);
int find_server(const char *name);
int ipc_call(int pid, uint32_t type, void *req, void *out, uint32_t *len);

// Speichermanagement
void *malloc(uint32_t size);
void free(void *ptr);

void shutdown(void);
void clear(void);
void ps(void);
char getchar(void);
void flush_input(void);
char *getcwd(char *buf, uint32_t size);
int chdir(const char *path);