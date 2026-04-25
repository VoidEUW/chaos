// user/lib/ulib.c

#pragma once

#include "types.h"

typedef int ssize_t;

#define STDIN  0
#define STDOUT 1
#define STDERR 2

ssize_t write(int fildes, const void* buf, uint32_t nbyte);
int     open(const char* path, int flags);
int     close(int fd);
void    exit(int code);
int     waitpid(int pid);