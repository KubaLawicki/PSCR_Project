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

#ifdef __QNXNTO__
#include <hw/pci.h>
#include <sys/neutrino.h>
#include <sys/mman.h>

#endif
uint32_t Tsi148_Interrupt_Init(volatile Tsi148_CRG_t* base);
uint32_t interrupt_disable(volatile Tsi148_CRG_t* base);
uint32_t interrupt_enable(volatile Tsi148_CRG_t* base);
#endif /* TSI148_INTERRUPTS_H_ */
