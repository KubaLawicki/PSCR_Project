#pragma once

#include "cio32_regs.h"

void CIO32_WriteReg_c1(cio32_io_t *io_space, uint8_t reg, uint8_t val);
void CIO32_WriteReg_c2(cio32_io_t *io_space, uint8_t reg, uint8_t val);
uint8_t CIO32_ReadReg_c1(cio32_io_t *io_space, uint8_t reg);
uint8_t CIO32_ReadReg_c2(cio32_io_t *io_space, uint8_t reg);


