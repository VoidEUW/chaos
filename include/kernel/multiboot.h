// include/multiboot.h
#pragma once

#include "../lib/types.h"

typedef struct
{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
} multiboot_info_t;