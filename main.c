// main.c
#include "tsi148_pci.h"
#include <stdio.h>
#include "test_1.h"
#include "tsi148_interrupts.h"
#include "master_test.h"
#include "slave.h"
#include "ip235.h"
#include "avme9630.h"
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

	// sprawdzenie rejestru/adresu Slave
//	void* pSlaveVME0 =  init_slave(0,0x0, 0xc1000000, 0x0,
//			0xc1010000, 0x0, (-1) * 0xc1000000, atributeToWrite, 0x10000);
//	void* pSlaveVME3 =  init_slave(3,0x0, 0xc0000000, 0x0,
//				0xc0010000, 0x0, (-1) * 0xc0000000, atributeToWrite, 0x10000);
//	printf("System ready for work.\n");

	avme9630_mm_space0 = (struct avmeIO_memorymap *) pMasterVME0;

	printf("IP MEM ID: %c", avme9630_mm_space0->IP_A_ID.ASCII_I);
	printf("%c", avme9630_mm_space0->IP_A_ID.ASCII_P);
	printf("%c", avme9630_mm_space0->IP_A_ID.ASCII_A);
	printf("%c, Vendor ID: 0x%X, Model ID: 0x%X.\n",
			avme9630_mm_space0->IP_A_ID.ASCII_C,
			avme9630_mm_space0->IP_A_ID.ACROMAG_ID_CODE,
			avme9630_mm_space0->IP_A_ID.IP_MODEL_CODE);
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


	while (1) {
		// Wywo�anie waszych funkcji - powodzenia chopaki :)
	}

	return 0;
}
