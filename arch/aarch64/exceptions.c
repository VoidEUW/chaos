/**
 * @file aarch64/exceptions.c
 * @brief Exceptions
 *
 * @details
 *      Hier werden die Exceptions desklariert
 *
 * @author Lukas Kreuz
 */

#include "arch/aarch64/exceptions.h"
#include "drivers/uart.h"

static inline uint64_t read_esr(void)
{
    uint64_t esr;                                    // Variable benötigt, um Ergebnis aus inline assembly zu überführen
    __asm__ volatile("mrs %0, esr_el1" : "=r"(esr)); // Lies Register ESR_EL1 und gib es in Variable ESR
    return esr;                                      // Zurückgeben
}

void sync_handler(void)
{
    uint64_t esr = read_esr();
    uint64_t ec = (esr >> 26) & 0x3F; // Extrahiere EC aus ESR
                                      // ESR wird um 26 geshiftet, weil sich EC in folgenden Bits befindet
                                      // >> 26: verschiebt die EC-Bits (31:26) an Position 5:0
                                      // & 0x3F: maskiert alle Bits außer den untersten 6 (0b00111111)
                                      // Ergebnis: Exception Class

    if (ec == EC_SVC) // Syscall
    {
    }
    else
    {
        uart_puts("**** KERNEL PANIC ****\nSync Exception\n");
        while (1)
        {
        };
    }
}