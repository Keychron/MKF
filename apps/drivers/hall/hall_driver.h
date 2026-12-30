/*
 * Copyright (c) 2021-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __HALL_DRIVER_H__
#define __HALL_DRIVER_H__

#include <stdint.h>
typedef struct {
    uint8_t row;
    uint8_t col;
    uint16_t alalog_val;
} analog_matrix_t;

extern void hall_driver_init(void);
extern void gpio_write_pin_extra(uint32_t port, uint8_t pin, uint8_t high);
/* Number of complete Hall scans published by the DMA interrupt. */
uint32_t hall_driver_frame_count(void);
/* Refresh analog_val[][] from the latest hall samples (thread context).
 * Cheap no-op when no new scan frame has arrived since the last call. */
extern void hall_driver_update_analog(void);
void get_row_col_val(uint16_t index, uint8_t *row, uint8_t *col);
void key_scan_switch_gpio_init(void);
void key_scan_switch_gpio_reset(void);
void hall_adc_pin_init(void);

#endif
