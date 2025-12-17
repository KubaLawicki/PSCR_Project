/*
 * tsi148_interrupts.c
 *
 *  Created on: 2025-12-02
 *      Author: Student
 */
#include "tsi148_interrupts.h"
#define BIT1 (1<<1)
#define BIT2 (1<<2)
#define BIT3 (1<<3)
#define BIT4 (1<<4)
#define BIT5 (1<<5)
#define BIT6 (1<<6)
#define BIT7 (1<<7)
#define ALL_VME_IRQS_MASK (BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6 | BIT7)


/*NOTE:
 *We assume, that interrupt on VME is on IRQ3 and mapping it to INTA on PCI
 */
//Local functions
void *interrupt_create_thread();

//Struct for qnx interrupts
//Global variables

extern volatile Tsi148_CRG_t *base;
struct sigevent event;
int interrupt_id;
volatile uint32_t iack_val = 0;
volatile uint8_t VMeInterruptSource = 0;

//LUT for picking coresponding VME interrupt source
// We assume that IRQ 7 has highest priority, IRQ 1 has lowest
/* * values:
 * [128-255] -> Bit 7 set -> source WmeIRQ 7
 * [64-127]  -> Bit 6 set -> source WmeIRQ 6
 * [32-63]   -> Bit 5 set -> source WmeIRQ 5
 * [16-31]   -> Bit 4 set -> source WmeIRQ 4
 * [8-15]    -> Bit 3 set -> source WmeIRQ 3
 * [4-7]     -> Bit 2 set -> source WmeIRQ 2
 * [2-3]     -> Bit 1 set -> source WmeIRQ 1
 * [0-1]     -> Bit reserved in INTS  -> no source -  0
 */
static const uint8_t VmePriority_lookup[256] = {
    0, 0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7
};

uint32_t swap32(uint32_t val) {
    return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
            | ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF00000));
}

//ISR function

const struct sigevent *tsi148_isr() {
    uint32_t status = swap32(base->lcsr.INTS);

    uint8_t level = VmePriority_lookup[status];

    VMeInterruptSource = (uint8_t) level;

    // Checking if interrupt is from IRQ3
    if (level > 0) {
        // Clearing interrupt source
        switch (level) {
            case 1:
                iack_val = swap32(base->lcsr.VIACK_regs[0]);
                break;
            case 2:
                iack_val = swap32(base->lcsr.VIACK_regs[1]);
                break;
            case 3:
                iack_val = swap32(base->lcsr.VIACK_regs[2]);
                break;
            case 4:
                iack_val = swap32(base->lcsr.VIACK_regs[3]);
                break;
            case 5:
                iack_val = swap32(base->lcsr.VIACK_regs[4]);
                break;
            case 6:
                iack_val = swap32(base->lcsr.VIACK_regs[5]);
                break;
            case 7:
                iack_val = swap32(base->lcsr.VIACK_regs[6]);
                break;
            default:
                break;
        }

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

void *interrupt_create_thread() {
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

        printf("interrupt recived from %d \n", VMeInterruptSource);
    }

    return 0;
}

uint32_t interrupt_disable(uint8_t IrqLine) {
    // Setting INTEN bits to 0 -disable of interrupts
    uint32_t inten = swap32(base->lcsr.INTEN);
    inten &= ~(ALL_VME_IRQS_MASK);
    base->lcsr.INTEN = swap32(inten);
    //Masking interrupt in qnx
    InterruptMask(IrqLine, 0);
    return 0;
}

uint32_t interrupt_enable(uint8_t IrqLine) {
    //Enabling interrupts
    //IRQ3EN
    uint32_t inten = swap32(base->lcsr.INTEN);
    inten |= (ALL_VME_IRQS_MASK);

    uint32_t inteo = swap32(base->lcsr.INTEO);
    inteo |= (ALL_VME_IRQS_MASK);

    base->lcsr.INTEO = swap32(inteo);
    base->lcsr.INTEN = swap32(inten);
    InterruptUnmask(IrqLine, 0);
    return 0;
}
//Any cofig in registers, that must be done before enabling interrupts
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
        uint32_t vicr = swap32(base->lcsr.VICR);
        vicr &= ~(0x7FF);
        uint8_t vector = 0xAA;
        vicr |= (3 << 8) | vector;
        base->lcsr.VICR = swap32(vicr);
    }
    return 0;
}
