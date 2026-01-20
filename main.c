// main.c
#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
#include "cio32.h"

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

	// printf("IPa: %d, avme: %d, io: %d, id: %d\n", sizeof(avme9630_mmap->temp), sizeof(avme9630_mmap->AVME9630_regs), sizeof(avme9630_mmap->IP_B_IO), sizeof(avme9630_mmap->IP_B_ID));

	// while (1) {
	//  Wywo�anie waszych funkcji - powodzenia chopaki :)
	//}
	return 0;
}
