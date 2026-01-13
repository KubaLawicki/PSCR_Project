// main.c
#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
volatile Tsi148_CRG_t* base;
int main(void) {
	if (Tsi148_Init() != 0) {
		return -1; // B³¹d, wychodzimy
	}
	if (Tsi148_Interrupt_Init() != 0) {
		return -1; // B³¹d, wychodzimy
	}
	printf("System ready for work.\n");

	// Wywo³anie waszych funkcji - powodzenia chopaki :)


	while (1) {
		// Wywo³anie waszych funkcji - powodzenia chopaki :)
	}
	return 0;
}
