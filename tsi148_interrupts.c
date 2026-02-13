/*
 * tsi148_interrupts.c
 *
 *  Created on: 2025-12-02
 *      Author: Student
 */
#include "tsi148_interrupts.h"
#include "avme9630.h"
#include "ip235.h"
// Macros with bit operations
#define BIT1 (1<<1)
#define BIT2 (1<<2)
#define BIT3 (1<<3)
#define BIT4 (1<<4)
#define BIT5 (1<<5)
#define BIT6 (1<<6)
#define BIT7 (1<<7)
#define ALL_VME_IRQS_MASK (BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6 | BIT7)


void *interrupt_create_thread();

extern volatile Tsi148_CRG_t *base;
//Struct for qnx interrupts
struct sigevent event;
int interrupt_id;
volatile uint32_t IackVector = 0; // vectors from VME interrupt
volatile uint32_t VmeInterruptSource = 0; // Which Vme IRQ line (1-7)

/* Must match the vector programmed in main.c for IP235. */
static const uint8_t k_ip235_vector = 0x55;
uint32_t swap32(uint32_t val) {
    return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
            | ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000));
}

//ISR function,
const struct sigevent *tsi148_isr() {
    uint32_t status = swap32(base->lcsr.INTS);
    uint32_t level;
    for (level = 7; level >= 1; level--) {
        // Checking interrupt source
        if (status & (1 << level)) {
            VmeInterruptSource = level;
            IackVector = swap32((base->lcsr.VIACK_regs[level - 1]));

            return &event;
        }
    }
    return NULL;
}
//This is a function that needs to be called in main, after Tsi148_Init()
uint32_t Tsi148_Interrupt_Init() {
    // Func disabling interrupts for config
    pthread_t tid;
    printf("%d\n", IRQLine);
    interrupt_disable(IRQLine);
    // Config registers in TSI device
    interrupt_enable(IRQLine);
    pthread_create(&tid, NULL, interrupt_create_thread, NULL);
    return 0;
}
/*In this function u need to add logic with interrupt service.
 * Interrupt source from Vme is stored in VmeInterruptSource, IACK vector is in IackVector
 */
void *interrupt_create_thread() {
    ThreadCtl(_NTO_TCTL_IO, 0);
    SIGEV_INTR_INIT(&event);
    interrupt_id = InterruptAttach(IRQLine, tsi148_isr, NULL, 0,
                                   _NTO_INTR_FLAGS_TRK_MSK);

    if (interrupt_id == -1) {
        return -1;
    }
    printf("Interrupt init complete\n");
    while (1) {
        InterruptWait(0, NULL);
		uint8_t vec = (uint8_t)(IackVector & 0xFFU);
		printf("interrupt recived from %d, vector=0x%02X\n", VmeInterruptSource, vec);

		/* IP235 interrupt: clear carrier pending and restart the cycle for continuous operation. */
		if (vec == k_ip235_vector && avme9630_mmap) {
			avme9630_mmap->AVME9630_regs.IP_ICR = 0x01; /* IP-A Int0 clear (RORA) */
			IP235_Start(&avme9630_mmap->IP_A_IO);
		}
    }

    return 0;
}

uint32_t interrupt_disable(uint8_t IrqLine) {
    uint32_t inten = swap32(base->lcsr.INTEN);
    inten &= ~(ALL_VME_IRQS_MASK);
    base->lcsr.INTEN = swap32(inten);
    InterruptMask(IrqLine, 0);
    return 0;
}

uint32_t interrupt_enable(uint8_t IrqLine) {

    uint32_t inten = swap32(base->lcsr.INTEN);
    inten |= (ALL_VME_IRQS_MASK);

    uint32_t inteo = swap32(base->lcsr.INTEO);
    inteo |= (ALL_VME_IRQS_MASK);

    base->lcsr.INTEO = swap32(inteo);
    base->lcsr.INTEN = swap32(inten);
    InterruptUnmask(IrqLine, 0);
    return 0;
}



//Test func, press key from 1-7 and generate coresponding interrupt
uint32_t get_interrupt() {
    char c= getchar();

    if ('1' == c||'2' == c||'3' == c||'4' == c||'5' == c||'6' == c||'7' == c) {
        uint32_t vicr = swap32(base->lcsr.VICR);
        printf("VICR = %08x\n", vicr);
        printf("Interrupt created on %c: \n",c);
        ///W tym miejscu wpisujesz rzadny numer przerwania, na to miejsce przesuwamy bit
        uint32_t xyz = (uint32_t) c;
        vicr |= (xyz << 8);
        base->lcsr.VICR = swap32(vicr);
    }
    return 0;
}
