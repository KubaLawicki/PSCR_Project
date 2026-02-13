#pragma once

#include "cio32_regs.h"

/**
 * AVME9630 Carrier Board Control Registers
 *
 * Struktura odwzorowująca przestrzeń rejestrów
 * Carrier Board AVME9630.
 *
 */
typedef struct
{
	uint8_t unused_1;
	uint8_t CBSR; // Carrier Board Status Register
	uint8_t unused_2;
	uint8_t ILR; // Interrupt Level Register
	uint8_t unused_3;
	uint8_t IP_ER; // IP Error Register
	uint8_t unused_4;
	uint8_t IP_EMR; // IP Memory Enable Register
	uint8_t unused_a[8];
	uint8_t unused_5;
	uint8_t IP_A_MBA_SR; // IP_A Memory Base Address & Size Register
	uint8_t unused_6;
	uint8_t IP_B_MBA_SR; // IP_B Memory Base Address & Size Register
	uint8_t unused_7;
	uint8_t IP_C_MBA_SR; // IP_C Memory Base Address & Size Register
	uint8_t unused_8;
	uint8_t IP_D_MBA_SR; // IP_D Memory Base Address & Size Register
	uint8_t unused_b[8];
	uint8_t unused_9;
	uint8_t IP_IER; // IP Interrupt Enable Register
	uint8_t unused_10;
	uint8_t IP_IPR; // IP Interrupt Pending Register
	uint8_t unused_11;
	uint8_t IP_ICR; // IP Interrupt Clear Register
	uint8_t unused_18[26];

} avme9630_cbr_t;

/**
 * AVME9630 Carrier Board – I/O Memory Map
 *
 * Struktura mapująca pełną przestrzeń I/O
 * karty AVME9630.
 *
 */
typedef struct
{
	// struktura IP325 IP_A IO Space;
	// struktura IP235 IP_A ID Space;
	uint8_t temp[192]; // tymczarowy bufor, do usuniecia jesli uzupelnione beda struktury IP235
	avme9630_cbr_t AVME9630_regs;
	cio32_io_t IP_B_IO; // Mapped IO Space
	cio32_id_t IP_B_ID; // Mapped ID Space

} avme9630map_t;

extern avme9630map_t *avme9630_mmap;
