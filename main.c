// main.c
#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
#include "master_test.h"
#include "slave.h"
#include "ip235.h"
#include "avme9630.h"
#include "cio32.h"
volatile Tsi148_CRG_t* base;

// ======== VME =========
struct cio32IOSpace cio_io_space;
struct cio32IDSpace cio_id_space;
struct ip235IOSpace ip_io_space;
struct ip235IDSpace ip_id_space;
struct avmeIO_memorymap *avme9630_mm_space0;
struct avmeIO_memorymap *avme9630_mm_space3;
// ======================


int main(void) {
	if (Tsi148_Init() != 0) {
		return -1; // B��d, wychodzimy
	}
	if (Tsi148_Interrupt_Init() != 0) {
		return -1; // B��d, wychodzimy
	}
	printf("System ready for work.\n");

	// Wywo�anie waszych funkcji - powodzenia chopaki :)

	// ======== VME =========
	//uint32_t atributeToWrite = (ADMODE_A16  | SUP | DBW_16 | TM_SCT | eSSTM_160 | PFS_16 | MRPFD | EN_master);
	uint32_t atributeToWrite = 0; //( EN_BIT);
	//atributeToWrite &= (~(1<<4));
	atributeToWrite |= EN_master;
	printf("Attribute to write 0X%8.8X \n", atributeToWrite);

	// sprawdzenie rejestru/adresu Master
	void* pMasterVME0 =  init_master(0,0x0, 0xc1000000, 0x0,
			0xc1010000, 0x0, (-1) * 0xc1000000, atributeToWrite, 0x10000);
	void* pMasterVME3 =  init_master(3,0x0, 0xc0000000, 0x0,
				0xc0010000, 0x0, (-1) * 0xc0000000, atributeToWrite, 0x10000);
	printf("System ready for work.\n");

	avme9630_mm_space0 = (struct avmeIO_memorymap *) pMasterVME0;

	printf("IP MEM ID: %c", avme9630_mm_space0->IP_A_ID.ASCII_I);
	printf("%c", avme9630_mm_space0->IP_A_ID.ASCII_P);
	printf("%c", avme9630_mm_space0->IP_A_ID.ASCII_A);
	printf("%c, Vendor ID: 0x%X, Model ID: 0x%X.\n",
			avme9630_mm_space0->IP_A_ID.ASCII_C,
			avme9630_mm_space0->IP_A_ID.ACROMAG_ID_CODE,
			avme9630_mm_space0->IP_A_ID.IP_MODEL_CODE);
	avme9630_mmap = (avme9630map_t *)m0;
	CIO32_print_id(&(avme9630_mmap->IP_B_ID));
	IP235_print_id(&(avme9630_mmap->IP_A_ID));
	sleep(2);
	avme9630_mm_space3 = (struct avmeIO_memorymap *) pMasterVME3;

	printf("IP MEM ID: %c", avme9630_mm_space3->IP_A_ID.ASCII_I);
	printf("%c", avme9630_mm_space3->IP_A_ID.ASCII_P);
	printf("%c", avme9630_mm_space3->IP_A_ID.ASCII_A);
	printf("%c, Vendor ID: 0x%X, Model ID: 0x%X.\n",
			avme9630_mm_space3->IP_A_ID.ASCII_C,
			avme9630_mm_space3->IP_A_ID.ACROMAG_ID_CODE,
			avme9630_mm_space3->IP_A_ID.IP_MODEL_CODE);
	// ========================

	/*
	 * Group 4.2: IP235 in slot A.
	 * Load a sine table into waveform memory for channel 0,
	 * program cycle-once-with-interrupt mode, then start conversions.
	 * The interrupt thread (tsi148_interrupts.c) can restart the cycle
	 * to provide continuous operation in blocks of 2048 samples.
	 */
	{
		const uint16_t n_samples = 2048;
		const double sine_hz = 1000.0; /* Change to requested frequency */
		const double interval_s = 1.0 / (sine_hz * (double)n_samples);
		const ip235_timer_cfg_t tcfg = IP235_ComputeTimer(interval_s);

		/* Program interval timer (IP235 only). */
		IP235_Write8_LSB(&avme9630_mmap->IP_A_IO, IP235_REG_TIMER_PRESCALER_BASE, tcfg.prescaler);
		IP235_Write16(&avme9630_mmap->IP_A_IO, IP235_REG_CONV_TIMER_BASE, tcfg.conv_timer);

		/* Load waveform memory for channel 0 (BTC, bipolar). */
		IP235_LoadSine(&avme9630_mmap->IP_A_IO, 0, 0x7FFF, n_samples);

		/* Configure carrier interrupt routing (IP-A Int0). */
		avme9630_mmap->AVME9630_regs.CBSR &= (uint8_t)~(1U << 3); /* GIE = 0 */
		avme9630_mmap->AVME9630_regs.ILR = 0x05;                /* VME IRQ level = 5 (IL2..0) */
		avme9630_mmap->AVME9630_regs.IP_ICR = 0x01;             /* clear IP-A Int0 pending */
		avme9630_mmap->AVME9630_regs.IP_IER |= 0x01;            /* enable IP-A Int0 */
		avme9630_mmap->AVME9630_regs.CBSR |= (1U << 3);         /* GIE = 1 */

		/* Configure IP235 for cycle-once then interrupt and start. */
		IP235_ConfigCycleOnceInterrupt(&avme9630_mmap->IP_A_IO, 0x55, 0);
		IP235_Start(&avme9630_mmap->IP_A_IO);
	}
	while (1) {
		// Wywo�anie waszych funkcji - powodzenia chopaki :)
	}

	return 0;
}
