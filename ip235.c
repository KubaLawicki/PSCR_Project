/*
 * ip235.c - IP235 16-Bit High Density Analog Output Module Driver
 *
 * Group 4.2: Continuous sine wave generation with interrupt after each cycle.
 */

#include "ip235.h"
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* ============================================================================
 * Low-Level Register Access
 *
 * The IP235 uses Big Endian byte ordering:
 * - MSB (D15-D08) at even addresses
 * - LSB (D07-D00) at odd addresses
 *
 * On x86 (Little Endian), we must swap bytes for 16-bit accesses.
 * ============================================================================ */

void ip235_write16(volatile uint8_t *base, uint8_t offset, uint16_t value)
{
    /*
     * Must use a single 16-bit store to generate a D16 bus cycle.
     * The Waveform Memory Data and Address registers REQUIRE D16
     * transfers (IP235 datasheet, pages 8-9). Other 16-bit registers
     * also benefit from atomic D16 access.
     *
     * Byte swap for big-endian IP235 on little-endian x86:
     * x86 stores LSB at even address, MSB at odd address.
     * VME/IP bus interprets even address as D15-D08 (MSB).
     * So we swap bytes so the IP235 sees the correct value.
     */
    volatile uint16_t *reg = (volatile uint16_t *)(base + offset);
    *reg = (uint16_t)(((value >> 8) & 0xFF) | ((value & 0xFF) << 8));
}

uint16_t ip235_read16(volatile uint8_t *base, uint8_t offset)
{
    /*
     * Must use a single 16-bit load to generate a D16 bus cycle.
     * Byte swap from big-endian IP235 to little-endian x86.
     */
    volatile uint16_t *reg = (volatile uint16_t *)(base + offset);
    uint16_t raw = *reg;
    return (uint16_t)(((raw >> 8) & 0xFF) | ((raw & 0xFF) << 8));
}

void ip235_write8(volatile uint8_t *base, uint8_t offset, uint8_t value)
{
    base[offset] = value;
}

uint8_t ip235_read8(volatile uint8_t *base, uint8_t offset)
{
    return base[offset];
}

/* ============================================================================
 * Diagnostics: Print ID Space
 * ============================================================================ */

void ip235_print_id(ip235_id_t *id)
{
    printf("IP235 ID Space:\n");
    printf("  IPAC signature: %c%c%c%c\n",
           id->ascii_i, id->ascii_p, id->ascii_a, id->ascii_c);
    printf("  Manufacturer:   0x%02X", id->manufacturer_id);
    if (id->manufacturer_id == 0xA3) {
        printf(" (Acromag)");
    }
    printf("\n");

    printf("  Model code:     0x%02X", id->model_code);
    switch (id->model_code) {
        case 0x12: printf(" (IP235-8)"); break;
        case 0x13: printf(" (IP235-4)"); break;
        case 0x18: printf(" (IP230-8)"); break;
        case 0x19: printf(" (IP230-4)"); break;
        default:   printf(" (unknown)"); break;
    }
    printf("\n");

    printf("  ID PROM bytes:  0x%02X\n", id->id_prom_bytes);
    printf("  CRC:            0x%02X\n", id->crc);
}

/* ============================================================================
 * Software Reset
 * ============================================================================ */

void ip235_reset(ip235_io_t *io)
{
    ip235_write16((volatile uint8_t *)io, IP235_REG_CONTROL, IP235_CTRL_RESET);
    /* After reset, control register is cleared to 0 */
}

/* ============================================================================
 * Timer Configuration
 *
 * Formula from datasheet:
 *   interval_us = (prescaler * conv_timer) / 8
 *   interval_s  = (prescaler * conv_timer) / 8,000,000
 *
 * For a sine wave with n_samples at frequency f:
 *   sample_interval = 1 / (f * n_samples)
 *
 * We need: prescaler * conv_timer = sample_interval * 8,000,000
 *
 * Strategy: Start with max prescaler (255), compute required conv_timer.
 *           If conv_timer > 65535, reduce prescaler and recalculate.
 * ============================================================================ */

