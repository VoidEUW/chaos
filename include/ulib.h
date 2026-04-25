// user/lib/ulib.c

#pragma once

#include "types.h"

int write(const char *buf, uint32_t len);
int read(char *buf, uint32_t len);
void exit(int code);
int ipc_send(...);
int ipc_receive(...);