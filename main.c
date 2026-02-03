/*
 * main.c - PSCR Project Main Entry Point
 *
 * Group 4.2: IP235 continuous sine wave generation with interrupt mode.
 */

#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
#include "cio32.h"
#include "ip235.h"
#include "avme9630.h"

#ifdef __QNXNTO__
#include <sys/mman.h>
#endif

volatile Tsi148_CRG_t *base;

int main(void)
{
	ip235_timer_cfg_t timer_cfg;
	const double sine_freq_hz = 1000.0;  /* Desired sine wave frequency */
	const uint16_t n_samples = 2048;     /* Number of samples per cycle */
	const uint16_t amplitude = 0x7FFF;   /* Full scale amplitude */
	const uint8_t int_vector = 0x55;     /* Interrupt vector for IP235 */

	/* Initialize TSI148 PCI-to-VME bridge */
	if (Tsi148_Init() != 0) {
		printf("ERROR: Tsi148_Init failed\n");
		return -1;
	}

	/* Initialize interrupt handling */
	if (Tsi148_Interrupt_Init() != 0) {
		printf("ERROR: Tsi148_Interrupt_Init failed\n");
		return -1;
	}

	printf("System ready for work.\n");

	/* ========================================================================
	 * Configure TSI148 outbound window for VME A16 access
	 * (Temporary config until Group 3 provides proper window setup)
	 * ======================================================================== */
	base->lcsr.OT[0].OTSAL = 0x000000C1;
	base->lcsr.OT[0].OTSAU = 0x0;
	base->lcsr.OT[0].OTEAL = 0x000001C1;
	base->lcsr.OT[0].OTEAU = 0x0;
	base->lcsr.OT[0].OTOFL = ((-1) * 0x000000C1);
	base->lcsr.OT[0].OTOFU = 0x0;
	base->lcsr.OT[0].OTAT = 0x00000080;

#ifdef __QNXNTO__
	/* Map AVME9630 carrier board memory */
	uint8_t *m0 = (uint8_t *)mmap_device_memory(NULL, 0x10000,
	                                            PROT_READ | PROT_WRITE | PROT_NOCACHE,
	                                            0, 0x0C1000000);
	if (m0 == MAP_FAILED) {
		printf("ERROR: mmap_device_memory failed\n");
		return -1;
	}
	printf("AVME9630 mapped at: %p\n", (void *)m0);
	avme9630_mmap = (avme9630map_t *)m0;
#else
	printf("WARNING: Not running on QNX - hardware access disabled\n");
	return 0;
#endif

	/* ========================================================================
	 * Print ID information for both IP modules
	 * ======================================================================== */
	printf("\n--- IP-A (IP235 D/A Converter) ---\n");
	ip235_print_id(&avme9630_mmap->IP_A_ID);

	printf("\n--- IP-B (CIO32 Parallel I/O) ---\n");
	CIO32_print_id(&avme9630_mmap->IP_B_ID);

	/* ========================================================================
	 * Group 4.2: IP235 Sine Wave Generation
	 *
	 * Requirements:
	 * - Continuous mode generating sine wave at specified frequency
	 * - Generate interrupt after each cycle (2048 samples)
	 * ======================================================================== */
	printf("\n--- IP235 Configuration ---\n");

	/* Step 1: Compute timer settings for desired frequency */
	timer_cfg = ip235_compute_timer(sine_freq_hz, n_samples);
	printf("Timer config for %.1f Hz sine:\n", sine_freq_hz);
	printf("  Prescaler:     %d\n", timer_cfg.prescaler);
	printf("  Conv Timer:    %d\n", timer_cfg.conv_timer);
	printf("  Sample interval: %.6f us\n", timer_cfg.actual_interval_s * 1e6);
	printf("  Actual freq:   %.2f Hz\n", timer_cfg.actual_freq_hz);

	/* Step 2: Reset IP235 to a known state before programming */
	ip235_reset(&avme9630_mmap->IP_A_IO);

	/* Step 3: Program the timer registers */
	ip235_write8((volatile uint8_t *)&avme9630_mmap->IP_A_IO,
	             IP235_REG_TIMER_PRESCALER, timer_cfg.prescaler);
	ip235_write16((volatile uint8_t *)&avme9630_mmap->IP_A_IO,
	              IP235_REG_CONV_TIMER, timer_cfg.conv_timer);

	/* Step 4: Load sine wave into waveform memory (channel 0) */
	if (ip235_load_sine(&avme9630_mmap->IP_A_IO, 0, amplitude, n_samples) != 0) {
		printf("ERROR: Failed to load sine wave\n");
		return -1;
	}

	/* Step 5: Configure AVME9630 carrier interrupt routing */
	printf("\n--- Carrier Interrupt Configuration ---\n");

	/* Disable global interrupts while configuring */
	avme9630_mmap->AVME9630_regs.CBSR &= ~AVME9630_CBSR_GIE;

	/* Set VME IRQ level for IP-A Int0 (bits 2-0 of ILR) */
	avme9630_mmap->AVME9630_regs.ILR = 0x05;  /* VME IRQ level 5 */
	printf("VME IRQ level set to 5\n");

	/* Clear any pending IP-A Int0 */
	avme9630_mmap->AVME9630_regs.IP_ICR = AVME9630_IP_A_INT0;

	/* Enable IP-A Int0 */
	avme9630_mmap->AVME9630_regs.IP_IER |= AVME9630_IP_A_INT0;
	printf("IP-A Int0 enabled\n");

	/* Enable global interrupts */
	avme9630_mmap->AVME9630_regs.CBSR |= AVME9630_CBSR_GIE;
	printf("Global interrupt enable set\n");

	/* Step 6: Start IP235 in cycle-once-with-interrupt mode */
	printf("\n--- Starting IP235 ---\n");
	if (ip235_start_cycle_once_interrupt(&avme9630_mmap->IP_A_IO, int_vector) != 0) {
		printf("ERROR: Failed to start IP235\n");
		return -1;
	}

	printf("\nIP235 is now generating a %.1f Hz sine wave on channel 0.\n",
	       timer_cfg.actual_freq_hz);
	printf("Interrupt vector 0x%02X will be generated after each 2048-sample cycle.\n",
	       int_vector);
	printf("The interrupt handler should call ip235_start_cycle_once_interrupt()\n");
	printf("again to continue for pseudo-continuous operation.\n");

	/* Main loop would go here - for now just exit */
	/* In a real application, the interrupt handler restarts the cycle */

	return 0;
}
