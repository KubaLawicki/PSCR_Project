#pragma once
#include <stdint.h>
#include "tsi148_regs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Wypisuje Vendor ID i Device ID z rejestru DEVI_VENI */
void Tsi148_print_VENI_DEVI(volatile Tsi148_CRG_t* base);

#ifdef __cplusplus
}
#endif
