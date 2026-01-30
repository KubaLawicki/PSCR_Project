
#ifndef _CIO32_H
#define _CIO32_H

#include "cio32_regs.h"
#include "avme9630.h"
#include <stdio.h>


void CIO32_WriteReg_c1(cio32_io_t *io_space, uint8_t reg, uint8_t val);
void CIO32_WriteReg_c2(cio32_io_t *io_space, uint8_t reg, uint8_t val);
uint8_t CIO32_ReadReg_c1(cio32_io_t *io_space, uint8_t reg);
uint8_t CIO32_ReadReg_c2(cio32_io_t *io_space, uint8_t reg);
void CIO32_reset(cio32_io_t * io_space);
void CIO32_init(cio32_io_t * io_space);
void CIO32_set_config(cio32_io_t * io_space);
void CIO32_print_id(cio32_id_t * id_space);

#endif
