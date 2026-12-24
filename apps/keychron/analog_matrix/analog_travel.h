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

#include "analog_matrix.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    uint8_t row_idx;
    uint8_t col_idx;
    uint16_t dead_val;
} top_dead_travel_param;

extern top_dead_travel_param top_dead_key;
uint16_t hall_curve_polynomial_ciyupro(uint16_t x);
uint16_t hall_curve_polynomial_gaote(uint16_t x);
uint16_t hall_curve_polynomial_wanciwang(uint16_t x);
uint16_t hall_curve_polynomial_yulong(uint16_t x);
uint16_t hall_curve_polynomial_baima(uint16_t x);
uint16_t hall_curve_polynomial_gaote_005RT(uint16_t x);
uint16_t hall_curve_polynomial_ciyupro_005RT(uint16_t x);
uint16_t hall_curve_polynomial_wanciwang_005RT(uint16_t x);
uint16_t hall_curve_polynomial_yulong_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_ciyupro(uint16_t x);
uint16_t tmr_curve_polynomial_gaote(uint16_t x);
uint16_t tmr_curve_polynomial_ciyu_gaming(uint16_t x);
uint16_t tmr_curve_polynomial_wanciwang(uint16_t x);
uint16_t tmr_curve_polynomial_yulong(uint16_t x);
uint16_t side_tmr_curve_polynomial_gaote(uint16_t x);
uint16_t tmr_curve_polynomial_gaote_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_yulong_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_wanciwang_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_ciyugaming_005RT(uint16_t x);
uint16_t hall_curve_polynomial_baima_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_gaote_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_ciyu_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_wanciwang_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_yulong_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_baima_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_gaote_1_005RT(uint16_t x);
uint16_t curve_polynomial_ihsw1_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_gaote_1_addpad_005RT(uint16_t x);
uint16_t hall_curve_polynomial_baibing_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_banana_005RT(uint16_t x);
uint16_t cy101_curve_polynomial_xingtong_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_xingtong_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_hongzhou_005RT(uint16_t x);
uint16_t tmr_curve_polynomial_banana_qingning_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_xingtong_addpad_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_ciyu_addpad_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_wanciwang_addpad_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_yulong_addpad_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_qingning_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_ciyu_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_lanbing_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_xingtong_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_wanciwang_005RT(uint16_t x);
uint16_t cy101_3p4v_curve_polynomial_yulong_005RT(uint16_t x);

uint16_t convert_to_travel(uint8_t index, uint8_t row, uint8_t col, uint16_t value, calibrated_value_t *cal_val);
void analog_traval_init(uint8_t index, uint16_t *zero_val, uint16_t *full_val, switch_param_t *sw_dat);
float full_travel_calc(uint16_t full_val, uint8_t index);

#ifdef __cplusplus
}
#endif