/*
 * master_test.h
 *
 *  Created on: 2026-01-13
 *      Author: Student
 */

#ifndef MASTER_TEST_H_
#define MASTER_TEST_H_

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#endif

#include "stdint.h"
#define EN_BIT (1 << 31)
#define MRPFD_BIT (1 << 18)
#define PFS_2 0
#define PFS_4 (1 << 17)
#define PFS_8 (1 << 16)
#define PFS_16 (1 << 16 | 1 << 17)
#define eSSTM_160 0
#define eSSTM_267 (1 << 13)
#define eSSTM_320 (1 << 12)
#define TM_SCT 0
#define TM_BLT (1 << 10)
#define TM_MBLT (1 << 9)
#define TM_2eVME (1 << 9 | 1 << 10)
#define TM_2eSST (1 << 8)
#define TM_2eSST_BROADCAST (1 << 8 | 1 << 10)
#define DBW_16 (0 << 6)
#define DBW_32 (1 << 6)
#define SUP (1 << 5)
#define PGM (1 << 4)
#define ADMODE_A16 0
#define ADMODE_A24 (1 << 3)
#define ADMODE_A32 (1 << 2)
#define ADMODE_A64 (1 << 1)
#define ADMODE_CR_CSR (1 << 1 | 1 << 3)
#define ADMODE_USER1 (1 << 0)
#define ADMODE_USER2 (1 << 0 | 1 << 3)
#define ADMODE_USER3 (1 << 0 | 1 << 2)
#define ADMODE_USER4 (1 << 0 | 1 << 2 | 1 << 3)

#define START_UPPER 0x0
#define START_LOWER 0xc0000000
#define TRANSLATION_OFFSET_LOWER 0x40000000
#define TRANSLATION_OFFSET_UPPER 0x00000000
#define END_UPPER 0x0
#define END_LOWER 0xc0010000

int fun1(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int fun2(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int fun3(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int fun4(int outbound_addr, uint32_t start_addr_to_write_upper);
//void* init_master(int whichMaster, uint32_t startUpper,uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteMaster);
void* init_master(int whichMasterToWrite,uint32_t startUpper,uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteMaster);
#endif /* MASTER_TEST_H_ */
