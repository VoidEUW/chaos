// lib/string.c — String-Funktionen

#include "../include/string.h"

void *memset(void *dest, int val, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
    {
        ((uint8_t *)dest)[i] = (uint8_t)val;
    }
    return dest;
}

void *memcpy(void *dest, const void *src, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
    {
        ((uint8_t *)dest)[i] = ((const uint8_t *)src)[i];
    }
    return dest;
}