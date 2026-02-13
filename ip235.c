#include "ip235.h"

#include <math.h>
#include <stdio.h>

/*
 * This project already models AVME9630/IP register layout using the VME/IP "big-endian" byte map:
 * meaningful LSBs are at odd byte offsets (see cio32_* structs).
 * To keep consistent, 16-bit accesses are implemented as two 8-bit stores/loads:
 *   reg_base+0 -> MSB
 *   reg_base+1 -> LSB
 */

uint16_t IP235_Read16(ip235_io_raw_t *io, uint16_t reg_base) {
  uint16_t msb = io->b[reg_base];
  uint16_t lsb = io->b[reg_base + 1U];
  return (uint16_t)((msb << 8) | lsb);
}

inline uint16_t ip235_read16(const volatile ip235_reg16be_t *r)
{
  return (uint16_t)((uint16_t)r->msb << 8) | (uint16_t)r->lsb;
}

inline void ip235_write16(volatile ip235_reg16be_t *r, uint16_t v)
{
  r->msb = (uint8_t)(v >> 8);
  r->lsb = (uint8_t)(v & 0xff);
}

void IP235_Write16(ip235_io_raw_t *io, uint16_t reg_base, uint16_t value) {
  io->b[reg_base] = (uint8_t)((value >> 8) & 0xFFU);
  io->b[reg_base + 1U] = (uint8_t)(value & 0xFFU);
}

uint8_t IP235_Read8_LSB(ip235_io_raw_t *io, uint16_t reg_base) {
  return io->b[reg_base + 1U];
}

void IP235_Write8_LSB(ip235_io_raw_t *io, uint16_t reg_base, uint8_t value) {
  io->b[reg_base + 1U] = value;
}

ip235_timer_cfg_t IP235_ComputeTimer(double desired_interval_s) {
  ip235_timer_cfg_t best;
  best.prescaler = 0;
  best.conv_timer = 0;
  best.achieved_interval_s = 0.0;

  if (desired_interval_s <= 0.0) {
    return best;
  }

  /* Interval = (prescaler * conv_timer) / 8MHz */
  const double clk = 8000000.0;
  double best_err = 1e99;

  int p;
  for (p = 53; p <= 255; ++p) {
    double ideal_t = desired_interval_s * clk / (double)p;
    if (ideal_t < 1.0 || ideal_t > 65535.0) {
      continue;
    }
    uint32_t t = (uint32_t)llround(ideal_t);
    if (t < 1U) {
      t = 1U;
    }
    if (t > 65535U) {
      t = 65535U;
    }
    double achieved = ((double)p * (double)t) / clk;
    double err = fabs(achieved - desired_interval_s);
    if (err < best_err) {
      best_err = err;
      best.prescaler = (uint8_t)p;
      best.conv_timer = (uint16_t)t;
      best.achieved_interval_s = achieved;
      if (best_err == 0.0) {
        break;
      }
    }
  }

  return best;
}

static uint16_t sat_u16(int32_t v) {
  if (v < 0) {
    return 0;
  }
  if (v > 0xFFFF) {
    return 0xFFFF;
  }
  return (uint16_t)v;
}

#include <math.h>
#include <stdlib.h>

int IP235_LoadSine(volatile ip235_io_t *io,
                   uint8_t channel,
                   uint16_t amplitude,
                   uint16_t n_samples)
{
  if (!io || n_samples == 0) {
    return -1;
  }

  uint16_t *buf = (uint16_t *)malloc((size_t)n_samples * sizeof(*buf));
  if (!buf) {
    return -1;
  }

  const double two_pi = 6.2831853071795864769;
  uint32_t i;
  for (i = 0; i < (uint32_t)n_samples; ++i) {
    double s = sin(two_pi * (double)i / (double)n_samples);
    int32_t code = (int32_t)llround(s * (double)(int32_t)amplitude);
    int16_t btc = (int16_t)code;
    buf[i] = (uint16_t)btc;
  }

  uint16_t ctrl = (uint16_t)(channel & 0x7U);
  ctrl |= IP235_CTRL_WFM_AUTOINC;
  ctrl |= IP235_CTRL_EXTTRIG_ALL;
  ip235_write16(&io->control, ctrl);

  ip235_write16(&io->waveform_mem_addr, 0x0000);

  for (i = 0; i < (uint32_t)n_samples; ++i) {
    ip235_write16(&io->waveform_mem_data, buf[i]);
  }

  free(buf);
  return 0;
}


/* Your existing control bit defines remain unchanged */
#ifndef IP235_CTRL_EXTTRIG_ALL
#define IP235_CTRL_EXTTRIG_ALL      0u
#endif
#ifndef IP235_CTRL_MODE_WFM_CYCLE_INT
#define IP235_CTRL_MODE_WFM_CYCLE_INT 0u
#endif

int IP235_ConfigCycleOnceInterrupt(volatile ip235_io_t *io,
                                   uint8_t vector,
                                   uint8_t channel_for_load)
{
  if (!io) {
    return -1;
  }

  /* Interrupt vector is an 8-bit register at 0x21 (LSB-side byte). */
  io->interrupt_vector = vector;

  /* Control is 16-bit at 0x00-0x01 (MSB at 0x00, LSB at 0x01). */
  uint16_t ctrl = 0;
  ctrl |= (uint16_t)(channel_for_load & 0x7U);
  ctrl |= IP235_CTRL_EXTTRIG_ALL;
  ctrl |= IP235_CTRL_MODE_WFM_CONTINUOUS;

  ctrl = 0x0510;

  ip235_write16(&io->control, ctrl);

  return 0;
}

int IP235_Start(volatile ip235_io_t *io)
{
  if (!io) {
    return -1;
  }

  /* Start Convert is bit0 at 0x0F. */
  io->start_convert = 0x0100;
  return 0;
}

void IP235_print_id(const ip235_id_raw_t *id)
{
  if (!id) {
    return;
  }

  /* Table 3.1: ID bytes live at odd offsets in this mapping */
  char sig[5];
  sig[0] = (char)id->b[0x01];
  sig[1] = (char)id->b[0x03];
  sig[2] = (char)id->b[0x05];
  sig[3] = (char)id->b[0x07];
  sig[4] = '\0';

  const uint8_t mfg   = id->b[0x09];
  const uint8_t model = id->b[0x0B];
  const uint8_t crc   = id->b[0x17];

  printf("IP235 ID signature: %s, mfg=0x%02X, model=0x%02X, crc=0x%02X\n",
         sig, mfg, model, crc);
}
