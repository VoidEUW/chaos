/**
 * @file drivers/uart.c
 * @brief UART Treiber für ChaOS
 *
 * @details
 *      Implementiert einen einfachen Treiber für die UART-Ausgabe. Damit ist ein rudimentärer
 *      Test der Funktionen möglich.
 *
 * @author Lukas Kreuz
 */

#include "drivers/uart.h"

void uart_putc(char c)
{
    // Register raussuchen und Wert überschreiben für Buchstaben
    volatile uint32_t *uart = UART;
    *uart = c;
}

void uart_puts(const char *s)
{
    // Für jeden einzelnen Buchstaben ausführen
    for (; *s != '\0'; s++)
    {
        uart_putc(*s);
    }
}