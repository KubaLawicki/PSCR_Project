/*
 * ip235.h - IP235 16-Bit High Density Analog Output Module Driver
 *
 * Group 4.2: Continuous sine wave generation with interrupt after each cycle.
 *
 * IMPORTANT: The IP235 uses Big Endian byte ordering.
 * - MSB at even addresses (D15-D08)
 * - LSB at odd addresses (D07-D00)
 * QNX/x86 is Little Endian, so all 16-bit writes must swap bytes.
 */

#ifndef _IP235_H
#define _IP235_H

#include <stdint.h>

/* ============================================================================
 * I/O Space Register Offsets (from IP235 datasheet Table 3.2)
 * ============================================================================ */

#define IP235_REG_CONTROL           0x00  /* 16-bit: Control Register */
#define IP235_REG_TIMER_PRESCALER   0x03  /* 8-bit:  Timer Prescaler (odd addr) */
#define IP235_REG_CONV_TIMER        0x04  /* 16-bit: Conversion Timer */
#define IP235_REG_WFM_DATA          0x06  /* 16-bit: Waveform Memory Data */
#define IP235_REG_WFM_ADDR          0x08  /* 16-bit: Waveform Memory Address */
#define IP235_REG_CAL_ACCESS        0x0A  /* 16-bit: Calibration Coefficient Access */
#define IP235_REG_CAL_STATUS        0x0C  /* 16-bit: Calibration Coefficient Status */
#define IP235_REG_START_CONVERT     0x0F  /* 8-bit:  Start Convert (bit 0) */
#define IP235_REG_DAC_CH0           0x10  /* 16-bit: DAC Channel 0 */
#define IP235_REG_DAC_CH1           0x12  /* 16-bit: DAC Channel 1 */
#define IP235_REG_DAC_CH2           0x14  /* 16-bit: DAC Channel 2 */
#define IP235_REG_DAC_CH3           0x16  /* 16-bit: DAC Channel 3 */
#define IP235_REG_DAC_CH4           0x18  /* 16-bit: DAC Channel 4 */
#define IP235_REG_DAC_CH5           0x1A  /* 16-bit: DAC Channel 5 */
#define IP235_REG_DAC_CH6           0x1C  /* 16-bit: DAC Channel 6 */
#define IP235_REG_DAC_CH7           0x1E  /* 16-bit: DAC Channel 7 */
#define IP235_REG_INT_VECTOR        0x21  /* 8-bit:  Interrupt Vector (odd addr) */

/* ============================================================================
 * Control Register Bit Definitions (Table 3.3)
 * ============================================================================ */

/* Bits 2-0: Waveform Memory Channel Select */
#define IP235_CTRL_WFM_CH_MASK      0x0007
#define IP235_CTRL_WFM_CH(n)        ((n) & 0x07)

/* Bit 4: Automatic Increment of Memory Address */
#define IP235_CTRL_AUTO_INC         0x0010

/* Bits 6-5: External Trigger Control */
#define IP235_CTRL_TRIG_MASK        0x0060
#define IP235_CTRL_TRIG_ALL         0x0000  /* Ext + SW + Timer all enabled */
#define IP235_CTRL_TRIG_EXT_ONLY    0x0020  /* External trigger only */
#define IP235_CTRL_TRIG_OUTPUT      0x0040  /* Trigger output mode */

/* Bits 10-8: DAC Conversion Mode */
#define IP235_CTRL_MODE_MASK        0x0700
#define IP235_CTRL_MODE_DISABLED    0x0000  /* 000 = Disabled */
#define IP235_CTRL_MODE_DAC_REG     0x0100  /* 001 = Single from DAC registers */
#define IP235_CTRL_MODE_WFM_SINGLE  0x0200  /* 010 = Single from waveform memory */
#define IP235_CTRL_MODE_WFM_ONCE    0x0300  /* 011 = Cycle once, then stop */
#define IP235_CTRL_MODE_WFM_ONCE_INT 0x0400 /* 100 = Cycle once, then interrupt */
#define IP235_CTRL_MODE_WFM_CONT    0x0500  /* 101 = Continuous cycle */

