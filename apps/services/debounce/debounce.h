/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DEBOUNCE_H__
#define __DEBOUNCE_H__

#include <stdint.h>
#include "matrix.h"

typedef uint32_t fast_timer_t;

/* Magnetic-switch eager debounce hook; false bypasses the current lockout. */
bool sym_eager_pk_ms_debounce_active(uint8_t row, uint8_t col);
#if 0
extern void debounce_init(void);
extern bool debounce_matrix(matrix_row_t *raw, matrix_row_t *cooked, bool changed);
extern void debounce_set(uint8_t ms);
extern uint8_t debounce_get(void);
extern void debounce_time_hid_rx(uint8_t *data, uint8_t length);
#endif
#endif
