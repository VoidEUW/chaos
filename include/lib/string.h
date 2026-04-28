// Include/string.h — String-Funktionen

#pragma once

#include "types.h"

void *memset(void *dest, int val, uint32_t len);
void *memcpy(void *dest, const void *src, uint32_t len);
uint32_t strlen(const char *str);
char *strncpy(char *dest, const char *src, uint32_t n);
char *strcpy(char *dest, const char *src);
char *strrchr(const char *str, int c);
char *strchr(const char *str, int c);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, uint32_t n);