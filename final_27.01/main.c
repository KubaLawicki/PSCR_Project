#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "master_test.h"
//#include "tsi148_interrupts.h"
volatile Tsi148_CRG_t* base;
int main(void) {
//	uint8_t* zmienna;
	if (Tsi148_Init() != 0) {
		return -1; // Błąd, wychodzimy
	}
//	if (Tsi148_Interrupt_Init() != 0) {
//		return -1; // Błąd, wychodzimy
//	}
	uint32_t atributeToWrite = (ADMODE_A16 | PGM | SUP | DBW_16 | TM_SCT | eSSTM_160 | PFS_16 | MRPFD_BIT | EN_BIT);
	void* pMasterVME = init_master( 0x0, 0xc1000000, 0x0, 0xc1010000, 0x0, (-1)*0xc1000000, atributeToWrite, 0x10000);
	printf("System ready for work.\n");
	// Wywołanie waszych funkcji - powodzenia chopaki :)
	printf("Wskaznik: 0x%X \n", (uint8_t *)pMasterVME);

	






//	show_ipac((uint8_t *)pMasterVME);

//	numer kanalu i parametry, mamy odczytac np 8 kanalow master


//	zmienna = (uint8_t *)pMasterVME;
//	zmienna += 129;
//	while(zmienna <= 135){
//		char zmienna12= *zmienna;
//		printf("Zmienna: %c \n", zmienna12);
//		zmienna += 2;
//	}

//	zmienna12= *zmienna;
//	printf("Zmienna: %c \n", zmienna12);
//	zmienna += 2;
//	zmienna12= *(char*)zmienna;
//	printf("Zmienna: %c \n", zmienna12);
//	zmienna += 2;
//	zmienna12= *(char*)zmienna;
//	printf("Zmienna: %c \n", zmienna12);

	while (1) {
		// Wywołanie waszych funkcji - powodzenia chopaki :)

	}
	return 0;
}
