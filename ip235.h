#ifndef _IP235_H
#define _IP235_H

#include <stdint.h>

/*
 * IP235 resides in IP-A.
 * On the AVME9630 carrier, IP-A I/O space is 0x80 bytes, followed by 0x40 bytes of ID space.
 * This matches the existing avme9630map_t layout (previously temp[192] == 0xC0).
 */

typedef struct {
  volatile uint8_t b[0x80];
} ip235_io_raw_t;

typedef struct {
  volatile uint8_t b[0x40];
} ip235_id_raw_t;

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
int IP235_ConfigCycleOnceInterrupt(ip235_io_raw_t *io, uint8_t vector, uint8_t channel_for_load);
int IP235_Start(ip235_io_raw_t *io);

#endif
