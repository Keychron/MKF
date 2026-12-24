/* Copyright 2024 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "stdint.h"
#include <string.h>
#include "matrix.h"
#include "analog_matrix.h"
#include "rgb_matrix.h"

#define ADC_GRP_NUM_CHANNELS 6
#define ADC_GRP_BUF_DEPTH 1
#define UNUSED_DEPTH 0

extern matrix_row_t raw_matrix[MATRIX_ROWS];
extern matrix_row_t matrix[MATRIX_ROWS];
extern matrix_row_t game_controller_matrix[MATRIX_ROWS];
extern matrix_row_t okmc_matrix[MATRIX_ROWS];
#ifdef REPEAT_KEY_ENABLE
extern matrix_row_t repeat_matrix[MATRIX_ROWS];
#endif
matrix_row_t analog_raw_matrix[MATRIX_ROWS];
matrix_row_t changed_matrix[MATRIX_ROWS];

matrix_row_t matrix_mask[MATRIX_ROWS];
matrix_row_t virtual_matrix[MATRIX_ROWS] = {0};
static matrix_row_t rgb_aux_matrix_last[MATRIX_ROWS] = {0};
static bool matrix_changed;

// clang-format on

static inline void shifter_delay(uint16_t n)
{
    while (n-- > 0) {
        asm volatile("nop" ::: "memory");
    }
}

void clear_matrix_row(void)
{
    extern matrix_row_t matrix_last[MATRIX_ROWS];
    memset(matrix, 0, sizeof(matrix));
    memset(raw_matrix, 0, sizeof(raw_matrix));
    memset(matrix_last, 0, sizeof(matrix_last));
    memset(virtual_matrix, 0, sizeof(virtual_matrix));
    memset(matrix_mask, 0, sizeof(matrix_mask));
    memset(analog_raw_matrix, 0, sizeof(analog_raw_matrix));
    memset(game_controller_matrix, 0, sizeof(game_controller_matrix));
    memset(okmc_matrix, 0, sizeof(okmc_matrix));
    memset(changed_matrix, 0, sizeof(changed_matrix));
    memset(rgb_aux_matrix_last, 0, sizeof(rgb_aux_matrix_last));
#ifdef REPEAT_KEY_ENABLE
    extern void dkr_reset_all(void);
    dkr_reset_all();
#endif
}

//extern analog_matrix_t analog_matrix[];
extern uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];
void matrix_read_rows_on_col(uint8_t current_col, matrix_row_t row_shifter)
{

    uint8_t debouce_times = ANALOG_DEBOUCE_TIME;
    uint8_t row_value = 0;
    bool changed = false;

    do {
        uint8_t row_value_recheck = 0;
        for (uint8_t row_index = 0; row_index < MATRIX_ROWS; row_index++) {
            matrix_row_t row_mask = 0x01 << current_col;
            update_raw_value(row_index, current_col, analog_val[row_index][current_col]);

            bool pressed = analog_matrix_get_key_state(row_index, current_col);
            if (pressed) {
                if ((analog_raw_matrix[row_index] & row_mask) == 0)
                    changed = true;

                if (debouce_times == ANALOG_DEBOUCE_TIME) {
                    row_value |= (0x01 << row_index);
                } else {
                    row_value_recheck |= (0x01 << row_index);
                }
            } else if (analog_raw_matrix[row_index] & row_mask) {
                changed = true;
            }
        }

        if (debouce_times != ANALOG_DEBOUCE_TIME && row_value != row_value_recheck) {
            // Clear state when bounce occurs
            changed = false;
        }

    } while (--debouce_times && changed);

    if (changed) {
        matrix_changed = true;
        for (uint8_t row_index = 0; row_index < MATRIX_ROWS; row_index++) {
            if (row_value & (0x01 << row_index)) {
                if ((analog_raw_matrix[row_index] & row_shifter) == 0)
                    changed_matrix[row_index] |= row_shifter; // Mark changed matrix position
                analog_raw_matrix[row_index] |= row_shifter;  // Update matrix
            } else {
                if ((analog_raw_matrix[row_index] & row_shifter))
                    changed_matrix[row_index] |= row_shifter;
                analog_raw_matrix[row_index] &= ~row_shifter;
            }
        }
    }
}

void matrix_init_custom(void)
{
    // Value of initial ADC seems abnormal, scan to skip/drop i
    for (uint8_t i = 0; i < MATRIX_ROWS; i++)
        for (uint8_t current_col = 0; current_col < MATRIX_COLS; current_col++) {
            matrix_read_rows_on_col(current_col, 0);
        }

    for (uint8_t i = 0; i < MATRIX_ROWS; i++) {
        analog_raw_matrix[i] = 0;
        changed_matrix[i] = 0;
    }

    analog_matrix_init();
}

bool matrix_scan_custom(matrix_row_t current_matrix[])
{
    matrix_row_t last_raw_matrix[MATRIX_ROWS];

    memcpy(last_raw_matrix, raw_matrix, sizeof(raw_matrix));
    memcpy(virtual_matrix, matrix, sizeof(matrix));
    memset(changed_matrix, 0, sizeof(changed_matrix));
    matrix_changed = false;

    // Set col, read rows
    matrix_row_t row_shifter = MATRIX_ROW_SHIFTER;
    for (uint8_t current_col = 0; current_col < MATRIX_COLS; current_col++, row_shifter <<= 1) {
        matrix_read_rows_on_col(current_col, row_shifter);
    }

    analog_matrix_task();
    extern matrix_row_t analog_matrix_mask[];
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        raw_matrix[row] &= analog_matrix_mask[row];
        /* DKR/Turbo keys are reported via direct register_code()/unregister_code()
        * from dkr_action() and repeat_task(); they must NOT also flow through the
        * matrix -> action_exec() path or the key would be reported twice (once
        * synchronously from dkr_action's first tap and once again from the matrix
        * event when raw_matrix |= repeat_matrix sets the bit). The repeat_matrix
        * stays in virtual_matrix below for LED / SOCD visibility only. */
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t rgb_aux_matrix = game_controller_matrix[row] | okmc_matrix[row];
#ifdef REPEAT_KEY_ENABLE
        rgb_aux_matrix |= repeat_matrix[row];
#endif
        virtual_matrix[row] |= rgb_aux_matrix;

        /* DKS/PDO, game-controller (including XInput), and DKR/Turbo keys do
        * not enter the normal matrix event path.  Feed only their physical
        * state transitions to RGB so reactive effects still see the key,
        * without sending a duplicate keyboard action. */
        matrix_row_t rgb_changes = rgb_aux_matrix ^ rgb_aux_matrix_last[row];
        matrix_row_t col_mask = 1;
        for (uint8_t col = 0; col < MATRIX_COLS; col++, col_mask <<= 1) {
            if (rgb_changes & col_mask) {
                process_rgb_matrix(row, col, rgb_aux_matrix & col_mask);
            }
        }
        rgb_aux_matrix_last[row] = rgb_aux_matrix;
    }
#if (NUM_ENCODERS > 0)
    last_raw_matrix[ENCODER_ROW_INDEX] &= ~(1 << ENCODER_COL_INDEX);
#endif
    bool changed = memcmp(raw_matrix, last_raw_matrix, sizeof(last_raw_matrix)) != 0;
    //changed = debounce(raw_matrix, matrix, MATRIX_ROWS, changed);

    //    matrix_scan_kb();

    return matrix_changed | changed;
}
