/* Copyright 2025 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "analog_matrix_drift_calibration.h"
#include "timer.h"
#include <string.h>

#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
#define ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT 3

/* Place the large sampling buffers in ILM (the .fast / ramfunc region)
 * instead of the tightly-packed DLM, where the data, RTOS thread stacks,
 * heap and stack all live. ILM is otherwise nearly empty and is not used by
 * USB/ADC DMA (that is AHB_SRAM), so this frees ~2KB of DLM headroom without
 * touching the DMA pool. These buffers are not DMA'd and only CPU-accessed. */
#ifndef DRIFT_CALIBRATION_RAM_SECTION
#define DRIFT_CALIBRATION_RAM_SECTION __attribute__((section(".fast"), aligned(4)))
#endif

typedef struct {
    uint32_t idle_timer;
    uint32_t sample_sums[MATRIX_ROWS][MATRIX_COLS];
    uint32_t key_active_timer[MATRIX_ROWS][MATRIX_COLS];
    uint16_t sample_min[MATRIX_ROWS][MATRIX_COLS];
    uint16_t sample_max[MATRIX_ROWS][MATRIX_COLS];
    matrix_row_t eligible[MATRIX_ROWS];
    uint8_t sample_count;
} drift_calibration_t;

static drift_calibration_t drift_calibration;
static matrix_row_t refresh_matrix[MATRIX_ROWS];
static struct {
    uint32_t timer;
    uint16_t values[ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT][MATRIX_ROWS][MATRIX_COLS];
    uint16_t result[MATRIX_ROWS][MATRIX_COLS];
    matrix_row_t candidates[MATRIX_ROWS];
    matrix_row_t sample_valid[ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT][MATRIX_ROWS];
    matrix_row_t valid[MATRIX_ROWS];
    matrix_row_t retry[MATRIX_ROWS];
    uint8_t round;
    bool active;
    bool retrying;
} drift_validation;

static void drift_calibration_finish(void)
{
    memset(drift_calibration.sample_sums, 0, sizeof(drift_calibration.sample_sums));
    memset(drift_calibration.eligible, 0, sizeof(drift_calibration.eligible));
    drift_calibration.sample_count = 0;
}

static bool drift_calibration_collect(bool enabled, const matrix_row_t mask[MATRIX_ROWS],
                                      const matrix_row_t resting[MATRIX_ROWS],
                                      const uint16_t values[MATRIX_ROWS][MATRIX_COLS],
                                      const calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS],
                                      const calibrated_value_t saved_calibrated_values[MATRIX_ROWS][MATRIX_COLS])
{
    if (!enabled) {
        drift_calibration.idle_timer = timer_read32();
        drift_calibration_finish();
        return false;
    }

    if (drift_calibration.idle_timer == 0)
        drift_calibration.idle_timer = timer_read32();
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t bit = (matrix_row_t)1U << col;
            if ((mask[row] & bit) && (resting[row] & bit) == 0)
                drift_calibration.key_active_timer[row][col] = timer_read32();
        }
    }
    if (timer_elapsed32(drift_calibration.idle_timer) < ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TIMEOUT) {
        return false;
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        if (drift_calibration.sample_count == 0)
            drift_calibration.eligible[row] = mask[row];
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t bit = (matrix_row_t)1U << col;
            if ((drift_calibration.eligible[row] & bit) == 0)
                continue;
            if ((resting[row] & bit) == 0 || (drift_calibration.key_active_timer[row][col] &&
                                              timer_elapsed32(drift_calibration.key_active_timer[row][col]) <
                                                  ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_KEY_IDLE_TIMEOUT)) {
                drift_calibration.eligible[row] &= ~bit;
                continue;
            }

            if (drift_calibration.sample_count == 0)
                drift_calibration.sample_min[row][col] = drift_calibration.sample_max[row][col] = values[row][col];
            if (values[row][col] < drift_calibration.sample_min[row][col])
                drift_calibration.sample_min[row][col] = values[row][col];
            if (values[row][col] > drift_calibration.sample_max[row][col])
                drift_calibration.sample_max[row][col] = values[row][col];
            if (drift_calibration.sample_max[row][col] - drift_calibration.sample_min[row][col] >
                ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_MAX_SPREAD) {
                drift_calibration.eligible[row] &= ~bit;
                continue;
            }
            drift_calibration.sample_sums[row][col] += values[row][col];
        }
    }

    if (++drift_calibration.sample_count < ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_COUNT)
        return false;
    drift_calibration.idle_timer = timer_read32();

    uint16_t positive_drift_key_count = 0;
    uint16_t negative_drift_key_count = 0;
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t bit = (matrix_row_t)1U << col;
            if ((drift_calibration.eligible[row] & bit) == 0)
                continue;

            drift_calibration.sample_sums[row][col] /= ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_COUNT;
            int32_t zero = (int32_t)drift_calibration.sample_sums[row][col] - ZERO_TRAVEL_DEAD_ZONE;
            int32_t delta = zero - calibrated_values[row][col].zero_travel;
            int32_t full = (int32_t)calibrated_values[row][col].full_travel + delta;
            int32_t saved_delta = zero - saved_calibrated_values[row][col].zero_travel;
            int32_t max_saved_delta = ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA * 3;

            if (delta < -ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA ||
                delta > ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA || saved_delta < -max_saved_delta ||
                saved_delta > max_saved_delta || zero < VALID_ANALOG_RAW_VALUE_MIN ||
                zero > VALID_ANALOG_RAW_VALUE_MAX || full < VALID_ANALOG_RAW_VALUE_MIN ||
                full > VALID_ANALOG_RAW_VALUE_MAX || zero <= full) {
                drift_calibration.eligible[row] &= ~bit;
                continue;
            }

            if (delta < -ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_DELTA) {
                negative_drift_key_count++;
            } else if (delta > ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_DELTA) {
                positive_drift_key_count++;
            } else if (delta == 0) {
                drift_calibration.eligible[row] &= ~bit;
            }
        }
    }

    bool update = positive_drift_key_count >= ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_KEY_COUNT ||
                  negative_drift_key_count >= ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_KEY_COUNT;
    if (!update)
        drift_calibration_finish();
    return update;
}