ip235_timer_cfg_t ip235_compute_timer(double sine_freq_hz, uint16_t n_samples)
{
    ip235_timer_cfg_t cfg;
    double sample_interval_s;
    double required_product;
    uint32_t prescaler;
    uint32_t conv_timer;

    /* Calculate required sample interval */
    sample_interval_s = 1.0 / (sine_freq_hz * (double)n_samples);

    /* Required product of prescaler and conv_timer */
    required_product = sample_interval_s * (double)IP235_TIMER_CLOCK_HZ;

    /* Try to find valid prescaler/conv_timer combination */
    /* Start with prescaler = 255 and work down to find best fit */
    for (prescaler = IP235_PRESCALER_MAX; prescaler >= IP235_PRESCALER_MIN; prescaler--) {
        conv_timer = (uint32_t)(required_product / (double)prescaler + 0.5);

        if (conv_timer >= IP235_CONV_TIMER_MIN && conv_timer <= IP235_CONV_TIMER_MAX) {
            /* Found valid combination */
            cfg.prescaler = (uint8_t)prescaler;
            cfg.conv_timer = (uint16_t)conv_timer;
            cfg.actual_interval_s = ((double)prescaler * (double)conv_timer) /
                                    (double)IP235_TIMER_CLOCK_HZ;
            cfg.actual_freq_hz = 1.0 / (cfg.actual_interval_s * (double)n_samples);
            return cfg;
        }
    }

    /* Fallback: use minimum values (fastest possible rate) */
    cfg.prescaler = IP235_PRESCALER_MIN;
    cfg.conv_timer = IP235_CONV_TIMER_MIN;
    cfg.actual_interval_s = ((double)cfg.prescaler * (double)cfg.conv_timer) /
                            (double)IP235_TIMER_CLOCK_HZ;
    cfg.actual_freq_hz = 1.0 / (cfg.actual_interval_s * (double)n_samples);

    printf("WARNING: ip235_compute_timer: Could not achieve %.2f Hz, "
           "using %.2f Hz instead\n", sine_freq_hz, cfg.actual_freq_hz);

    return cfg;
}

/* ============================================================================
 * Load Sine Wave into Waveform Memory
 *
 * The IP235 uses Binary Two's Complement (BTC) format:
 *   0x7FFF = +Full Scale (e.g., +9.999695V for +/-10V range)
 *   0x0000 = Midscale (0V for bipolar)
 *   0x8000 = -Full Scale (e.g., -10V)
 *
 * For a sine wave centered at 0V with given amplitude:
 *   value = amplitude * sin(2*pi*i/n_samples)
 *
 * amplitude should be <= 0x7FFF for full scale.
 * ============================================================================ */

int ip235_load_sine(ip235_io_t *io, uint8_t channel, uint16_t amplitude,
                    uint16_t n_samples)
{
    volatile uint8_t *base = (volatile uint8_t *)io;
    uint16_t ctrl;
    uint16_t i;

    if (channel > 7) {
        printf("ERROR: ip235_load_sine: Invalid channel %d\n", channel);
        return -1;
    }

    if (n_samples > IP235_WFM_SIZE) {
        printf("ERROR: ip235_load_sine: n_samples %d exceeds max %d\n",
               n_samples, IP235_WFM_SIZE);
        return -1;
    }

    /* Configure control register:
     * - Select channel for waveform memory access
     * - Enable auto-increment
     * - Mode disabled (we're just loading memory)
     */
    ctrl = IP235_CTRL_WFM_CH(channel) | IP235_CTRL_AUTO_INC | IP235_CTRL_MODE_DISABLED;
    ip235_write16(base, IP235_REG_CONTROL, ctrl);

    /* Set waveform memory starting address to 0 */
    ip235_write16(base, IP235_REG_WFM_ADDR, 0x0000);

    /* Load sine wave samples */
    for (i = 0; i < n_samples; i++) {
        double angle = 2.0 * M_PI * (double)i / (double)n_samples;
        double sine_val = sin(angle);
        int32_t sample = (int32_t)(sine_val * (double)amplitude);

        /* Clamp to 16-bit signed range */
        if (sample > 32767) sample = 32767;
        if (sample < -32768) sample = -32768;

        /* Write to waveform memory data register (auto-increments address) */
        ip235_write16(base, IP235_REG_WFM_DATA, (uint16_t)(int16_t)sample);
    }

    printf("ip235_load_sine: Loaded %d samples for channel %d, amplitude=%d\n",
           n_samples, channel, amplitude);

    return 0;
}

