
#include "cio32.h"
#include "avme9630.h"

avme9630map_t *avme9630_mmap;

void CIO32_WriteReg_c1(cio32_io_t * io_space, uint8_t reg, uint8_t val){
	io_space->controller1_reg = reg;
	io_space->controller1_reg = val;
}

void CIO32_WriteReg_c2(cio32_io_t * io_space, uint8_t reg, uint8_t val){
	io_space->controller2_reg = reg;
	io_space->controller2_reg = val;
}

uint8_t CIO32_ReadReg_c1(cio32_io_t * io_space, uint8_t reg){
	io_space->controller1_reg = reg;
	return io_space->controller1_reg;
}

uint8_t CIO32_ReadReg_c2(cio32_io_t * io_space, uint8_t reg){
	io_space->controller2_reg = reg;
	return io_space->controller2_reg;
}

void CIO32_reset(cio32_io_t * io_space){
	CIO32_WriteReg_c1(io_space, CIO_MICR, 0x01);
}

void CIO32_init(cio32_io_t * io_space){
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

void CIO32_set_config(cio32_io_t * io_space){
	CIO32_WriteReg_c1(io_space, CIO_MCCR, 0xC4); //enable port A, B , timer1
	printf("MCCR: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_MCCR));
	CIO32_WriteReg_c1(io_space, CIO_MS_A, 0x00); //port A output mode
	printf("CIO_MS_A: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_MS_A));

	CIO32_WriteReg_c1(io_space, CIO_DD_A, 0x00); //A direction output
	printf("CIO_DD_A: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_DD_A));

	CIO32_WriteReg_c1(io_space, CIO_DPP_A, 0x00); //polarity no
	printf("CIO_DPP_A: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_DPP_A));

	CIO32_WriteReg_c1(io_space, CIO_SIO_A, 0x00); //nie open collector xd
	printf("CIO_SIO_A: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_SIO_A));

	CIO32_WriteReg_c1(io_space, CIO_PORTA_DATA_IND, 0xFF);
	printf("CIO_PORTA_DATA_IND: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_PORTA_DATA_IND));
	CIO32_WriteReg_c1(io_space, CIO_PORTA_DATA_IND, 0x00);
	printf("CIO_PORTA_DATA_IND: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_PORTA_DATA_IND));
	CIO32_WriteReg_c1(io_space, CIO_PORTA_DATA_IND, 0xFF);
	printf("CIO_PORTA_DATA_IND: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_PORTA_DATA_IND));
	CIO32_WriteReg_c1(io_space, CIO_PORTA_DATA_IND, 0x00);
	printf("CIO_PORTA_DATA_IND: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_PORTA_DATA_IND));
//	CIO32_WriteReg_c1(io_space, CIO_DPP_A, 0xFF); //1111 1111 odwrocony

	//Port B config
	CIO32_WriteReg_c1(io_space, CIO_MS_B, 0x00); //0100 0000 we
	CIO32_WriteReg_c1(io_space, CIO_DD_B, 0x00); //A direction output
	printf("CIO_DD_B: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_DD_B));

	CIO32_WriteReg_c1(io_space, CIO_DPP_B, 0x00); //polarity no
	printf("CIO_DPP_B: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_DPP_B));

	CIO32_WriteReg_c1(io_space, CIO_SIO_B, 0x00); //nie open collector xd
	printf("CIO_SIO_B: 0x%X\n", CIO32_ReadReg_c1(io_space, CIO_SIO_B));
	//Timer1 config
	CIO32_WriteReg_c1(io_space, CIO_CT1_MODE, 0xC5); //1100 0010
	CIO32_WriteReg_c1(io_space, CIO_CSR_CT1, 0xC6); //1100 0110
	//4096Hz
	CIO32_WriteReg_c1(io_space, CIO_CT1_TC_MSB, 0x00); //MSB
	CIO32_WriteReg_c1(io_space, CIO_CT1_TC_LSB, 0xF5); //LSB

	//avme9630_mmap->AVME9630_regs.ILR = 0x02; //obsluga przerwan

}



void CIO32_print_id(cio32_id_t * id_space){
	char id[3];
	id[0] = id_space->ascii_i;
	id[1] = id_space->ascii_p;
	id[2] = id_space->ascii_a;
	id[3] = id_space->ascii_c;

	printf("CIO32 space id: %s\n", id);

}

