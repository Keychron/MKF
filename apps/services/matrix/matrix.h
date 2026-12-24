/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __MATRIX_H__
#define __MATRIX_H__

#include <stdint.h>
#include <stdbool.h>

typedef uint32_t matrix_row_t;
#define MATRIX_ROW_SHIFTER ((matrix_row_t)1)

extern bool debug_matrix_perf;
extern bool debug_matrix_print;

extern uint8_t matrix_rows(void);
extern uint8_t matrix_cols(void);
extern bool matrix_get_key(uint8_t row, uint8_t col);
extern void matrix_set_key(uint8_t row, uint8_t col, bool pressed);
extern matrix_row_t matrix_get_row(uint8_t row);
extern void matrix_set_row(uint8_t row, matrix_row_t current_row);
extern bool matrix_get_key_raw(uint8_t row, uint8_t col);
extern void matrix_set_key_raw(uint8_t row, uint8_t col, bool pressed);
extern matrix_row_t matrix_get_row_raw(uint8_t row);
extern void matrix_set_row_raw(uint8_t row, matrix_row_t current_row);

extern void matrix_init(void);
extern bool matrix_task(void);
extern bool matrix_scan_kb(void);

#endif
