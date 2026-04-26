// kernel/pmm.c — Physischer Speicher-Manager (Physical Memory Manager)

#include "kernel/pmm.h"
#include "lib/string.h"
#include "drivers/vga.h" // FIXME: entfernen

static uint8_t bitmap[MAX_PAGES / 8];

static void bitmap_set(uint32_t page)
{
    bitmap[page / 8] |= (1 << (page % 8));
}

static void bitmap_clear(uint32_t page)
{
    bitmap[page / 8] &= ~(1 << (page % 8));
}

static int bitmap_test(uint32_t page)
{
    return bitmap[page / 8] & (1 << (page % 8));
}

void pmm_init(multiboot_info_t *mbi)
{
    // Schritt 1: alles belegt
    memset(bitmap, 0xFF, sizeof(bitmap));

    // Schritt 2: freies RAM ab 1MB freigeben
    uint32_t free_start = 0x100000;              // 1MB
    uint32_t free_end = (mbi->mem_upper * 1024); // mem_upper ist in KB

    for (uint32_t addr = free_start; addr < free_end; addr += PAGE_SIZE)
    {
        bitmap_clear(addr / PAGE_SIZE);
    }

    // Schritt 3: Kernel-Bereich wieder belegen
    // Kernel liegt ab 1MB — wie groß ist er?
    extern uint32_t kernel_start; // aus linker.ld
    extern uint32_t kernel_end;

    vga_printf("[pmm] kernel_end: 0x%x\n", (uint32_t)&kernel_end); // FIXME: entfernen

    for (uint32_t addr = (uint32_t)&kernel_start;
         addr < (uint32_t)&kernel_end;
         addr += PAGE_SIZE)
    {
        bitmap_set(addr / PAGE_SIZE);
    }
}

void *pmm_alloc_page(void)
{
    for (uint32_t page = 0; page < MAX_PAGES; page++)
    {
        if (!bitmap_test(page))
        {
            bitmap_set(page);
            return (void *)(page * PAGE_SIZE);
        }
    }
    return NULL; // Kein freier Speicher mehr
}

void pmm_free_page(void *addr)
{
    uint32_t page = (uint32_t)addr / PAGE_SIZE;
    if (page >= MAX_PAGES)
        return; // ungültige Adresse
    bitmap_clear(page);
}