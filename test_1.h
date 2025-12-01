#pragma once
#include <stdint.h>
#include "tsi148_regs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Wypisuje Vendor ID i Device ID z rejestru DEVI_VENI */
/******************************************************************************/
/* void Tsi148_print_VENI_DEVI(volatile Tsi148_CRG_t*);                       */
/* Opis: Funkcja diagnostyczna. Odczytuje rejestr identyfikacyjny (offset 0)  */
/* i wypisuje na konsolê Vendor ID oraz Device ID mostka TSI148.        	  */
/* Parametry wejœciowe:                                                       */
/* - volatile Tsi148_CRG_t* base – wskaŸnik do bazy rejestrów urz¹dzenia;     */
/* Parametry wyjœciowe:                                                       */
/* - brak (wynik wypisywany na standardowe wyjœcie);                          */
/* Wartoœæ zwracana:                                                          */
/* - void;                                                                    */
/******************************************************************************/
void Tsi148_print_VENI_DEVI(volatile Tsi148_CRG_t* base);

#ifdef __cplusplus
}
#endif
