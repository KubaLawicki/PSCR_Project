/*
 * tsi148_interrupts.h
 *
 *  Created on: 2025-12-02
 *      Author: Student
 */

#ifndef TSI148_INTERRUPTS_H_
#define TSI148_INTERRUPTS_H_
#include <stdint.h>
#include "tsi148_regs.h"
#include "tsi148_pci.h"
#include <stdio.h>

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#include <pthread.h>
#endif
//This function need to be called in main, after Tsi148_Init()
uint32_t Tsi148_Interrupt_Init();
uint32_t interrupt_disable(uint8_t IrqLine);
uint32_t interrupt_enable(uint8_t IrqLine);
uint32_t get_interrupt();
#endif /* TSI148_INTERRUPTS_H_ */
