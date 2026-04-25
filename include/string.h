// Include/string.h — String-Funktionen

#pragma once

#include "types.h"

void *memset(void *dest, int val, uint32_t len);
void *memcpy(void *dest, const void *src, uint32_t len);
uint32_t strlen(const char *str);
char *strncpy(char *dest, const char *src, uint32_t n);
char *strrchr(const char *str, int c);