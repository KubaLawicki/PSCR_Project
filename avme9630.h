#ifndef _AVME9630_H
#define _AVME9630_H

#include "cio32_regs.h"
#include "ip235.h"

/* ============================================================================
 * AVME9630 Carrier Board Register Structure
 *
 * CBSR - Carrier Board Status Register (offset 0x01)
 *   Bit 3: GIE (Global Interrupt Enable) - 1=enabled, 0=disabled
 *
 * ILR - Interrupt Level Register (offset 0x03)
 *   Bits 2-0: VME IRQ level (1-7) for IP slot A INTREQ0
 *
 * IP_IER - IP Interrupt Enable Register (offset 0x29)
 *   Bit 0: IP-A Int0 enable
 *   Bit 1: IP-A Int1 enable
 *   Bit 2: IP-B Int0 enable
 *   ...
 *
 * IP_IPR - IP Interrupt Pending Register (offset 0x2B)
 * IP_ICR - IP Interrupt Clear Register (offset 0x2D)
 * ============================================================================ */

typedef struct __attribute__((packed)) {
	uint8_t unused_1;
	uint8_t CBSR;           /* 0x01: Carrier Board Status Register */
	uint8_t unused_2;
	uint8_t ILR;            /* 0x03: Interrupt Level Register */
	uint8_t unused_3;
	uint8_t IP_ER;          /* 0x05: IP Error Register */
	uint8_t unused_4;
	uint8_t IP_EMR;         /* 0x07: IP Error Mask Register */
	uint8_t unused_a[8];
	uint8_t unused_5;
	uint8_t IP_A_MBA_SR;    /* 0x11: IP-A Memory Base Address Status */
	uint8_t unused_6;
	uint8_t IP_B_MBA_SR;    /* 0x13: IP-B Memory Base Address Status */
	uint8_t unused_7;
	uint8_t IP_C_MBA_SR;    /* 0x15: IP-C Memory Base Address Status */
	uint8_t unused_8;
	uint8_t IP_D_MBA_SR;    /* 0x17: IP-D Memory Base Address Status */
	uint8_t unused_b[8];
	uint8_t unused_9;
	uint8_t IP_IER;         /* 0x29: IP Interrupt Enable Register */
	uint8_t unused_10;
	uint8_t IP_IPR;         /* 0x2B: IP Interrupt Pending Register */
	uint8_t unused_11;
	uint8_t IP_ICR;         /* 0x2D: IP Interrupt Clear Register */
	uint8_t unused_18[26];

} avme9630_cbr_t;

/* CBSR bit definitions */
#define AVME9630_CBSR_GIE           (1U << 3)  /* Global Interrupt Enable */

/* IP Interrupt bit positions (for IP_IER, IP_IPR, IP_ICR) */
#define AVME9630_IP_A_INT0          (1U << 0)
#define AVME9630_IP_A_INT1          (1U << 1)
#define AVME9630_IP_B_INT0          (1U << 2)
#define AVME9630_IP_B_INT1          (1U << 3)

/* ============================================================================
 * AVME9630 Memory Map
 *
 * IP-A (IP235): I/O space 0x80 bytes + ID space 0x40 bytes = 0xC0 bytes
 * AVME9630 carrier registers: 0x40 bytes
 * IP-B (CIO32): I/O space 0x80 bytes + ID space 0x40 bytes = 0xC0 bytes
 * ============================================================================ */

typedef struct __attribute__((packed)) {
	/* IP-A: IP235 D/A Converter (0x00 - 0xBF) */
	ip235_io_t     IP_A_IO;         /* 0x00-0x7F: IP235 I/O space */
	ip235_id_t     IP_A_ID;         /* 0x80-0xBF: IP235 ID space */

	/* AVME9630 Carrier Board Registers (0xC0 - 0xFF) */
	avme9630_cbr_t AVME9630_regs;   /* 0xC0-0xFF: Carrier control */

	/* IP-B: CIO32 Parallel I/O (0x100 - 0x1BF) */
	cio32_io_t     IP_B_IO;         /* 0x100-0x17F: CIO32 I/O space */
	cio32_id_t     IP_B_ID;         /* 0x180-0x1BF: CIO32 ID space */

} avme9630map_t;

extern avme9630map_t *avme9630_mmap;

#endif