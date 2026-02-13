
#ifndef _CIO32_H
#define _CIO32_H

#include "cio32_regs.h"
#include "avme9630.h"
#include <stdio.h>

/**
 * Zapis do rejestru CIO32 przez Controller #1
 *
 * - io_space  Wskaźnik na IO Space CIO32
 * - reg       Offset rejestru
 * - val       Wartość do zapisu
 */
void CIO32_WriteReg_c1(cio32_io_t *io_space, uint8_t reg, uint8_t val);

/**
 * Zapis do rejestru CIO32 przez Controller #2
 */
void CIO32_WriteReg_c2(cio32_io_t *io_space, uint8_t reg, uint8_t val);

/**
 * Odczyt rejestru CIO32 przez Controller #1
 */
uint8_t CIO32_ReadReg_c1(cio32_io_t *io_space, uint8_t reg);

/**
 * Odczyt rejestru CIO32 przez Controller #2
 */
uint8_t CIO32_ReadReg_c2(cio32_io_t *io_space, uint8_t reg);

/**
 * Reset logiczny układu CIO32
 *
 * Reset realizowany przez zapis do Master Interrupt Control Register.
 */
void CIO32_reset(cio32_io_t *io_space);

/**
 * Sekwencja inicjalizacji CIO32 po resecie
 *
 * Wykonuje wymaganą przez układ sekwencję odczytów i zapisów
 * rejestru MICR w celu poprawnej synchronizacji.
 */
void CIO32_init(cio32_io_t *io_space);

/**
 * Konfiguracja portów A/B oraz Timer1
 *
 * Funkcja ustawia:
 *  - Port A: tryb wejsciowy
 *  - Port B: tryb wyjsciowy
 *  - Timer1: generator okresowy (~4096 Hz)
 */
void CIO32_set_config(cio32_io_t *io_space);

/**
 * Wypisanie informacji z ID Space CIO32
 *
 * - id_space  Wskaznik na ID Space modulu CIO32
 */
void CIO32_print_id(cio32_id_t *id_space);

#endif
