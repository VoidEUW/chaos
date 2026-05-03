/**
 * @file aarch64/exceptions.h
 * @brief Exceptions
 *
 * @details
 *      Hier werden die Exceptions desklariert
 *
 * @author Lukas Kreuz
 */

#pragma once

#include <stdint.h>

#define EC_UNKNOWN 0x00         // Unbekannte Klasse
#define EC_UNDEFINED_INSTR 0x0F // Ungültiger Befehl
#define EC_SVC 0x15             // Systemaufruf
#define DATA_ABORT 0x25         // ungültige Speicheradresse
#define INSTR_ABORT 0x21        // ungüötige Befehlsadresse

/**
 * @brief Liest, welcher Exceptiontyp auftritt.
 *
 * @details
 *      read_esr holt sich diese Information aus
 *      einem Register namens `ESR_EL1` (Kernel-Modus)
 */
static inline uint64_t read_esr(void);

/**
 * @brief Entscheided je nach Exceptiontyp für weiteres
 */
void sync_handler(void);