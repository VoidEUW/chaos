// Include/pmm.h — Physischer Speicher-Manager (Physical Memory Manager)

#pragma once

#include "lib/types.h"
#include "multiboot.h"

#define PAGE_SIZE 4096
#define MAX_PAGES 8192
#define STACK_SIZE 8192 // 8KB

void pmm_init(multiboot_info_t *mbi);
void *pmm_alloc_page(void);
void pmm_free_page(void *addr);