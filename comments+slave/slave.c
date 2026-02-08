#include "slave_test.h"
#include "tsi148_pci.h"


extern volatile Tsi148_CRG_t* base;

// Zamienia kolejność bajtów w 32-bitowym słowie
uint32_t swap32(uint32_t val) {
	return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
			| ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000));
}

// Ustawia adres startowy dla kanału Slave
int set_start_addr(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru inbound jako parametr
	base->lcsr.IT[inbound_addr].ITSAU= swap32(start_addr_to_write_upper);
	base->lcsr.IT[inbound_addr].ITSAL=swap32(start_addr_to_write_lower);
	return 0;
}

// Ustawia adres końcowy dla kanału Slave
int set_end_addr(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru inbound jako parametr
	base->lcsr.IT[inbound_addr].ITEAU= swap32(start_addr_to_write_upper);
	base->lcsr.IT[inbound_addr].ITEAL=swap32(start_addr_to_write_lower);
	return 0;
}

// Ustawia offset translacji adresu
int set_offset_translation(int inbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru inbound jako parametr
	base->lcsr.IT[inbound_addr].ITOFU= swap32(start_addr_to_write_upper);
	base->lcsr.IT[inbound_addr].ITOFL=swap32(start_addr_to_write_lower);
	return 0;
}

// Ustawia atrybuty translacji
int set_translation_attr(int inbound_addr, uint32_t start_addr_to_write_upper){
	base->lcsr.IT[inbound_addr].ITAT=swap32(start_addr_to_write_upper);
	return 0;
}

// Kompletna inicjalizacja kanału Slave VME
void* init_slave(int whichSlaveToWrite,uint32_t startUpper, uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteSlave){

		if (!(whichSlaveToWrite<8 &&whichSlaveToWrite>=0)){
			printf("Wrong slave line, need to  be between 0-7");
			return NULL;
		}
		set_start_addr(whichSlaveToWrite,startUpper,startLower);
	    set_end_addr(whichSlaveToWrite,stopUpper,stopLower);
	    set_offset_translation(whichSlaveToWrite,transaltionUpper,translationLower);
	    set_translation_attr(whichSlaveToWrite,atributeToWrite);
	    uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    printf("phys_addr: %X \n", phys_addr);
	    void* pSlaveVME = mmap_device_memory(NULL, lenToWriteSlave, PROT_READ | PROT_WRITE, 0, phys_addr);
	    return pSlaveVME;
}


void* show_ipac(pSlaveVME){
	uint8_t* zmienna;
	char zmienna12= *zmienna;
	zmienna = (uint8_t *)pSlaveVME;
	zmienna += 129;
	zmienna12= *zmienna;
	printf("Zmienna: %c \n", zmienna12);
	zmienna += 2;
	zmienna12= *(char*)zmienna;
	printf("Zmienna: %c \n", zmienna12);
	zmienna += 2;
	zmienna12= *(char*)zmienna;
	printf("Zmienna: %c \n", zmienna12);
}




