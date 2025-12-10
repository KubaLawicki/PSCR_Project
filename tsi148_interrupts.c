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
 * 3. INTM2 - performing routing from VME to PCI done
 * 4. VIACK
 * 5. VICR - maybe use IRQS bit, but for now not used
 * 5. INTS
 */

/*NOTE:
 *We assume, that interrupt on VME is on IRQ3 and mapping it to INTA on PCI
 */
extern volatile Tsi148_CRG_t *base;
//BEDZIEMY UZYWAC InterruptAttachEvent do obslugi przerwania w watku qnx
uint32_t Tsi148_Interrupt_Init() {
    // Tworzymy watek (handlara)
    // Func disabling interrupts for config
    uint32_t reg = base->pcfs.MXLA_MNGN_INTP_INTL;
    uint8_t IRQLine = 0;
    Tsi148_extract_INTL(reg, &IRQLine);
    interrupt_disable(IRQLine);
    // Config registers in TSI device
    Tsi148_Interrupt_Registers_Init();
    //Creating thread  ISR and passsing next operations to thread

    //Enabling interrupts in device and Qnx
    ThreadCtl(_NTO_TCTL_IO, 0);
    id = InterruptAttach(IRQLine, handler, NULL, 0, ...);
    printf("%d", IRQLine);
    return 0;
}

uint32_t interrupt_disable(uint8_t IrqLine) {
    //INTEN setting bits 7-1 on 0, page in user manual 308, CRG
    // Setting INTEN bits to 0 -disable of interrupts
    base->lcsr.INTEN = 0x00000000;
    //Masking interrupt in qnx
    InterruptMask(IrqLine, 0);
    return 0;
}

uint32_t interrupt_enable(uint8_t IrqLine) {
    //Enabling interrupts
    //IRQ3EN
    base->lcsr.INTEN |= (BIT3);
    InterruptUnmask(IrqLine, 0);
    return 0;
}

uint32_t Tsi148_Interrupt_Registers_Init() {
    //Mapping IRQ3 from VME to INTA from PCI, 00
    base->lcsr.INTM2 &= ~((BIT6 | BIT7));
    //Enabling VME IRQ3 to be PCI INTX
    base->lcsr.INTEO |= (BIT3);
    return 0;
}
