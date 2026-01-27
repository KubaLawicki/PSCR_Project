// main.c
#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
#include "cio32.h"
#include "ip235.h"
#include "avme9630.h"

volatile Tsi148_CRG_t *base;
int main(void)
{
	if (Tsi148_Init() != 0)
	{
		return -1; // B��d, wychodzimy
	}
	if (Tsi148_Interrupt_Init() != 0)
	{
		return -1; // B��d, wychodzimy
	}
	printf("System ready for work.\n");

	// Wywo�anie waszych funkcji - powodzenia chopaki :)

	//**************** ponizsze konfiguracje sa po to zeby przetestowac AVME9630 i karty rozszerzen poki 3 grupa nie zrobi swojej czesi */
	base->lcsr.OT[0].OTSAL = 0x000000C1;
	base->lcsr.OT[0].OTSAU = 0x0;
	base->lcsr.OT[0].OTEAL = 0x000001C1;
	base->lcsr.OT[0].OTEAU = 0x0;
	base->lcsr.OT[0].OTOFL = ((-1) * 0x000000C1);
	base->lcsr.OT[0].OTOFU = 0x0;
	base->lcsr.OT[0].OTAT = 0x00000080;

	uint8_t *m0 = (uint8_t *)mmap_device_memory(NULL, 0x10000, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, 0x0C1000000);
	printf("master0: 0x%X\n", m0);

	avme9630_mmap = (avme9630map_t *)m0;
	CIO32_print_id(&(avme9630_mmap->IP_B_ID));
	IP235_print_id(&(avme9630_mmap->IP_A_ID));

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

	// printf("IPa: %d, avme: %d, io: %d, id: %d\n", sizeof(avme9630_mmap->temp), sizeof(avme9630_mmap->AVME9630_regs), sizeof(avme9630_mmap->IP_B_IO), sizeof(avme9630_mmap->IP_B_ID));

	// while (1) {
	//  Wywo�anie waszych funkcji - powodzenia chopaki :)
	//}
	return 0;
}
