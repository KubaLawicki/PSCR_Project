/*
 * tsi148_interrupts.c
 *
 *  Created on: 2025-12-02
 *      Author: Student
 */
#include "tsi148_interrupts.h"
#define BIT3 (1<<3)
#define BIT6 (1<<6)
#define BIT7 (1<<7)

/*REGISTES TO USE
 * 1. INTEN
 * 2. INTEO - enabling routing from VME to PCI done
 * 3. INTM2 - performing routing from VME to PCI done niepotrzebne
 * 4. VIACK - potrzebne
 * 5. VICR - maybe use IRQS bit, but for now not used,
 * 5. INTS -niepotrzebne
 */

/*NOTE:
 *We assume, that interrupt on VME is on IRQ3 and mapping it to INTA on PCI
 */
void* interrupt_create_thread();
extern volatile Tsi148_CRG_t *base;
//Struct for qnx interrupts
struct sigevent event;
int interrupt_id;
volatile uint32_t iack_val = 0;
//BEDZIEMY UZYWAC InterruptAttachEvent do obslugi przerwania w watku qnx

uint swap32(uint32_t val) {
	return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
			| ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF00000));
}
//ISR function
const struct sigevent* tsi148_isr() {

	uint32_t status = swap32(base->lcsr.INTS);
	// Checking if interrupt is from IRQ3
	if (status & BIT3) {
		iack_val = swap32((base->lcsr.VIACK_regs[2]));

		return &event;
	}
	return NULL;
}

uint32_t Tsi148_Interrupt_Init() {
	// Func disabling interrupts for config
	pthread_t tid;
	printf("%d\n", IRQLine);
	interrupt_disable(IRQLine);
	// Config registers in TSI device
	Tsi148_Interrupt_Registers_Init();
	interrupt_enable(IRQLine);
	pthread_create(&tid, NULL, interrupt_create_thread, NULL);
	return 0;
}
void* interrupt_create_thread() {
	ThreadCtl(_NTO_TCTL_IO, 0);
	SIGEV_INTR_INIT(&event);
	interrupt_id = InterruptAttach(IRQLine, tsi148_isr, NULL, 0,
			_NTO_INTR_FLAGS_TRK_MSK);

	if (interrupt_id == -1) {
		return -1;
	}
	//Enabling interrupts in device and Qnx at the begining of thread function
	printf("Interrupt init complete\n");
	while (1) {
		InterruptWait(0, NULL);

		printf("interrupt recived\n");

	}

	return 0;
}

uint32_t interrupt_disable(uint8_t IrqLine) {
	//INTEN setting bits 7-1 on 0, page in user manual 308, CRG
	// Setting INTEN bits to 0 -disable of interrupts
	uint32_t inten = swap32(base->lcsr.INTEN);
	inten &= ~(BIT3);
	base->lcsr.INTEN = swap32(inten);
	//Masking interrupt in qnx
	InterruptMask(IrqLine, 0);
	return 0;
}

uint32_t interrupt_enable(uint8_t IrqLine) {
	//Enabling interrupts
	//IRQ3EN
	uint32_t inten = swap32(base->lcsr.INTEN);
	inten |= (BIT3);

	uint32_t inteo = swap32(base->lcsr.INTEO);
	inteo |= (BIT3);

	base->lcsr.INTEO = swap32(inteo);
	base->lcsr.INTEN = swap32(inten);
	InterruptUnmask(IrqLine, 0);
	return 0;
}

uint32_t Tsi148_Interrupt_Registers_Init() {
	//Mapping IRQ3 from VME to INTA from PCI, 00
	//	uint32_t intn2 = swap32(base->lcsr.INTM2);
	//	intn2 &= ~((BIT6 | BIT7));
	//	base->lcsr.INTM2 = swap32(intn2);


	//Enabling VME IRQ3 to be PCI INTX
	//	uint32_t inteo = swap32(base->lcsr.INTEO);
	//	inteo |=(BIT3);
	//	base->lcsr.INTEO =swap32(inteo);
	return 0;
}
uint32_t get_interrupt() {
	char c = getchar();
	if ('3' == c) {
		printf("test\n");
		uint32_t vicr =swap32(base->lcsr.VICR);
		vicr &= ~(0x7FF);
		uint8_t vector = 0xAA;
		vicr |=(3<<8)|vector;
		base->lcsr.VICR =swap32(vicr);
	}
}
