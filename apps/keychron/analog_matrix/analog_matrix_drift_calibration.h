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

#pragma once

#include "analog_matrix.h"

#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TIMEOUT
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TIMEOUT 30000 // Delay before idle drift calibration, in milliseconds.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MAX_DELTA 2000 // Reject candidate offsets beyond this ADC delta.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_DELTA
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_DELTA 120 // Ignore offsets smaller than this ADC delta.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_KEY_COUNT
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_KEY_COUNT 5 // Minimum number of candidate keys required for calibration.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_COUNT
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_COUNT 8 // Number of samples used to estimate the offset.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TRAVEL_THRESHOLD
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TRAVEL_THRESHOLD 100 // Skip drift calibration above this travel threshold.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_MAX_SPREAD
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_SAMPLE_MAX_SPREAD ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_MIN_DELTA
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_KEY_IDLE_TIMEOUT
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_KEY_IDLE_TIMEOUT 100 // Time a resting key must stay idle before sampling, in milliseconds.
#endif

#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_INTERVAL
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_INTERVAL 30 // Interval between validation samples, in milliseconds.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_RETRY_INTERVAL
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_RETRY_INTERVAL 100 // Delay before retrying validation, in milliseconds.
#endif
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_MAX_SPREAD
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_VALIDATION_MAX_SPREAD 30 // Require the ADC spread to be below this limit.
#endif

void analog_matrix_drift_calibration_reset(void);
void analog_matrix_drift_calibration_task(bool enabled, const matrix_row_t mask[MATRIX_ROWS],
                                          const matrix_row_t resting[MATRIX_ROWS],
                                          const uint16_t values[MATRIX_ROWS][MATRIX_COLS],
                                          calibrated_value_t calibrated_values[MATRIX_ROWS][MATRIX_COLS],
                                          const calibrated_value_t saved_calibrated_values[MATRIX_ROWS][MATRIX_COLS]);
bool analog_matrix_drift_calibration_take_refresh(uint8_t row, uint8_t col);
#endif
