// test_1.c
#include "test_1.h"
#include <stdio.h>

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
void Tsi148_print_VENI_DEVI(volatile Tsi148_CRG_t* base)
{
    if (!base) {
        printf("TSI148 INFO: base == NULL, cannot read DEVI_VENI\n");
        return;
    }

    /* Odczyt rejestru DEVI_VENI (32 bity) */
    uint32_t reg = base->pcfs.DEVI_VENI;

    /* Ni¿sze 16 bitów = VENI, wy¿sze 16 bitów = DEVI */
    uint16_t veni = reg & 0xFFFF;
    uint16_t devi = (reg >> 16) & 0xFFFF;

    printf("=== TSI148 IDENTIFICATION ===\n");
    printf("DEVI_VENI register: 0x%08X\n", reg);
    printf("Vendor ID (VENI): 0x%04X\n", veni);
    printf("Device ID (DEVI): 0x%04X\n", devi);
    printf("==============================\n");
}
