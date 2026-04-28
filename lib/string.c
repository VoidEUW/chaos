// lib/string.c — String-Funktionen

#include "../include/lib/string.h"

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

uint32_t strlen(const char *str)
{
    uint32_t len = 0;
    while (str[len] != '\0')
        len++;
    return len;
}

char *strncpy(char *dest, const char *src, uint32_t n)
{
    uint32_t i = 0;
    while (i < n && src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    while (i < n)
    {
        dest[i] = '\0';
        i++;
    }
    return dest;
}

char *strrchr(const char *str, int c)
{
    char *last = NULL;
    while (*str)
    {
        if (*str == (char)c)
            last = (char *)str;
        str++;
    }
    return last;
}

char *strchr(const char *str, int c)
{
    while (*str)
    {
        if (*str == (char)c)
            return (char *)str;
        str++;
    }
    return NULL;
}

int strcmp(const char *s1, const char *s2)
{
    while (*s1 && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

int strncmp(const char* s1, const char* s2, uint32_t n) {
    while (n && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) return 0;
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

char* strcpy(char* dest, const char* src) {
    char* d = dest;
    while ((*d++ = *src++));
    return dest;
}