// tsi148_pci.h
#pragma once
#include <stdint.h>
#include "tsi148_regs.h"

#ifdef __cplusplus
extern "C" {
#endif

    /* G��wna inicjalizacja: mapuje pami��, sprawdza ID. Zwraca 0 jak OK. */
	/******************************************************************************/
	/* int Tsi148_Init(void);                                                     */
	/* Opis: G��wna funkcja inicjalizuj�ca sterownik. Wyszukuje urz�dzenie,       */
	/* mapuje pami�� i weryfikuje poprawno�� Vendor ID (0x10E3).            	  */
	/* Parametry wej�ciowe:                                                       */
	/* - brak;                                                                    */
	/* Parametry wyj�ciowe:                                                       */
	/* - brak;                                                                    */
	/* Warto�� zwracana:                                                          */
	/* - int � 0 w przypadku poprawnej inicjalizacji, -1 w przypadku b��du.       */
	/******************************************************************************/
    extern uint8_t IRQLine;
	int Tsi148_Init(void);
	int Tsi148_extract_INTL(uint32_t mxla_mngn_intp_intl, uint8_t* irq_line);
    /* Zwraca wska�nik do rejestr�w (u�yj tego w main po udanym Init) */
    /******************************************************************************/
    /* volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);                      */
    /* Opis: Pobiera wska�nik do zmapowanej pami�ci rejestr�w (CRG). Je�li        */
    /* mapowanie jeszcze nie nast�pi�o, funkcja wyszukuje urz�dzenie na     	  */
    /* magistrali PCI, odczytuje BAR0 i wykonuje mmap_device_memory.        	  */
    /* Parametry wej�ciowe:                                                       */
    /* - brak;                                                                    */
    /* Parametry wyj�ciowe:                                                       */
    /* - brak;                                                                    */
    /* Warto�� zwracana:                                                          */
    /* - volatile Tsi148_CRG_t* � wska�nik do struktury rejestr�w (wirtualny)     */
    /* lub NULL w przypadku b��du.                     							  */
    /******************************************************************************/
    volatile Tsi148_CRG_t* Tsi148_get_Base_Address(void);

#ifdef __cplusplus
}
#endif
