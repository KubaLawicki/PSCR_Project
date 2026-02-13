
#include "cio32.h"
#include "avme9630.h"

avme9630map_t *avme9630_mmap;

void CIO32_WriteReg_c1(cio32_io_t *io_space, uint8_t reg, uint8_t val)
{
	io_space->controller1_reg = reg;
	io_space->controller1_reg = val;
}

void CIO32_WriteReg_c2(cio32_io_t *io_space, uint8_t reg, uint8_t val)
{
	io_space->controller2_reg = reg;
	io_space->controller2_reg = val;
}

uint8_t CIO32_ReadReg_c1(cio32_io_t *io_space, uint8_t reg)
{
	io_space->controller1_reg = reg;
	return io_space->controller1_reg;
}

uint8_t CIO32_ReadReg_c2(cio32_io_t *io_space, uint8_t reg)
{
	io_space->controller2_reg = reg;
	return io_space->controller2_reg;
}

void CIO32_reset(cio32_io_t *io_space)
{
	CIO32_WriteReg_c1(io_space, CIO_MICR, 0x01);
}

void CIO32_init(cio32_io_t *io_space)
{
	CIO32_ReadReg_c1(io_space, CIO_MICR);
	CIO32_ReadReg_c1(io_space, CIO_MICR);

	CIO32_WriteReg_c1(io_space, CIO_MICR, 0x00);

	CIO32_ReadReg_c1(io_space, CIO_MICR);
	CIO32_ReadReg_c1(io_space, CIO_MICR);

	CIO32_WriteReg_c1(io_space, CIO_MICR, 0x01);

	CIO32_ReadReg_c1(io_space, CIO_MICR);

	CIO32_WriteReg_c1(io_space, CIO_MICR, 0x00);

	CIO32_ReadReg_c1(io_space, CIO_MICR);
	CIO32_ReadReg_c1(io_space, CIO_MICR);
}

void CIO32_set_config(cio32_io_t *io_space)
{

	CIO32_WriteReg_c1(io_space, CIO_MCCR, 0xC4); // enable port A, B , timer1

	// Port A config
	CIO32_WriteReg_c1(io_space, CIO_MS_A, 0x40); // input port

	// Port B config
	CIO32_WriteReg_c1(io_space, CIO_MS_B, 0x00);  // bit port
	CIO32_WriteReg_c1(io_space, CIO_DD_B, 0x00);  // A direction output
	CIO32_WriteReg_c1(io_space, CIO_DPP_B, 0x00); // polarity no
	CIO32_WriteReg_c1(io_space, CIO_SIO_B, 0x00); // nie open collector
	//	CIO32_WriteReg_c1(io_space, CIO_DPP_B, 0xFF); //odwrocona polaryzacja

	// Timer1 config
	CIO32_WriteReg_c1(io_space, CIO_CT1_MODE, 0xC5); // continuous cycle, external output, square wave output
	CIO32_WriteReg_c1(io_space, CIO_CSR_CT1, 0xC6);	 // interrupt enable

	// ustawienie czestotliwosci sygnalu prostokatnego 4096Hz
	CIO32_WriteReg_c1(io_space, CIO_CT1_TC_MSB, 0x00); // MSB
	CIO32_WriteReg_c1(io_space, CIO_CT1_TC_LSB, 0xF5); // LSB

	// avme9630_mmap->AVME9630_regs.ILR = 0x02; //generowanie przerwania na poziomie 2 na magistrali VMEbus
}

void CIO32_print_id(cio32_id_t *id_space)
{
	char id[3];
	id[0] = id_space->ascii_i;
	id[1] = id_space->ascii_p;
	id[2] = id_space->ascii_a;
	id[3] = id_space->ascii_c;

	printf("CIO32 space id: %s\n", id);
}
