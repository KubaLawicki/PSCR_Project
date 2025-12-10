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
void* interrupt_thread(void* arg);
extern volatile Tsi148_CRG_t *base;
//Struct for qnx interrupts
struct sigevent event;
int interrupt_id;

//BEDZIEMY UZYWAC InterruptAttachEvent do obslugi przerwania w watku qnx

//ISR function
const struct sigevent* tsi148_isr(void* area, int id) {
    Tsi148_CRG_t* regs = (Tsi148_CRG_t*)area;
    uint32_t status = regs->lcsr.INTS;
    // Checking if interrupt is from IRQ3
    if (status & BIT3) {
        return &event;
    }
    return NULL;
}
uint32_t Tsi148_Interrupt_Init() {
    // Tworzymy watek (handlara)
    // Func disabling interrupts for config
    uint8_t IRQLine = 0;
    pthread_t tid;
    uint32_t reg = base->pcfs.MXLA_MNGN_INTP_INTL;
    Tsi148_extract_INTL(reg, &IRQLine);
    printf("%d", IRQLine);
    interrupt_disable(IRQLine);
    // Config registers in TSI device
    Tsi148_Interrupt_Registers_Init();
    //Creating thread  ISR and passsing next operations to thread
    SIGEV_INTR_INIT(&event);
    interrupt_id = InterruptAttach(IRQLine, tsi148_isr, (void*)base, sizeof(Tsi148_CRG_t), _NTO_INTR_FLAGS_TRK_MSK);
    pthread_create(&tid, NULL, interrupt_thread, (void*)(intptr_t)IRQLine);
    if (interrupt_id == -1) {
        return -1;
    }
    //Enabling interrupts in device and Qnx at the begining of thread function
    printf("Interrupt init complete");
    return 0;
}

uint32_t interrupt_disable(uint8_t IrqLine) {
    //INTEN setting bits 7-1 on 0, page in user manual 308, CRG
    // Setting INTEN bits to 0 -disable of interrupts
    base->lcsr.INTEN &= ~(BIT3);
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
void* interrupt_thread(void* arg) {
    int pci_irq_line = (int)(intptr_t)arg;
    uint32_t iack_val;
    uint8_t data;
    //Enabling interrupts in device and Qnx
    interrupt_enable(pci_irq_line);
    while (1) {
        InterruptWait(0, NULL);
        iack_val = base->lcsr.VIACK_regs[2];
        data = (uint8_t)(iack_val & 0xFF);
        printf("Data from interrupt recived");
        //Finishing interrupts
        InterruptUnmask(pci_irq_line, interrupt_id);
    }
    return NULL;
}
