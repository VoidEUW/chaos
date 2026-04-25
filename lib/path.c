// lib/path.c - Path library

#include "../include/path.h"
#include "../include/string.h"

void path_normalize(const char *input, char *out, uint32_t out_size)
{
    if (input[0] != '/')
    {
        out[0] = '/';
        strncpy(out + 1, input, out_size - 1);
    }
    else
    {
        strncpy(out, input, out_size);
    }
}