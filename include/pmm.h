// Include/pmm.h — Physischer Speicher-Manager (Physical Memory Manager)

#pragma once
#include <stdint.h>
#include <stddef.h>
#include "multiboot.h"

#define PAGE_SIZE 4096
#define MAX_PAGES 8192

void pmm_init(multiboot_info_t* mbi);
void *pmm_alloc_page(void);
void pmm_free_page(void *addr);