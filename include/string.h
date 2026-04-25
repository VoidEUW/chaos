// Include/string.h — String-Funktionen

#pragma once
#include <stdint.h>

void* memset(void* dest, int val, uint32_t len);
void* memcpy(void* dest, const void* src, uint32_t len);
