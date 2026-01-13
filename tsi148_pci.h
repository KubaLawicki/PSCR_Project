// tsi148_pci.h
#pragma once
#include <stdint.h>
#include "tsi148_regs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern uint8_t IRQLine ;
    /* G³ówna inicjalizacja: mapuje pamiêæ, sprawdza ID. Zwraca 0 jak OK. */
	/******************************************************************************/
	/* int Tsi148_Init(void);                                                     */
	/* Opis: G³ówna funkcja inicjalizuj¹ca sterownik. Wyszukuje urz¹dzenie,       */
	/* mapuje pamiêæ i weryfikuje poprawnoœæ Vendor ID (0x10E3).            	  */
	/* Parametry wejœciowe:                                                       */
	/* - brak;                                                                    */
	/* Parametry wyjœciowe:                                                       */
	/* - brak;                                                                    */
	/* Wartoœæ zwracana:                                                          */
	/* - int – 0 w przypadku poprawnej inicjalizacji, -1 w przypadku b³êdu.       */
	/******************************************************************************/
    int Tsi148_Init(void);
    int Tsi148_extract_INTL(uint32_t mxla_mngn_intp_intl, uint8_t* irq_line);
    /* Zwraca wskaŸnik do rejestrów (u¿yj tego w main po udanym Init) */
    /******************************************************************************/
    /* volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);                      */
    /* Opis: Pobiera wskaŸnik do zmapowanej pamiêci rejestrów (CRG). Jeœli        */
    /* mapowanie jeszcze nie nast¹pi³o, funkcja wyszukuje urz¹dzenie na     	  */
    /* magistrali PCI, odczytuje BAR0 i wykonuje mmap_device_memory.        	  */
    /* Parametry wejœciowe:                                                       */
    /* - brak;                                                                    */
    /* Parametry wyjœciowe:                                                       */
    /* - brak;                                                                    */
    /* Wartoœæ zwracana:                                                          */
    /* - volatile Tsi148_CRG_t* – wskaŸnik do struktury rejestrów (wirtualny)     */
    /* lub NULL w przypadku b³êdu.                     							  */
    /******************************************************************************/
    volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);

#ifdef __cplusplus
}
#endif
