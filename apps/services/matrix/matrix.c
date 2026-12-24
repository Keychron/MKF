/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "matrix"

#include "main.h"
#include "log.h"
#include "config.h"
#include "timer.h"
#include "matrix.h"
#include "action.h"
#include "rgb_matrix.h"
//#include "debounce.h"
#include "keychron_debounce.h"

static void matrix_scan(void);
static void matrix_events(uint8_t row, uint8_t col, bool pressed);

bool debug_matrix_perf;
bool debug_matrix_print;

matrix_row_t matrix[MATRIX_ROWS];
matrix_row_t raw_matrix[MATRIX_ROWS];
matrix_row_t matrix_last[MATRIX_ROWS];

static void matrix_perf_task(void)
{
    static uint32_t matrix_timer = 0;
    static uint32_t matrix_scan_count = 0;

    if (!debug_matrix_perf) {
        return;
    }

    matrix_scan_count++;

    uint32_t timer_now = timer_read32();
    if (TIMER_DIFF_32(timer_now, matrix_timer) >= 5000) {
        matrix_timer = timer_now;

        LOG_RF("matrix scan frequency %luHz\r\n", matrix_scan_count / 5);

        matrix_scan_count = 0;
    }
}

static void matrix_print_task(void)
{
    if (!debug_matrix_print) {
        return;
    }

    LOG_RF("\r\nr/c ");
    for (uint8_t col = 0; col < MATRIX_COLS; col++) {
        LOG_RF("%X", col & 0xf);
    }
    LOG_RF("\r\n");

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        LOG_RF("%d   ", row);
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            LOG_RF("%c", (matrix_get_row(row) & (0x1 << col)) ? '1' : '0');
        }
        LOG_RF("\r\n");
    }
}

uint8_t matrix_rows(void)
{
    return MATRIX_ROWS;
}

uint8_t matrix_cols(void)
{
    return MATRIX_COLS;
}

bool matrix_get_key(uint8_t row, uint8_t col)
{
    return (matrix[row] & ((matrix_row_t)1 << col));
}

void matrix_set_key(uint8_t row, uint8_t col, bool pressed)
{
    if (pressed) {
        matrix[row] |= (1 << col);
    } else {
        matrix[row] &= ~(1 << col);
    }
}

matrix_row_t matrix_get_row(uint8_t row)
{
    return matrix[row];
}

void matrix_set_row(uint8_t row, matrix_row_t current_row)
{
    matrix[row] = current_row;
}

bool matrix_get_key_raw(uint8_t row, uint8_t col)
{
    return (raw_matrix[row] & ((matrix_row_t)1 << col));
}

void matrix_set_key_raw(uint8_t row, uint8_t col, bool pressed)
{
    if (pressed) {
        raw_matrix[row] |= (1 << col);
    } else {
        raw_matrix[row] &= ~(1 << col);
    }
}

matrix_row_t matrix_get_row_raw(uint8_t row)
{
    return raw_matrix[row];
}

void matrix_set_row_raw(uint8_t row, matrix_row_t current_row)
{
    raw_matrix[row] = current_row;
}

__attribute__((weak)) void matrix_init_custom(void)
{
}

void matrix_init(void)
{
    debug_matrix_perf = false;
    debug_matrix_print = false;
    matrix_init_custom();
    memset(matrix, 0, sizeof(matrix));
    memset(raw_matrix, 0, sizeof(raw_matrix));
    memset(matrix_last, 0, sizeof(matrix_last));

    debounce_init(MATRIX_ROWS);

    LOG_I("initialize\r\n");
}

bool matrix_task(void)
{
    bool matrix_changed = false;

    matrix_scan();

    /* check matrix changed */
    for (uint8_t row = 0; row < MATRIX_ROWS && !matrix_changed; row++) {
        matrix_changed |= matrix_last[row] ^ matrix[row];
    }

    matrix_perf_task();

    if (!matrix_changed) {
        return matrix_changed;
    }

    matrix_print_task();

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {

        const matrix_row_t current_row = matrix_get_row(row);
        const matrix_row_t row_changes = current_row ^ matrix_last[row];

        if (!row_changes) {
            continue;
        }

        matrix_row_t col_mask = 1;
        //        LOG_RF("\n\r");
        for (uint8_t col = 0; col < MATRIX_COLS; col++, col_mask <<= 1) {
            if (row_changes & col_mask) {
                //                LOG_RF("%s,row=%d,col=%d \n\r",__func__,row,col);
                matrix_events(row, col, current_row & col_mask);
            }
        }

        matrix_last[row] = current_row;
    }

    return matrix_changed;
}

__attribute__((weak)) bool matrix_scan_kb(void)
{
    return false;
}

__attribute__((weak)) bool matrix_scan_custom(matrix_row_t current_matrix[])
{
    return true;
}

static void matrix_scan(void)
{
    bool matrix_changed = false;
    matrix_changed = matrix_scan_custom(raw_matrix);
    matrix_changed |= matrix_scan_kb();
    debounce(raw_matrix, matrix, MATRIX_ROWS, matrix_changed);
}

static void matrix_events(uint8_t row, uint8_t col, bool pressed)
{
    (void)row;
    (void)col;
    (void)pressed;

    action_exec(MAKE_KEYEVENT(row, col, pressed));
    process_rgb_matrix(row, col, pressed);
}
