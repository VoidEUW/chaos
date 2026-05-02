/**
 * @file kernel/main.c
 * @brief Einstiegspunkt des Kernels
 *
 * @details
 *      Einstiegspunkt des Kernels, wo der Rahmen des Programms
 *      gesetzt wird.
 *
 * @author Lukas Kreuz
 */

#include "drivers/uart.h"

void kernel_main() {
    uart_puts("[ BOOT ] ChaOS booting...\n");    
    while(1); // Endlosschleife
}