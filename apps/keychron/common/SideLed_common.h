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

#include "rgb_matrix_types.h"

#include "chyt_3810.h"
#ifndef SIDE_RGB_MATRIX_HUE_STEP
#define SIDE_RGB_MATRIX_HUE_STEP 8
#endif
#ifndef SIDE_RGB_MATRIX_VAL_STEP
#define SIDE_RGB_MATRIX_VAL_STEP 8
#endif
#ifndef SIDE_RGB_MATRIX_SPD_STEP
#define SIDE_RGB_MATRIX_SPD_STEP 1
#endif
#ifndef SIDE_RGB_MATRIX_MAX_SPD
#define SIDE_RGB_MATRIX_MAX_SPD 14
#endif

//#  define SIDE_RGB_MATRIX_EFFECT_MAX 4
#define SIDE_RGB_MATRIX_MOD_STEP 1
#define SIDE_RGB_MATRIX_LED_FLUSH_LIMIT 8 //16

#ifdef SIDE_LED_USE_RGB_MATRIX
enum { led_close = 0, Solid, breathing, cycle_all, cycle_left_right, SIDE_RGB_MATRIX_EFFECT_MAX };
#else
enum { led_close = 0, Solid, breathing, cycle_hue, horse_race_hue, SIDE_RGB_MATRIX_EFFECT_MAX };
#endif
/*
#ifndef SIDE_EECONFIG_RGB_MATRIX
#define SIDE_EECONFIG_RGB_MATRIX  EECONFIG_KB_DATABLOCK
#endif
#if EECONFIG_KB_DATA_SIZE >=8
EECONFIG_DEBOUNCE_HELPER(side_rgb_matrix, SIDE_EECONFIG_RGB_MATRIX, side_rgb_matrix_config);
#else
	#error "EECONFIG_KB_DATA_SIZE < 8"
#endif
*/
#if !defined(SIDE_RGB_MATRIX_DEFAULT_HUE)
#define SIDE_RGB_MATRIX_DEFAULT_HUE 0
#endif

#if !defined(SIDE_RGB_MATRIX_DEFAULT_SAT)
#define SIDE_RGB_MATRIX_DEFAULT_SAT 255
#endif

#if !defined(SIDE_RGB_MATRIX_DEFAULT_VAL)
#define SIDE_RGB_MATRIX_DEFAULT_VAL 55
#endif

#if !defined(SIDE_RGB_MATRIX_DEFAULT_SPD)
#ifdef SIDE_LED_USE_RGB_MATRIX
#define SIDE_RGB_MATRIX_DEFAULT_SPD 127
#else
#define SIDE_RGB_MATRIX_DEFAULT_SPD 8
#endif
#endif

#define SIDE_LED_FLAG_ALL  11
#define SIDE_LED_FLAG_NONE 0x00

extern void chyt3810_init(void);
extern bool side_empty_voltage_flag;
extern bool s_init;
//bool side_enter_sleep=false;
///////////////////////////////////////////////////
#if !defined(SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS)
#define SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS 55
#endif
void side_rgb_matrix_sethsv_eeprom_helper(uint16_t hue, uint8_t sat, uint8_t val, bool write_to_eeprom);
void side_rgb_matrix_sethsv_noeeprom(uint16_t hue, uint8_t sat, uint8_t val);
//HSV         rgb_matrix_get_hsv(void);
uint8_t side_rgb_matrix_get_hue(void);
uint8_t side_rgb_matrix_get_sat(void);
uint8_t side_rgb_matrix_get_val(void);
void eeconfig_update_side_rgb_matrix(void);
void side_rgb_matrix_mode_noeeprom(uint8_t mode);
void side_rgb_matrix_config_temp_get(void);
void side_rgb_matrix_color_sethsv_noeeprom(uint16_t hue, uint8_t sat, uint8_t val);
uint8_t side_rgb_matrix_get_mode(void);
void side_led_task(void);
void side_rgb_matrix_driver_shutdown(void);
void side_rgb_matrix_driver_exit_shutdown_suspend(void);
uint8_t side_rgb_matrix_get_speed(void);
void side_rgb_matrix_set_speed_noeeprom(uint8_t speed);
void side_rgb_matrix_speed_noeeprom(uint8_t speed);
void side_rgb_matrix_command(uint8_t *data, uint8_t length);
