#ifndef _AVME9630_H
#define _AVME9630_H

#include "cio32_regs.h"
#include "ip235.h"

typedef struct {
	uint8_t unused_1;
	uint8_t CBSR;
	uint8_t unused_2;
	uint8_t ILR;
	uint8_t unused_3;
	uint8_t IP_ER;
	uint8_t unused_4;
	uint8_t IP_EMR;
	uint8_t unused_a[8];
	uint8_t unused_5;
	uint8_t IP_A_MBA_SR;
	uint8_t unused_6;
	uint8_t IP_B_MBA_SR;
	uint8_t unused_7;
	uint8_t IP_C_MBA_SR;
	uint8_t unused_8;
	uint8_t IP_D_MBA_SR;
	uint8_t unused_b[8];
	uint8_t unused_9;
	uint8_t IP_IER;
	uint8_t unused_10;
	uint8_t IP_IPR;
	uint8_t unused_11;
	uint8_t IP_ICR;
	uint8_t unused_18[26];

}avme9630_cbr_t;

typedef struct {
	ip235_io_raw_t IP_A_IO;
	ip235_id_raw_t IP_A_ID;
	avme9630_cbr_t AVME9630_regs;
	cio32_io_t IP_B_IO;
	cio32_id_t IP_B_ID;

}avme9630map_t ;

extern avme9630map_t *avme9630_mmap;

#endif