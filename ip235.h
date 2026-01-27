#ifndef _IP235_H
#define _IP235_H

#include <stdint.h>

/*
 * IP235 resides in IP-A.
 * On the AVME9630 carrier, IP-A I/O space is 0x80 bytes, followed by 0x40 bytes of ID space.
 * This matches the existing avme9630map_t layout (previously temp[192] == 0xC0).
 */

/* IP235 I/O-space register offsets (byte offsets from IP-A I/O base). */
#define IP235_REG_CONTROL_BASE            0x00 /* 16-bit: [0x00]=MSB, [0x01]=LSB */
#define IP235_REG_TIMER_PRESCALER_BASE    0x02 /* 8-bit value is in LSB at [0x03] */
#define IP235_REG_CONV_TIMER_BASE         0x04 /* 16-bit */
#define IP235_REG_WFM_DATA_BASE           0x06 /* 16-bit */
#define IP235_REG_WFM_ADDR_BASE           0x08 /* 16-bit */
#define IP235_REG_START_CONVERT_BASE      0x0E /* 16-bit, bit0 in LSB */
#define IP235_REG_DAC_CH_BASE             0x10 /* 16-bit per channel, +2 per channel */
#define IP235_REG_INT_VECTOR_BASE         0x20 /* 8-bit vector in LSB at [0x21] */

/* Control register bit fields (IP235 manual Table 3.3). */
#define IP235_CTRL_WFM_CH_MASK            0x0007
#define IP235_CTRL_WFM_AUTOINC            0x0010
#define IP235_CTRL_EXTTRIG_MASK           0x0060
#define IP235_CTRL_EXTTRIG_ALL            0x0000 /* external + software + timer */
#define IP235_CTRL_EXTTRIG_ONLY           0x0020
#define IP235_CTRL_EXTTRIG_OUT            0x0040
#define IP235_CTRL_MODE_MASK              0x0700
#define IP235_CTRL_MODE_DISABLE           0x0000
#define IP235_CTRL_MODE_DAC_REGS          0x0100
#define IP235_CTRL_MODE_WFM_SINGLE        0x0200
#define IP235_CTRL_MODE_WFM_CYCLE_ONCE    0x0300
#define IP235_CTRL_MODE_WFM_CYCLE_INT     0x0400
#define IP235_CTRL_MODE_WFM_CONTINUOUS    0x0500

typedef struct {
  uint8_t prescaler;   /* 8-bit, must be >= 53 */
  uint16_t conv_timer; /* 16-bit, must be >= 1 */
  double achieved_interval_s;
} ip235_timer_cfg_t;

/* Basic sign-of-life: read and print the IPAC signature and model/manufacturer codes from ID space. */
void IP235_print_id(const ip235_id_raw_t *id);

/* Low-level access helpers for the current bus ordering used by this project. */
uint16_t IP235_Read16(ip235_io_raw_t *io, uint16_t reg_base);
void IP235_Write16(ip235_io_raw_t *io, uint16_t reg_base, uint16_t value);
uint8_t IP235_Read8_LSB(ip235_io_raw_t *io, uint16_t reg_base);
void IP235_Write8_LSB(ip235_io_raw_t *io, uint16_t reg_base, uint8_t value);

/* High-level API. */
ip235_timer_cfg_t IP235_ComputeTimer(double desired_interval_s);
int IP235_LoadSine(ip235_io_raw_t *io, uint8_t channel, uint16_t amplitude, uint16_t n_samples);
int IP235_ConfigCycleOnceInterrupt(volatile ip235_io_t *io,
                                   uint8_t vector,
                                   uint8_t channel_for_load);

int IP235_Start(ip235_io_t *io);

typedef struct { volatile uint8_t b[0x80]; } ip235_io_raw_t;

typedef struct __attribute__((packed)) {
  volatile uint8_t msb; /* even address: D15..D08 */
  volatile uint8_t lsb; /* odd  address: D07..D00 */
} ip235_reg16be_t;

static inline uint16_t ip235_read16(const volatile ip235_reg16be_t *r)
{
  return (uint16_t)((uint16_t)r->msb << 8) | (uint16_t)r->lsb;
}

static inline void ip235_write16(volatile ip235_reg16be_t *r, uint16_t v)
{
  r->msb = (uint8_t)(v >> 8);
  r->lsb = (uint8_t)(v & 0xff);
}