static bool
drift_calibration_candidate_valid(uint8_t row, uint8_t col, int32_t zero,
                                  const calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS],
                                  const calibrated_value_t saved_calibrated_values[MATRIX_ROWS][MATRIX_COLS])
{
    int32_t delta = zero - calibrated_values[row][col].zero_travel;
    int32_t full = (int32_t)calibrated_values[row][col].full_travel + delta;
    int32_t saved_delta = zero - saved_calibrated_values[row][col].zero_travel;
    int32_t max_saved_delta = ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA * 3;

    return delta >= -ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA &&
           delta <= ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA && saved_delta >= -max_saved_delta &&
           saved_delta <= max_saved_delta && zero >= VALID_ANALOG_RAW_VALUE_MIN && zero <= VALID_ANALOG_RAW_VALUE_MAX &&
           full >= VALID_ANALOG_RAW_VALUE_MIN && full <= VALID_ANALOG_RAW_VALUE_MAX && zero > full;
}

static bool drift_calibration_validation_window(uint8_t row, uint8_t col)
{
    matrix_row_t bit = (matrix_row_t)1U << col;
    for (uint8_t slot = 0; slot < ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT; slot++) {
        if ((drift_validation.sample_valid[slot][row] & bit) == 0)
            return false;
    }

    uint16_t min = drift_validation.values[0][row][col];
    uint16_t max = min;
    uint32_t sum = min;
    for (uint8_t slot = 1; slot < ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT; slot++) {
        uint16_t value = drift_validation.values[slot][row][col];
        if (value < min)
            min = value;
        if (value > max)
            max = value;
        sum += value;
    }
    if (max - min >= ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_MAX_SPREAD)
        return false;

    drift_validation.result[row][col] = sum / ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT;
    return true;
}

static void drift_calibration_validation_finish(calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS])
{
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t bit = (matrix_row_t)1U << col;
            if ((drift_validation.valid[row] & bit) == 0)
                continue;

            int32_t zero = drift_validation.result[row][col];
            int32_t delta = zero - calibrated_values[row][col].zero_travel;
            calibrated_values[row][col].zero_travel = zero;
            calibrated_values[row][col].full_travel = (int32_t)calibrated_values[row][col].full_travel + delta;
            refresh_matrix[row] |= bit;
        }
    }

    memset(&drift_validation, 0, sizeof(drift_validation));
    drift_calibration_finish();
    drift_calibration.idle_timer = timer_read32();
}