/* Bit 15: Software Reset */
#define IP235_CTRL_RESET            0x8000

/* ============================================================================
 * Timer Constants
 * ============================================================================ */

#define IP235_TIMER_CLOCK_HZ        8000000  /* 8 MHz clock */
#define IP235_PRESCALER_MIN         53       /* Minimum prescaler value */
#define IP235_PRESCALER_MAX         255
#define IP235_CONV_TIMER_MIN        1
#define IP235_CONV_TIMER_MAX        65535
#define IP235_WFM_SIZE              2048     /* Samples per channel */
#define IP235_INT_VECTOR            0x55     /* Interrupt vector for cycle-once mode */

/* ============================================================================
 * I/O Space Structure (0x80 bytes)
 * Big Endian: MSB at even address, LSB at odd address
 * ============================================================================ */

typedef struct __attribute__((packed)) {
    /* 0x00-0x01: Control Register */
    volatile uint8_t control_msb;       /* 0x00: D15-D08 */
    volatile uint8_t control_lsb;       /* 0x01: D07-D00 */

    /* 0x02-0x03: Timer Prescaler (8-bit at 0x03) */
    volatile uint8_t _unused_02;        /* 0x02: Not used */
    volatile uint8_t timer_prescaler;   /* 0x03: Timer Prescaler */

    /* 0x04-0x05: Conversion Timer */
    volatile uint8_t conv_timer_msb;    /* 0x04: D15-D08 */
    volatile uint8_t conv_timer_lsb;    /* 0x05: D07-D00 */

    /* 0x06-0x07: Waveform Memory Data Register */
    volatile uint8_t wfm_data_msb;      /* 0x06: D15-D08 */
    volatile uint8_t wfm_data_lsb;      /* 0x07: D07-D00 */

    /* 0x08-0x09: Waveform Memory Address Register */
    volatile uint8_t wfm_addr_msb;      /* 0x08: D15-D08 */
    volatile uint8_t wfm_addr_lsb;      /* 0x09: D07-D00 */

    /* 0x0A-0x0B: Calibration Coefficient Access */
    volatile uint8_t cal_access_msb;    /* 0x0A: Read/Write~ + Address */
    volatile uint8_t cal_access_lsb;    /* 0x0B: Write Data */

    /* 0x0C-0x0D: Calibration Coefficient Status */
    volatile uint8_t cal_read_data;     /* 0x0C: Read Data */
    volatile uint8_t cal_status;        /* 0x0D: Wr Busy (bit7), Rd Comp (bit0) */

    /* 0x0E-0x0F: Start Convert */
    volatile uint8_t _unused_0e;        /* 0x0E: Not used */
    volatile uint8_t start_convert;     /* 0x0F: Start Convert (bit 0) */

    /* 0x10-0x1F: DAC Channel Registers (8 channels x 2 bytes) */
    volatile uint8_t dac_ch0_msb;       /* 0x10 */
    volatile uint8_t dac_ch0_lsb;       /* 0x11 */
    volatile uint8_t dac_ch1_msb;       /* 0x12 */
    volatile uint8_t dac_ch1_lsb;       /* 0x13 */
    volatile uint8_t dac_ch2_msb;       /* 0x14 */
    volatile uint8_t dac_ch2_lsb;       /* 0x15 */
    volatile uint8_t dac_ch3_msb;       /* 0x16 */
    volatile uint8_t dac_ch3_lsb;       /* 0x17 */
    volatile uint8_t dac_ch4_msb;       /* 0x18 */
    volatile uint8_t dac_ch4_lsb;       /* 0x19 */
    volatile uint8_t dac_ch5_msb;       /* 0x1A */
    volatile uint8_t dac_ch5_lsb;       /* 0x1B */
    volatile uint8_t dac_ch6_msb;       /* 0x1C */
    volatile uint8_t dac_ch6_lsb;       /* 0x1D */
    volatile uint8_t dac_ch7_msb;       /* 0x1E */
    volatile uint8_t dac_ch7_lsb;       /* 0x1F */

    /* 0x20-0x21: Interrupt Vector */
    volatile uint8_t _unused_20;        /* 0x20: Not used */
    volatile uint8_t int_vector;        /* 0x21: Interrupt Vector */

    /* 0x22-0x7F: Reserved/Not used */
    volatile uint8_t _reserved[94];     /* 0x22-0x7F */

} ip235_io_t;

