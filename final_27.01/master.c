#include "master_test.h"
#include "tsi148_pci.h"


extern volatile Tsi148_CRG_t* base;

uint32_t swap32(uint32_t val) {
	return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
			| ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000));
}

int fun1(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTSAU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTSAL=swap32(valueToWriteLower);
	return 0;
}

int fun2(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTEAU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTEAL=swap32(valueToWriteLower);
	return 0;
}

int fun3(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTOFU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTOFL=swap32(valueToWriteLower);
	return 0;
}

int fun4(int outbound_addr, uint32_t start_addr_to_write_upper){
	base->lcsr.OT[outbound_addr].OTAT=swap32(start_addr_to_write_upper);
	return 0;
}
// slowo bitowe attributeToWrite musi byc zlozone przed przekazaniem do tej funkcji
void* init_master(uint32_t startUpper,uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteMaster){
	    fun1(0,startUpper,startLower);
	    fun2(0,stopUpper,stopLower);
	    fun3(0,transaltionUpper,translationLower);
	    fun4(0,atributeToWrite);
	    switch (which_master){
	    case 0:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 1:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 2:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 3:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 4:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 5:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 6:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    case 7:
	    	uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    	break;
	    }
	    uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    printf("phys_addr: %X \n", phys_addr);
	    void* pMasterVME = mmap_device_memory(NULL, lenToWriteMaster, PROT_READ | PROT_WRITE, 0, phys_addr);
	    return pMasterVME;
}


void* show_ipac(pMasterVME){
	uint8_t* zmienna;
	zmienna = (uint8_t *)pMasterVME;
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



