#ifndef _CIO32_REGS_H
#define _CIO32_REGS_H

#include <stdint.h>

// Main Control Registers
#define CIO_MICR 0x00	// Master Interrupt Control Register ***RESET HERE***
#define CIO_MCCR 0x01	// Master Configuration Control Register
#define CIO_IVR_A 0x02	// Port A Interrupt Vector Register
#define CIO_IVR_B 0x03	// Port B Interrupt Vector Register
#define CIO_IVR_CT 0x04 // Counter/Timer Interrupt Vector Register
#define CIO_DPP_C 0x05	// Port C Data Path Polarity
#define CIO_DD_C 0x06	// Port C Data Direction
#define CIO_SIO_C 0x07	// Port C Special I/O Control

// Most often accessed registers
#define CIO_CSR_A 0x08	 // Port A Command and Status Register
#define CIO_CSR_B 0x09	 // Port B Command and Status Register
#define CIO_CSR_CT1 0x0A // Counter/Timer 1 Command and Status
#define CIO_CSR_CT2 0x0B // Counter/Timer 2 Command and Status
#define CIO_CSR_CT3 0x0C // Counter/Timer 3 Command and Status

//***accessed directly***
#define CIO_PORTA_DATA_IND 0x0D // Port A Data (Indirect)
#define CIO_PORTB_DATA_IND 0x0E // Port B Data (Indirect)
#define CIO_PORTC_DATA_IND 0x0F // Port C Data (Indirect)

// Port A Specification Registers
#define CIO_MS_A 0x20  // Port A Mode Specification (Bit port vs Handshake)
#define CIO_HS_A 0x21  // Port A Handshake Specification
#define CIO_DPP_A 0x22 // Port A Data Path Polarity (1 = Odwrocona logika)
#define CIO_DD_A 0x23  // Port A Data Direction (0 = Output, 1 = Input)
#define CIO_SIO_A 0x24 // Port A Special I/O Control
#define CIO_PP_A 0x25  // Port A Pattern Polarity
#define CIO_PT_A 0x26  // Port A Pattern Transition
#define CIO_PM_A 0x27  // Port A Pattern Mask

// Port B Specification Registers
#define CIO_MS_B 0x28  // Port B Mode Specification
#define CIO_HS_B 0x29  // Port B Handshake Specification
#define CIO_DPP_B 0x2A // Port B Data Path Polarity
#define CIO_DD_B 0x2B  // Port B Data Direction
#define CIO_SIO_B 0x2C // Port B Special I/O Control
#define CIO_PP_B 0x2D  // Port B Pattern Polarity
#define CIO_PT_B 0x2E  // Port B Pattern Transition
#define CIO_PM_B 0x2F  // Port B Pattern Mask

// Counter/Timer Related Registers
#define CIO_CT1_CUR_MSB 0x10 // C/T 1 Current Count (Read only) - High Byte
#define CIO_CT1_CUR_LSB 0x11 // C/T 1 Current Count (Read only) - Low Byte
#define CIO_CT2_CUR_MSB 0x12 // C/T 2 Current Count
#define CIO_CT2_CUR_LSB 0x13 // C/T 2 Current Count
#define CIO_CT3_CUR_MSB 0x14 // C/T 3 Current Count
#define CIO_CT3_CUR_LSB 0x15 // C/T 3 Current Count

#define CIO_CT1_TC_MSB 0x16 // C/T 1 Time Constant - High Byte
#define CIO_CT1_TC_LSB 0x17 // C/T 1 Time Constant - Low Byte
#define CIO_CT2_TC_MSB 0x18 // C/T 2 Time Constant
#define CIO_CT2_TC_LSB 0x19 // C/T 2 Time Constant
#define CIO_CT3_TC_MSB 0x1A // C/T 3 Time Constant
#define CIO_CT3_TC_LSB 0x1B // C/T 3 Time Constant

#define CIO_CT1_MODE 0x1C // C/T 1 Mode Specification (Continuous/Single, Pulse/Square)
#define CIO_CT2_MODE 0x1D // C/T 2 Mode Specification
#define CIO_CT3_MODE 0x1E // C/T 3 Mode Specification

/**
 * CIO32 IO Space memory map
 *
 * Struktura odwzorowuje przestrzeń IO modułu CIO32.
 *
 */
typedef struct
{
	uint8_t unused_00;
	uint8_t port_e_dr; // Port E Data Register
	uint8_t unused_02;
	uint8_t port_b_dr; // Port B Data Register
	uint8_t unused_04;
	uint8_t port_a_dr; // Port A Data Register
	uint8_t unused_06;
	uint8_t controller1_reg; // Pointer #1 Register

	uint8_t unused_08;
	uint8_t port_f_dr; // Port F Data Register
	uint8_t unused_0a;
	uint8_t port_d_dr; // Port D Data Register
	uint8_t unused_0c;
	uint8_t port_c_dr; // Port C Data Register
	uint8_t unused_0e;
	uint8_t controller2_reg; // Pointer #2 Register
	uint8_t unused_offset[112];

} cio32_io_t;

/**
 * CIO32 ID Space memory map
 *
 * Przestrzeń identyfikacyjna zgodna z IP Module Standard (Industry Pack).
 *
 */
typedef struct
{
	uint8_t unused_00;
	uint8_t ascii_i; // Ascii "I"
	uint8_t unused_02;
	uint8_t ascii_p; // Ascii "P"
	uint8_t unused_04;
	uint8_t ascii_a; // Ascii "A"
	uint8_t unused_06;
	uint8_t ascii_c; // Ascii "C"
	uint8_t unused_08;
	uint8_t manufacturer_id; // Manufacturer identification
	uint8_t unused_0a;
	uint8_t module_type; // Module type
	uint8_t unused_0c;
	uint8_t rev_module; // Revision module
	uint8_t unused_0e;
	uint8_t reserved_00; // Reserved $00
	uint8_t unused_10;
	uint8_t sw_driver_low_byte; // Software Driver # low byte
	uint8_t unused_12;
	uint8_t sw_driver_high_byte; // Software Driver # high byte
	uint8_t unused_14;
	uint8_t num_bytes_id_space; // Number of bytes used in ID space
	uint8_t unused_16;
	uint8_t crc; // CRC
	uint8_t unused_18;
	uint8_t user_data[39]; // User available
} cio32_id_t;

#endif