/* Compile-time size check */
_Static_assert(sizeof(ip235_io_t) == 0x80, "ip235_io_t must be 0x80 bytes");

/* ============================================================================
 * ID Space Structure (0x40 bytes)
 * Big Endian: data at odd addresses
 * ============================================================================ */

typedef struct __attribute__((packed)) {
    volatile uint8_t _unused_00;
    volatile uint8_t ascii_i;           /* 0x01: 'I' (0x49) */
    volatile uint8_t _unused_02;
    volatile uint8_t ascii_p;           /* 0x03: 'P' (0x50) */
    volatile uint8_t _unused_04;
    volatile uint8_t ascii_a;           /* 0x05: 'A' (0x41) */
    volatile uint8_t _unused_06;
    volatile uint8_t ascii_c;           /* 0x07: 'C' (0x43) */
    volatile uint8_t _unused_08;
    volatile uint8_t manufacturer_id;   /* 0x09: 0xA3 = Acromag */
    volatile uint8_t _unused_0a;
    volatile uint8_t model_code;        /* 0x0B: 0x12=IP235-8, 0x13=IP235-4 */
    volatile uint8_t _unused_0c;
    volatile uint8_t revision;          /* 0x0D: Revision */
    volatile uint8_t _unused_0e;
    volatile uint8_t reserved_0f;       /* 0x0F: Reserved */
    volatile uint8_t _unused_10;
    volatile uint8_t driver_id_low;     /* 0x11: Driver ID Low */
    volatile uint8_t _unused_12;
    volatile uint8_t driver_id_high;    /* 0x13: Driver ID High */
    volatile uint8_t _unused_14;
    volatile uint8_t id_prom_bytes;     /* 0x15: Total ID PROM bytes (0x0C) */
    volatile uint8_t _unused_16;
    volatile uint8_t crc;               /* 0x17: CRC */
    volatile uint8_t _reserved[40];     /* 0x18-0x3F */

} ip235_id_t;

/* Compile-time size check */
_Static_assert(sizeof(ip235_id_t) == 0x40, "ip235_id_t must be 0x40 bytes");

/* ============================================================================
 * Timer Configuration Result
 * ============================================================================ */

typedef struct {
    uint8_t  prescaler;         /* Timer prescaler (53-255) */
    uint16_t conv_timer;        /* Conversion timer (1-65535) */
    double   actual_interval_s; /* Achieved interval in seconds */
    double   actual_freq_hz;    /* Achieved waveform frequency in Hz */
} ip235_timer_cfg_t;

/* ============================================================================
 * Public API
 * ============================================================================ */

/* Low-level register access (handles big-endian byte swap) */
void     ip235_write16(volatile uint8_t *base, uint8_t offset, uint16_t value);
uint16_t ip235_read16(volatile uint8_t *base, uint8_t offset);
void     ip235_write8(volatile uint8_t *base, uint8_t offset, uint8_t value);
uint8_t  ip235_read8(volatile uint8_t *base, uint8_t offset);

/* Initialization and diagnostics */
void ip235_print_id(ip235_id_t *id);
void ip235_reset(ip235_io_t *io);

/* Timer configuration */
ip235_timer_cfg_t ip235_compute_timer(double sine_freq_hz, uint16_t n_samples);

/* Waveform memory */
int ip235_load_sine(ip235_io_t *io, uint8_t channel, uint16_t amplitude,
                    uint16_t n_samples);

/* Operating modes */
int ip235_start_continuous(ip235_io_t *io);
int ip235_start_cycle_once_interrupt(ip235_io_t *io, uint8_t vector);
void ip235_restart_cycle_once_interrupt(ip235_io_t *io);
void ip235_stop(ip235_io_t *io);

/* Direct DAC register write (for non-waveform use) */
void ip235_write_dac(ip235_io_t *io, uint8_t channel, uint16_t value);

#endif /* _IP235_H */
