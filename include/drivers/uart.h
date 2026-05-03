/**
 * @file    drivers/uart.h
 * @brief   UART Treiber für ChaOS
 *
 * @details
 *      Implementiert einen einfachen Treiber für die UART-Ausgabe. Damit ist ein rudimentärer
 *      Test der Funktionen möglich.
 *
 * @author  Lukas Kreuz
 */

#pragma once

#include <stdint.h>

#define UART (volatile uint32_t *)0x09000000

/**
 * @brief   Gibt ein Zeichen in UART aus
 *
 * @param   char c              Zeichen, welches ausgegeben werden soll
 * @return  void
 */
void uart_putc(char c);

/**
 * @brief   Gibt eine Zeichenkette in UART aus
 *
 * @param   const char *s       Zeichenkette, welches ausgegeben werden soll
 * @return  void
 */
void uart_puts(const char *s);