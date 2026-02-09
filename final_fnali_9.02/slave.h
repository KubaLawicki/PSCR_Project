/*
 * slave.h
 *
 *  Created on: 2026-02-09
 *      Author: Student
 */

#ifndef SLAVE_TEST_H_
#define SLAVE_TEST_H_

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#endif

#include "stdint.h"
#define EN_slave (1 << 31)
#define TH (1 << 18)
#define VFS_512 (1 << 16 | 1 << 17)
#define VFS_256 (1 << 17)
#define VFS_128 (1 << 16)
#define VFS_64
#define SST_320 (1 << 13)
#define SST_267 (1 << 12)
#define SST_160
#define eSSTB (1 << 11)
#define eSST (1 << 10)
#define eVME (1 << 9)
#define MBLT (1 << 8)
#define BLT (1 << 7)
#define AS_A64 (1 << 6)
#define AS_A32 (1 << 5)
#define AS_A24 (1 << 4)
#define AS_A16
#define SUPR (1 << 3)
#define NPRIV (1 << 2)
#define PGM_slave (1 << 1)	// Program Mode
#define DATA (1 << 0)		// Enabled to respond to VMEbus data access cycles

#define START_UPPER 0x0
#define START_LOWER 0xc0000000
#define TRANSLATION_OFFSET_LOWER 0x40000000
#define TRANSLATION_OFFSET_UPPER 0x00000000
#define END_UPPER 0x0
#define END_LOWER 0xc0010000

int set_start_addr_slave(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int set_end_addr_slave(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int set_offset_translation_slave(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower);
int set_translation_attr_slave(int inbound_addr, uint32_t start_addr_to_write_upper);
void* init_slave(int whichSlaveToWrite,uint32_t startUpper,uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteSlave);

#endif /* SLAVE_TEST_H_ */
