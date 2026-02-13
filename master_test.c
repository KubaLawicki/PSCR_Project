#include "master_test.h"
#include "tsi148_pci.h"


extern volatile Tsi148_CRG_t* base;

uint32_t swap32_master(uint32_t val) {
	return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
			| ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000));
}

// Ustawia adres startowy dla kanału Master
int set_start_addr_master(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTSAU= swap32_master(start_addr_to_write_upper);
	base->lcsr.OT[outbound_addr].OTSAL=swap32_master(start_addr_to_write_lower);
	return 0;
}

// Ustawia adres końcowy dla kanału Master
int set_end_addr_master(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTEAU= swap32_master(start_addr_to_write_upper);
	base->lcsr.OT[outbound_addr].OTEAL=swap32_master(start_addr_to_write_lower);
	return 0;
}

// Ustawia offset translacji adresu
int set_offset_translation_master(int outbound_addr, uint32_t start_addr_to_write_upper, uint32_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTOFU= swap32_master(start_addr_to_write_upper);
	base->lcsr.OT[outbound_addr].OTOFL=swap32_master(start_addr_to_write_lower);
	return 0;
}

// Ustawia atrybuty translacji
int set_translation_attr_master(int outbound_addr, uint32_t start_addr_to_write_upper){
	base->lcsr.OT[outbound_addr].OTAT=swap32_master(start_addr_to_write_upper);
	return 0;
}

// Kompletna inicjalizacja kanału Master VME
void* init_master(int whichMasterToWrite,uint32_t startUpper, uint32_t startLower,uint32_t stopUpper,uint32_t stopLower,uint32_t transaltionUpper,uint32_t translationLower,uint32_t atributeToWrite, size_t lenToWriteMaster){

		if (!(whichMasterToWrite<8 &&whichMasterToWrite>=0)){
			printf("Wrong master line, need to  be between 0-7");
			return NULL;
		}
		set_start_addr_master(whichMasterToWrite,startUpper,startLower);
		set_end_addr_master(whichMasterToWrite,stopUpper,stopLower);
		set_offset_translation_master(whichMasterToWrite,transaltionUpper,translationLower);
		set_translation_attr_master(whichMasterToWrite,atributeToWrite);
	    uint64_t phys_addr = (uint64_t)((startLower<<0)|(startUpper<<31));
	    printf("phys_addr: %X \n", phys_addr);
	    void* pMasterVME = mmap_device_memory(NULL, lenToWriteMaster, PROT_READ | PROT_WRITE, 0, phys_addr);
	    return pMasterVME;
}




