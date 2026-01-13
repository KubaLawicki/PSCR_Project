/*
 * master_test.h
 *
 *  Created on: 2026-01-13
 *      Author: Student
 */

#ifndef MASTER_TEST_H_
#define MASTER_TEST_H_
#include "stdint.h"

// a16
// SCT tylko
// SSTM same zera
// PFS same zera
// EN_BIT 1
// MRPFD_BIT 0
// ADMODE same zera
#define EN_BIT 1
#define MRPFD_BIT 1
#define PFS1 1
#define PFS0 1
#define Krzak2 0
#define Krzak1 0
#define Krzak0 0
#define TM2 1
#define TM1 1
#define TM0 1
#define DBW1 1
#define DBW0 1
#define SUP 1
#define PGM 1
#define ADMODE3 0
#define ADMODE2 0
#define ADMODE1 0
#define ADMODE0 0


// TODO: DOPRACOWAC MAKRO PODAJEMY SERIE BITOW A NIE POJEDYNCZE
#define OTAT_VAL ( \
    (ADMODE0<<0)  | (ADMODE1<<1)  | (ADMODE2<<2)  | (ADMODE3<<3)  | \
    (PGM<<4)  | (SUP<<5)  | (DBW0<<6)  | (DBW1<<7)  | \
    (TM0<<8)  | (TM1<<9)  | (TM2<<10) | (Krzak0<<11) | \
    (Krzak1<<12) | (Krzak2<<13) | \
    (PFS0<<16) | (PFS1<<17) | (MRPFD_BIT<<18) | (EN_BIT<<31) )

#define START_UPPER 0x0
#define START_LOWER 0xc0000000
#define TRANSLATION_OFFSET_LOWER 0x40000000
#define TRANSLATION_OFFSET_UPPER 0x00000000
#define END_UPPER 0x0
#define END_LOWER 0xc0010000

int fun1(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower);
int fun2(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower);
int fun3(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower);
int fun4(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower);

#endif /* MASTER_TEST_H_ */
