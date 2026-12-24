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

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "matrix.h"
#include "keycode.h"
#include "analog_matrix_eeconfig.h"
#include "analog_matrix_type.h"

typedef struct {
    uint16_t ref_zero_val;
    uint16_t ref_full_val;
    uint16_t full_travel_unit; // Full travel in the selected switch curve's units.
    uint16_t btm_dead_travel;
    uint16_t game_btn_dead_val;
    uint16_t normal_btn_dead_val;
    uint16_t (*polynomial)(uint16_t travel);
} curve_param_t;

typedef struct {
    uint8_t index;            // Switch curve index.
    uint16_t zero_travel;     // Default ADC reading at zero travel.
    uint16_t default_range;   // Default ADC span over the full stroke.
    uint16_t min_value;       // Lower bound of valid ADC readings.
    uint16_t max_value;       // Upper bound of valid ADC readings.
    curve_param_t curve_data; // ADC-to-travel curve parameters.
} switch_param_t;

#ifdef TRAVEL_UNIT_005
#define TRAVEL_UNIT      3 //1-0.1mm 2-0.01mm 3-0.001mm(005)
#else
#define TRAVEL_UNIT      2 //1-0.1mm 2-0.01mm
#endif

/* Derived scale factors for 005 mode */
#if (TRAVEL_UNIT == 3)
#define TRAVEL_UNIT_DIVISOR   100   // divider for travel normalization
#define TRAVEL_UNIT_OKMC_SCALE 10 // multiplier for OKMC travel configs
#else
#define TRAVEL_UNIT_DIVISOR   10
#define TRAVEL_UNIT_OKMC_SCALE 1
#endif

#ifndef BTM_DEAD_TRAVAL
#define BTM_DEAD_TRAVAL         0 // Default bottom dead zone.
#endif

#ifndef DEFAULT_ACTUATION_POINT
#if (TRAVEL_UNIT == 3)
#define DEFAULT_ACTUATION_POINT 1700 //1.7mm (005 mode: 0.001mm unit)
#else
#define DEFAULT_ACTUATION_POINT 170 //1.7mm (0.01mm unit)
#endif
#endif

#ifndef DEFAULT_RAPID_TRIGGER_SENSITIVITY
#if (TRAVEL_UNIT == 3)
#define DEFAULT_RAPID_TRIGGER_SENSITIVITY 350
#else
#define DEFAULT_RAPID_TRIGGER_SENSITIVITY 35
#endif
#endif

#ifndef STATIC_HYSTERESIS
#define STATIC_HYSTERESIS 5
#endif

#ifndef RAPID_TRIGGER_TICK
#define RAPID_TRIGGER_TICK 10
#endif

#ifndef MIN_ACTUATION
#define MIN_ACTUATION 50
#endif

#ifndef ZERO_TRAVEL_DEAD_ZONE
#define ZERO_TRAVEL_DEAD_ZONE 120
#endif

/* Valid raw ADC window used by the zero-travel drift calibration module.
 * The bounds are intentionally loose so they fit every switch profile; the
 * module's per-key delta checks provide the real validation. Boards may
 * override these if a tighter window is desired. */
#ifndef VALID_ANALOG_RAW_VALUE_MIN
#define VALID_ANALOG_RAW_VALUE_MIN 3000
#endif
#ifndef VALID_ANALOG_RAW_VALUE_MAX
#define VALID_ANALOG_RAW_VALUE_MAX 65000
#endif

/* Temperature-drift (zero-travel) calibration is enabled by default. Define
 * ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_DISABLE to turn it off. */
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_DISABLE
#ifndef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
#endif
#endif

#ifndef MIN_VALID_ZERO_TRAVEL_VALUE
#define MIN_VALID_ZERO_TRAVEL_VALUE (switch_data[switch_index].zero_travel - switch_data[switch_index].default_range / 2)
#endif

#ifndef ZERO_TRAVEL_VALID_RANGE
#define ZERO_TRAVEL_VALID_RANGE 0
#endif

#ifndef BOTTOM_DEAD_ZONE
#if (TRAVEL_UNIT == 3)
#define BOTTOM_DEAD_ZONE 3500
#else
#define BOTTOM_DEAD_ZONE 350
#endif
#endif

#ifndef BOTTOM_JITTER
#define BOTTOM_JITTER 0
#endif

#define TRAVEL_SCALE 5

#ifndef ANALOG_DEBOUCE_TIME
#define ANALOG_DEBOUCE_TIME 3
#endif

#ifndef REF_ZERO_TRAVEL
#define REF_ZERO_TRAVEL 45160
#endif
#ifndef REF_FULL_TRAVEL
#define REF_FULL_TRAVEL 13651
#endif
#ifndef TRAVEL_MIN_VAR
#define TRAVEL_MIN_VAR    80 // Minimum ADC delta in counts.
#endif
// Threshold value when the magnet switch is not installed
#ifndef ABNORMAL_ANALOG_RAW_THRESHOLD_VALUE
#define ABNORMAL_ANALOG_RAW_THRESHOLD_VALUE 3250 //max abnormal value
#endif

//
#ifndef AUTO_CALIB_FULL_TRAVEL_THRESHOLD_VALUE
#define AUTO_CALIB_FULL_TRAVEL_THRESHOLD_VALUE (DEFAULT_ZERO_TRAVEL_VALUE - DEFAULT_FULL_RANGE + 100)
#endif

#ifndef AUTO_CALIB_ZERO_TRAVEL_JITTER_VALUE
#define AUTO_CALIB_ZERO_TRAVEL_JITTER_VALUE 500
#endif

#ifndef AUTO_CALIB_FULL_TRAVEL_JITTER_VALUE
#define AUTO_CALIB_FULL_TRAVEL_JITTER_VALUE 1000
#endif

#ifndef AUTO_CALIB_ZERO_TRAVEL_THRESHOLD_VALUE
#define AUTO_CALIB_ZERO_TRAVEL_THRESHOLD_VALUE (DEFAULT_FULL_RANGE - AUTO_CALIB_FULL_TRAVEL_JITTER_VALUE)
#endif

#ifndef AUTO_CALIB_VALID_RELASING_TIME
#define AUTO_CALIB_VALID_RELASING_TIME 1000
#endif

#ifndef SWITCHS_ID_NUM
#define SWITCHS_ID_NUM              3
#endif

extern switch_param_t switch_data[SWITCHS_ID_NUM];

uint8_t switch_index_get(void);
void switch_index_reset(void);
uint16_t analog_matrix_get_travel(uint8_t row, uint8_t col);
void analog_matrix_init(void);
void analog_matrix_eeconfig_init(void);
bool update_raw_value(uint8_t row, uint8_t col, uint16_t value);
void update_travel_configs(void);
void update_key_config(uint8_t row, uint8_t col);

void analog_matrix_set_mins(uint16_t *min);
void analog_matrix_set_maxs(uint16_t *max);

uint8_t analog_matrix_get_key_mode(uint8_t row, uint8_t col);
bool analog_matrix_get_key_state(uint8_t row, uint8_t col);
bool analog_matrix_calibrating(void);
bool profile_select(uint8_t profile_index, bool indication);
void analog_matrix_rx(uint8_t *data, uint8_t length);
void analog_matrix_task(void);
void analog_matrix_indicator(void);
void update_scale_factors(void);
void analog_matrix_factory_reset(void);
matrix_row_t analog_matrix_get_row(uint8_t row);