#pragma once
#include <stdint.h>
#include "tsi148_regs.h"


#ifdef __cplusplus
extern "C" {
#endif

	/* 1) Zwraca adres podstawy mapy rejestrowej (CRG). */
	volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);

	/* 2) Czyta bazę (BAR0) i linię przerwań (INTL) z PCI config space.
	   Zwraca 0 przy sukcesie, <0 przy błędzie. */
	int Tsi148_read_BaseAddr_and_Irq(uint64_t* bar0_phys, uint8_t* irq_line);

	void Tsi148_PCI_Device_Test(void);
#ifdef __cplusplus
}
#endif

