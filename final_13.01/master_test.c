#include "master_test.h"
#include "tsi148_pci.h"


extern volatile Tsi148_CRG_t* base;

uint32_t swap32(uint32_t val) {
	return (((val >> 24) & 0x000000FF) | ((val >> 8) & 0x0000FF00)
			| ((val << 8) & 0x00FF0000) | ((val << 24) & 0xFF000000));
}

// wpisanie wartosci do rejestrow (pierwsze dwie korpki z opisu fun1 i fun2)
int fun1(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTSAU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTSAL=swap32(valueToWriteLower);
}

int fun2(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTEAU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTEAL=swap32(valueToWriteLower);

}

// kropka nr 3
int fun3(int outbound_addr, uint32_t start_addr_to_write_upper, uint16_t start_addr_to_write_lower){ // do konkretnego rejestru outbound jako parametr
	base->lcsr.OT[outbound_addr].OTOFU= swap32(start_addr_to_write_upper);
	uint32_t valueToWriteLower = (start_addr_to_write_lower<<16);
	base->lcsr.OT[outbound_addr].OTOFL=swap32(valueToWriteLower);
}

// kropka nr 4
int fun4(int outbound_addr, uint32_t start_addr_to_write_upper){
	base->lcsr.OT[outbound_addr].OTAT=swap32(start_addr_to_write_upper);
}


// adres startowy dla a16
// na mastera adres wirtualny
// bigendian, kiedy odczytujemy lub wpisujemy nazwe rejsetra to zastosowac finckje to big endianu

/* Pytania:
 *
 */