static void
drift_calibration_validation_task(const matrix_row_t resting[MATRIX_ROWS],
                                  const uint16_t values[MATRIX_ROWS][MATRIX_COLS],
                                  calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS],
                                  const calibrated_value_t saved_calibrated_values[MATRIX_ROWS][MATRIX_COLS])
{
    uint32_t interval = drift_validation.retrying && drift_validation.round == 0
                            ? ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_RETRY_INTERVAL
                            : ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_INTERVAL;
    if (timer_elapsed32(drift_validation.timer) < interval)
        return;

    uint8_t slot = drift_validation.round;
    memset(drift_validation.sample_valid[slot], 0, sizeof(drift_validation.sample_valid[slot]));
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t sampling =
            drift_validation.retrying ? drift_validation.retry[row] : drift_validation.candidates[row];
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t bit = (matrix_row_t)1U << col;
            if ((sampling & bit) == 0 || (resting[row] & bit) == 0)
                continue;

            int32_t zero = (int32_t)values[row][col] - ZERO_TRAVEL_DEAD_ZONE;
            if (!drift_calibration_candidate_valid(row, col, zero, calibrated_values, saved_calibrated_values))
                continue;

            drift_validation.values[slot][row][col] = zero;
            drift_validation.sample_valid[slot][row] |= bit;
        }
    }

    drift_validation.round++;
    drift_validation.timer = timer_read32();
    if (drift_validation.round < ZERO_TRAVEL_DRIFT_VALIDATION_SAMPLE_COUNT)
        return;

    if (!drift_validation.retrying) {
        bool retry = false;
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                matrix_row_t bit = (matrix_row_t)1U << col;
                if ((drift_validation.candidates[row] & bit) == 0)
                    continue;
                if (drift_calibration_validation_window(row, col)) {
                    drift_validation.valid[row] |= bit;
                } else {
                    drift_validation.retry[row] |= bit;
                    retry = true;
                }
            }
        }
        if (retry) {
            drift_validation.retrying = true;
            drift_validation.round = 0;
            memset(drift_validation.sample_valid, 0, sizeof(drift_validation.sample_valid));
            return;
        }
    } else {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                matrix_row_t bit = (matrix_row_t)1U << col;
                if ((drift_validation.retry[row] & bit) && drift_calibration_validation_window(row, col)) {
                    drift_validation.valid[row] |= bit;
                }
            }
        }
    }

    drift_calibration_validation_finish(calibrated_values);
}

void analog_matrix_drift_calibration_reset(void)
{
    memset(&drift_calibration, 0, sizeof(drift_calibration));
    memset(&drift_validation, 0, sizeof(drift_validation));
    memset(refresh_matrix, 0, sizeof(refresh_matrix));
}

void analog_matrix_drift_calibration_task(bool enabled, const matrix_row_t mask[MATRIX_ROWS],
                                          const matrix_row_t resting[MATRIX_ROWS],
                                          const uint16_t values[MATRIX_ROWS][MATRIX_COLS],
                                          calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS],
                                          const calibrated_value_t saved_calibrated_values[MATRIX_ROWS][MATRIX_COLS])
{
    if (!enabled) {
        memset(&drift_validation, 0, sizeof(drift_validation));
    } else if (drift_validation.active) {
        drift_calibration_validation_task(resting, values, calibrated_values, saved_calibrated_values);
        return;
    }

    if (!drift_calibration_collect(enabled, mask, resting, values, calibrated_values, saved_calibrated_values))
        return;

    drift_validation.active = true;
    drift_validation.timer = timer_read32();
    memcpy(drift_validation.candidates, drift_calibration.eligible, sizeof(drift_validation.candidates));
    drift_calibration_finish();
}

bool analog_matrix_drift_calibration_take_refresh(uint8_t row, uint8_t col)
{
    matrix_row_t bit = (matrix_row_t)1U << col;
    bool refresh = (refresh_matrix[row] & bit) != 0;
    refresh_matrix[row] &= ~bit;
    return refresh;
}
#endif