/* ============================================================================
 * Start Continuous Mode
 *
 * Continuously cycles through waveform memory at the programmed rate.
 * Timer prescaler and conversion timer must be set before calling this.
 * ============================================================================ */

int ip235_start_continuous(ip235_io_t *io)
{
    volatile uint8_t *base = (volatile uint8_t *)io;
    uint16_t ctrl;

    /* Set control register for continuous mode:
     * - Channel 0 (can be changed if needed)
     * - Auto-increment enabled
     * - All triggers enabled (software, timer, external)
     * - Continuous cycle mode
     */
    ctrl = IP235_CTRL_WFM_CH(0) |
           IP235_CTRL_AUTO_INC |
           IP235_CTRL_TRIG_ALL |
           IP235_CTRL_MODE_WFM_CONT;

    ip235_write16(base, IP235_REG_CONTROL, ctrl);

    /* Start conversion by writing 1 to start convert register */
    ip235_write8(base, IP235_REG_START_CONVERT, 0x01);

    printf("ip235_start_continuous: Started continuous waveform output\n");

    return 0;
}

/* ============================================================================
 * Start Cycle-Once with Interrupt Mode
 *
 * Cycles through waveform memory once, then generates an interrupt.
 * The interrupt handler can restart the cycle for pseudo-continuous operation
 * with interrupt notification after each 2048-sample block.
 * ============================================================================ */

int ip235_start_cycle_once_interrupt(ip235_io_t *io, uint8_t vector)
{
    volatile uint8_t *base = (volatile uint8_t *)io;
    uint16_t ctrl;

    /* Set interrupt vector */
    ip235_write8(base, IP235_REG_INT_VECTOR, vector);

    /* Set control register for cycle-once-with-interrupt mode:
     * - Channel 0
     * - Auto-increment enabled
     * - All triggers enabled
     * - Cycle once then interrupt mode
     */
    ctrl = IP235_CTRL_WFM_CH(0) |
           IP235_CTRL_AUTO_INC |
           IP235_CTRL_TRIG_ALL |
           IP235_CTRL_MODE_WFM_ONCE_INT;

    ip235_write16(base, IP235_REG_CONTROL, ctrl);

    /* Start conversion */
    ip235_write8(base, IP235_REG_START_CONVERT, 0x01);

    printf("ip235_start_cycle_once_interrupt: Started with vector 0x%02X\n", vector);

    return 0;
}

/* ============================================================================
 * Restart Cycle-Once with Interrupt Mode (for interrupt handler use)
 *
 * Lightweight version of ip235_start_cycle_once_interrupt() without
 * re-writing the interrupt vector (unchanged between cycles) and
 * without printf (called from interrupt context).
 * ============================================================================ */

void ip235_restart_cycle_once_interrupt(ip235_io_t *io)
{
    volatile uint8_t *base = (volatile uint8_t *)io;
    uint16_t ctrl;

    ctrl = IP235_CTRL_WFM_CH(0) |
           IP235_CTRL_TRIG_ALL |
           IP235_CTRL_MODE_WFM_ONCE_INT;

    ip235_write16(base, IP235_REG_CONTROL, ctrl);
    ip235_write8(base, IP235_REG_START_CONVERT, 0x01);
}

/* ============================================================================
 * Stop Conversion
 * ============================================================================ */

void ip235_stop(ip235_io_t *io)
{
    volatile uint8_t *base = (volatile uint8_t *)io;

    /* Set mode to disabled */
    ip235_write16(base, IP235_REG_CONTROL, IP235_CTRL_MODE_DISABLED);

    printf("ip235_stop: Stopped waveform output\n");
}

/* ============================================================================
 * Write to DAC Register (Single Conversion Mode)
 *
 * For direct DAC output without using waveform memory.
 * ============================================================================ */

void ip235_write_dac(ip235_io_t *io, uint8_t channel, uint16_t value)
{
    volatile uint8_t *base = (volatile uint8_t *)io;
    uint8_t offset;

    if (channel > 7) {
        printf("ERROR: ip235_write_dac: Invalid channel %d\n", channel);
        return;
    }

    offset = IP235_REG_DAC_CH0 + (channel * 2);
    ip235_write16(base, offset, value);
}