/* 0x0D: status bits as shown in the table */
#define IP235_CAL_WR_BUSY   (1u << 7)
#define IP235_CAL_RD_STATUS (1u << 0)

/* 0x0F: start convert uses bit 0 */
#define IP235_START_CONVERT (1u << 0)

/* IP235/IP230 I/O space (0x80 bytes), offsets match the table (MSB at even, LSB at odd). */
typedef struct __attribute__((packed)) {
  ip235_reg16be_t control;              /* 0x00-0x01: Control Register */

  volatile uint8_t _rsvd02;             /* 0x02: Not Used (MSB side) */
  volatile uint8_t timer_prescaler;     /* 0x03: Timer Prescaler */

  ip235_reg16be_t conversion_timer;     /* 0x04-0x05: Conversion Timer */
  ip235_reg16be_t waveform_mem_data;    /* 0x06-0x07: Waveform Memory Data Register */
  ip235_reg16be_t waveform_mem_addr;    /* 0x08-0x09: Waveform Memory Address Register */

  volatile uint8_t cal_coeff_addr;      /* 0x0A: Calibration Coefficient Address (Rd/Wr) */
  volatile uint8_t cal_coeff_wr_data;   /* 0x0B: Calibration Coefficient Write Data */
  volatile uint8_t cal_coeff_rd_data;   /* 0x0C: Calibration Coefficient Read Data */
  volatile uint8_t cal_status;          /* 0x0D: Wr Busy (bit7), Rd Status (bit0) */

  volatile uint8_t _rsvd0e;             /* 0x0E: Not Used (bits15..1 in the 16-bit view) */
  volatile uint8_t start_convert;       /* 0x0F: Start Convert (bit0) */

  ip235_reg16be_t dac[8];               /* 0x10-0x1F: DAC Channel 0..7 */

  volatile uint8_t _rsvd20;             /* 0x20: Not Used (MSB side) */
  volatile uint8_t interrupt_vector;    /* 0x21: Interrupt Vector */

  volatile uint8_t reserved_22;         /* 0x22: Reserved */
  volatile uint8_t _rsvd23;             /* 0x23: Not Used */

  volatile uint8_t _rsvd24_25[2];       /* 0x24-0x25: Not Used */

  volatile uint8_t _rsvd26_7d[0x7E - 0x26]; /* 0x26-0x7D: Not Used */
  volatile uint8_t _rsvd7e_7f[2];       /* 0x7E-0x7F: Not Used */
} ip235_io_t;

_Static_assert(sizeof(ip235_io_t) == 0x80, "ip235_io_t must be 0x80 bytes");
_Static_assert(offsetof(ip235_io_t, control)           == 0x00, "control offset");
_Static_assert(offsetof(ip235_io_t, timer_prescaler)   == 0x03, "timer_prescaler offset");
_Static_assert(offsetof(ip235_io_t, conversion_timer)  == 0x04, "conversion_timer offset");
_Static_assert(offsetof(ip235_io_t, waveform_mem_data) == 0x06, "waveform_mem_data offset");
_Static_assert(offsetof(ip235_io_t, waveform_mem_addr) == 0x08, "waveform_mem_addr offset");
_Static_assert(offsetof(ip235_io_t, cal_coeff_addr)    == 0x0A, "cal_coeff_addr offset");
_Static_assert(offsetof(ip235_io_t, start_convert)     == 0x0F, "start_convert offset");
_Static_assert(offsetof(ip235_io_t, dac)               == 0x10, "dac base offset");
_Static_assert(offsetof(ip235_io_t, interrupt_vector)  == 0x21, "interrupt_vector offset");

typedef struct {
  volatile uint8_t b[0x40];
} ip235_id_raw_t;

/* IP-A space on AVME9630: 0x80 I/O + 0x40 ID = 0xC0 total */
typedef struct __attribute__((packed)) {
  ip235_io_t     io; /* 0x00-0x7F */
  ip235_id_raw_t id; /* 0x80-0xBF */
} ip235_ip_a_map_t;

_Static_assert(sizeof(ip235_ip_a_map_t) == 0xC0, "ip235_ip_a_map_t must be 0xC0 bytes");

#endif
