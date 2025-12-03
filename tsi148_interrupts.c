/*
 * tsi148_interrupts.c
 *
 *  Created on: 2025-12-02
 *      Author: Student
 */
#include "tsi148_interrupts.h"

struct sigevent event;
const struct sigevent *handler(void *not_used, int id) {
	if (check_status_register())
		return (&event);
	else
		return (NULL);
}
uint32_t Tsi148_Interrupt_Init(volatile Tsi148_CRG_t* base) {
	// Tworzymy watek (handlara)

	ThreadCtl (_NTO_TCTL_IO, 0);
	uint32_t reg = base->pcfs.MXLA_MNGN_INTP_INTL;
	uint8_t IRQLine = 0;
	Tsi148_extract_INTL(reg, &IRQLine);
	id = InterruptAttach (IRQLine, handler, NULL, 0, ...);
	printf("%d", IRQLine);
	return 0;
}
uint32_t interrupt_disable(volatile Tsi148_CRG_t* base){
	//INTEN setting bits 7-1 on 0, page in user manual 308, CRG
	// BIT 1 IRQ1EN
	uint32_t mask =(1<<1);
	base->lcsr.INTEN &= (~mask);
	return 0;
}

uint32_t interrupt_enable(volatile Tsi148_CRG_t* base){
	//INTEN setting bits 7-1 on 0, page in user manual 308, CRG
	// BIT 1 IRQ1EN
	uint32_t mask =(1<<1);
	base->lcsr.INTEN |= mask;
	return 0;
}
