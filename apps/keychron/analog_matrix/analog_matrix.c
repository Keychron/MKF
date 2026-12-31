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

#include "eeconfig.h"
#include "eeprom_he.h"
#include "eeprom.h"
#include "timer.h"
#include "rgb_matrix.h"
#include "matrix.h"
#include "analog_matrix.h"
#include "keychron_tap_dance.h"
#ifdef MACRO_REPEAT_ENABLE
#include "macro_repeat.h"
#endif
#include "interface.h"
#include "eemap.h"
#include <limits.h>
#include <stdio.h>
#include "profile.h"
#include "game_controller_common.h"
#include "analog_travel.h"
#include "stdlib.h"
#include "log.h"
#include "config.h"
#include "eemap.h"
#include "analog_matrix_eeconfig.h"
#include "analog_matrix_drift_calibration.h"

#ifndef CAL_SAMPL_CNT
#define CAL_SAMPL_CNT 8
#endif

#define COUNT_SET_BITS(x) __builtin_popcount((uint32_t)(x))

_Static_assert(COUNT_SET_BITS(SUPPORT_SWITCHS) == SWITCHS_ID_NUM,
               "Mismatch between SUPPORT_SWITCHS and SWITCHS_ID_NUM");

#if (SWITCHS_ID_NUM == 1)
/* Single-axis configuration */
switch_param_t switch_data[SWITCHS_ID_NUM] = {{
    //SW0
    .index = 0,
    .zero_travel = SW0_ZERO_TRAVEL,
    .default_range = SW0_DEFAULT_RANGE,
    .min_value = SW0_MIN_VALUE,
    .max_value = SW0_MAX_VALUE,
    .curve_data = {.ref_zero_val = SW0_REF_ZERO_VAL,
                   .ref_full_val = SW0_REF_FULL_VAL,
                   .full_travel_unit = SW0_FULL_TRAVEL_UNIT,
                   .btm_dead_travel = SW0_BTM_DEAD_TRAVEL,
                   .game_btn_dead_val = SW0_GAME_BTN_DEAD_VAL,
                   .normal_btn_dead_val = SW0_NORMAL_BTN_DEAD_VAL,
                   .polynomial = SW0_POLYNOMIAL},
}};
#elif (SWITCHS_ID_NUM == 2)
/* Two-axis configuration */
switch_param_t switch_data[SWITCHS_ID_NUM] = {{
                                                  //SW0
                                                  .index = 0,
                                                  .zero_travel = SW0_ZERO_TRAVEL,
                                                  .default_range = SW0_DEFAULT_RANGE,
                                                  .min_value = SW0_MIN_VALUE,
                                                  .max_value = SW0_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW0_REF_ZERO_VAL,
                                                                 .ref_full_val = SW0_REF_FULL_VAL,
                                                                 .full_travel_unit = SW0_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW0_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW0_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW0_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW0_POLYNOMIAL},
                                              },
                                              {
                                                  //SW1
                                                  .index = 1,
                                                  .zero_travel = SW1_ZERO_TRAVEL,
                                                  .default_range = SW1_DEFAULT_RANGE,
                                                  .min_value = SW1_MIN_VALUE,
                                                  .max_value = SW1_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW1_REF_ZERO_VAL,
                                                                 .ref_full_val = SW1_REF_FULL_VAL,
                                                                 .full_travel_unit = SW1_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW1_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW1_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW1_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW1_POLYNOMIAL},
                                              }};
#elif (SWITCHS_ID_NUM == 4)
/* Three-axis configuration */
switch_param_t switch_data[SWITCHS_ID_NUM] = {{
                                                  // SW0 - Gaote
                                                  .index = 0,
                                                  .zero_travel = SW0_ZERO_TRAVEL,
                                                  .default_range = SW0_DEFAULT_RANGE,
                                                  .min_value = SW0_MIN_VALUE,
                                                  .max_value = SW0_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW0_REF_ZERO_VAL,
                                                                 .ref_full_val = SW0_REF_FULL_VAL,
                                                                 .full_travel_unit = SW0_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW0_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW0_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW0_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW0_POLYNOMIAL},
                                              },
                                              {
                                                  // SW1 - Ciyu Gaming
                                                  .index = 1,
                                                  .zero_travel = SW1_ZERO_TRAVEL,
                                                  .default_range = SW1_DEFAULT_RANGE,
                                                  .min_value = SW1_MIN_VALUE,
                                                  .max_value = SW1_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW1_REF_ZERO_VAL,
                                                                 .ref_full_val = SW1_REF_FULL_VAL,
                                                                 .full_travel_unit = SW1_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW1_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW1_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW1_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW1_POLYNOMIAL},
                                              },
                                              {
                                                  // SW2 - Wanciwang
                                                  .index = 2,
                                                  .zero_travel = SW2_ZERO_TRAVEL,
                                                  .default_range = SW2_DEFAULT_RANGE,
                                                  .min_value = SW2_MIN_VALUE,
                                                  .max_value = SW2_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW2_REF_ZERO_VAL,
                                                                 .ref_full_val = SW2_REF_FULL_VAL,
                                                                 .full_travel_unit = SW2_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW2_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW2_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW2_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW2_POLYNOMIAL},
                                              },
                                              {
                                                  // SW3 - Yulong
                                                  .index = 3,
                                                  .zero_travel = SW3_ZERO_TRAVEL,
                                                  .default_range = SW3_DEFAULT_RANGE,
                                                  .min_value = SW3_MIN_VALUE,
                                                  .max_value = SW3_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW3_REF_ZERO_VAL,
                                                                 .ref_full_val = SW3_REF_FULL_VAL,
                                                                 .full_travel_unit = SW3_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW3_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW3_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW3_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW3_POLYNOMIAL},
                                              }};
#elif (SWITCHS_ID_NUM == 5)
/* Five-axis configuration */
switch_param_t switch_data[SWITCHS_ID_NUM] = {{
                                                  //SW0
                                                  .index = 0,
                                                  .zero_travel = SW0_ZERO_TRAVEL,
                                                  .default_range = SW0_DEFAULT_RANGE,
                                                  .min_value = SW0_MIN_VALUE,
                                                  .max_value = SW0_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW0_REF_ZERO_VAL,
                                                                 .ref_full_val = SW0_REF_FULL_VAL,
                                                                 .full_travel_unit = SW0_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW0_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW0_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW0_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW0_POLYNOMIAL},
                                              },
                                              {
                                                  //SW1
                                                  .index = 1,
                                                  .zero_travel = SW1_ZERO_TRAVEL,
                                                  .default_range = SW1_DEFAULT_RANGE,
                                                  .min_value = SW1_MIN_VALUE,
                                                  .max_value = SW1_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW1_REF_ZERO_VAL,
                                                                 .ref_full_val = SW1_REF_FULL_VAL,
                                                                 .full_travel_unit = SW1_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW1_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW1_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW1_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW1_POLYNOMIAL},
                                              },
                                              {
                                                  //SW2
                                                  .index = 2,
                                                  .zero_travel = SW2_ZERO_TRAVEL,
                                                  .default_range = SW2_DEFAULT_RANGE,
                                                  .min_value = SW2_MIN_VALUE,
                                                  .max_value = SW2_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW2_REF_ZERO_VAL,
                                                                 .ref_full_val = SW2_REF_FULL_VAL,
                                                                 .full_travel_unit = SW2_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW2_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW2_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW2_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW2_POLYNOMIAL},
                                              },
                                              {
                                                  //SW3
                                                  .index = 3,
                                                  .zero_travel = SW3_ZERO_TRAVEL,
                                                  .default_range = SW3_DEFAULT_RANGE,
                                                  .min_value = SW3_MIN_VALUE,
                                                  .max_value = SW3_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW3_REF_ZERO_VAL,
                                                                 .ref_full_val = SW3_REF_FULL_VAL,
                                                                 .full_travel_unit = SW3_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW3_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW3_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW3_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW3_POLYNOMIAL},
                                              },
                                              {
                                                  //SW4
                                                  .index = 18,
                                                  .zero_travel = SW4_ZERO_TRAVEL,
                                                  .default_range = SW4_DEFAULT_RANGE,
                                                  .min_value = SW4_MIN_VALUE,
                                                  .max_value = SW4_MAX_VALUE,
                                                  .curve_data = {.ref_zero_val = SW4_REF_ZERO_VAL,
                                                                 .ref_full_val = SW4_REF_FULL_VAL,
                                                                 .full_travel_unit = SW4_FULL_TRAVEL_UNIT,
                                                                 .btm_dead_travel = SW4_BTM_DEAD_TRAVEL,
                                                                 .game_btn_dead_val = SW4_GAME_BTN_DEAD_VAL,
                                                                 .normal_btn_dead_val = SW4_NORMAL_BTN_DEAD_VAL,
                                                                 .polynomial = SW4_POLYNOMIAL},
                                              }};
#endif
enum {
    CALIB_OFF = 0,
    CALIB_ZERO_TRAVEL_POWER_ON,
    CALIB_ZERO_TRAVEL_MANUAL,
    CALIB_FULL_TRAVEL_MANUAL,
    CALIB_SAVE_AND_EXIT,
    CALIB_CLEAR,
    CALIB_MAX,
};

enum {
    CALI_ZERO_TRAVEL = 0x01 << 0,
    CALI_FULL_TRAVEL = 0x01 << 1,
};

enum {
    AUTO_CALIB_OFF = 0,
    AUTO_CALIB_NEXT_LOOP,
    AUTO_CALIB_ZERO_TRAVEL,
    AUTO_CALIB_FULL_TRAVEL,
    AUTO_CALIB_FINISHED,
};

enum {
    AMC_GET_VERSION = 0x01,

    AMC_GET_PROFILES_INFO = 0x10,
    AMC_SELECT_PROFILE,
    AMC_GET_PROFILE_RAW,
    AMC_SET_PROFILE_NAME,
    AMC_SET_TRAVAL,
    AMC_SET_ADVANCE_MODE,
    AMC_SET_SOCD,
    AMC_CLEAR_KEYS = 0x1D,
    AMC_RESET_PROFILE = 0x1E,
    AMC_SAVE_PROFILE = 0x1F,

    AMC_GET_CURVE = 0x20,
    AMC_SET_CURVE,
    AMC_GET_GAME_CONTROLLER_MODE,
    AMC_SET_GAME_CONTROLLER_MODE,

    AMC_GET_REALTIME_TRAVEL = 0x30,

    AMC_CALIBRATE = 0x40,
    AMC_GET_CALIBRATE_STATE,
    AMC_GET_CALIBRATED_VALUE,

    AMC_GET_SWITCH = 0x50,
    AMC_SET_SWITCH,
    // Raw HID commands for mechanical and magnetic switch support.
    AMC_GET_MECHANICAL_AXIS,
};

typedef struct {
    uint8_t row;
    uint8_t col;
} key_point_t;

const matrix_row_t analog_matrix_mask[] = ANALOG_MATRIX_MASK;
extern matrix_row_t virtual_matrix[MATRIX_ROWS];

extern bool regular_trigger_action(analog_key_t *key);
extern bool okmc_action(analog_key_t *key);
extern bool rapid_trigger_action(analog_key_t *key);
extern bool toggle_action(analog_key_t *key);
extern bool xinput_update(analog_key_t *key);
extern bool joystick_update(analog_key_t *key);
extern void socd_action(void);
extern void okmc_release_for_key(const analog_matrix_profile_t *prof, const analog_key_t *key);
extern matrix_row_t okmc_matrix[MATRIX_ROWS];
extern matrix_row_t game_controller_matrix[MATRIX_ROWS];
#if defined(XINPUT_ENABLE)
extern void xinput_clear_key(analog_key_t *key);
#endif
#if defined(JOYSTICK_ENABLE)
extern void joystick_clear_key(analog_key_t *key);
#endif
#ifdef REPEAT_KEY_ENABLE
#ifdef DKR_ENABLE
extern bool dkr_action(analog_key_t *key);
#endif
#ifdef TURBO_ENABLE
extern bool turbo_action(analog_key_t *key);
#endif
extern void repeat_task(void);
extern void repeat_key_list_add(analog_key_t *key);
extern void repeat_key_list_remove(uint8_t row, uint8_t col);
extern void repeat_state_init(analog_key_t *key);
extern bool dkr_get_key_state(analog_key_t *key, uint8_t row, uint8_t col);
extern void dkr_clear_key_runtime(analog_key_t *key, uint8_t row, uint8_t col);
extern matrix_row_t repeat_matrix[MATRIX_ROWS];
#define REPEAT_INVALID_IDX 0xFF
#define DKR_MAX_FREQ    100
#define DKR_MIN_FREQ    1
#endif

calibrated_value_t calib_values[MATRIX_ROWS][MATRIX_COLS];
static calibrated_value_t saved_calib_values[MATRIX_ROWS][MATRIX_COLS];
static analog_key_t analog_key_matrix[MATRIX_ROWS][MATRIX_COLS];

static uint16_t calibrate_values[MATRIX_ROWS][MATRIX_COLS][CAL_SAMPL_CNT];
static calibration_t auto_calib[MATRIX_ROWS][MATRIX_COLS];
static uint8_t cali_state = CALIB_OFF;
static uint8_t last_cali_state;
static uint8_t cur_calib = 0;
traval_config_t regular;
static float scale_factor[MATRIX_ROWS][MATRIX_COLS];
static matrix_row_t calib_state_matrix[MATRIX_ROWS];
// Mark invalid key on abnormal value of manual zero travel calibration, for manufacturing use
static matrix_row_t manual_calib_zero_invalid[MATRIX_ROWS];

uint8_t calibrated, rapid_actuation, rapid_sensitivity;

static uint32_t calib_ind_timer = 0;
static uint8_t last_calib_row = 0xFF;
static uint8_t last_calib_col = 0xFF;

static uint16_t traval_full_init_val = 0;
static uint16_t traval_zero_init_val = 0;
static uint8_t switch_index = 0;
static uint8_t switch_id = DEFAULT_SWITCH_ID;

top_dead_travel_param top_dead_key = {
    .row_idx = SPACE_ROW_INDEX, .col_idx = SPACE_COL_INDEX, .dead_val = SPACE_TOP_DEATH_VAL};

/* Extra full-travel dead zone mask for stabilizer keys.
 * Added to normal_btn_dead_val when computing full_travel during calibration.
 */
static const matrix_row_t extra_dead_mask_tbl[MATRIX_ROWS] = EXTRA_DEAD_VAL_MASK;
_Static_assert(MATRIX_COLS <= sizeof(extra_dead_mask_tbl[0]) * CHAR_BIT,
               "Extra dead zone mask must cover every matrix column");

#ifdef Mechanical_Magnetic_Switch_Enble
/* State for reporting mechanical switch changes. */
static matrix_row_t last_mechanical_axis_status[MATRIX_ROWS] = {0};
static uint32_t mechanical_axis_scan_timer = 0;
static bool mechanical_axis_initialized = false;
#endif

void switch_index_init(uint8_t id)
{
    switch_id = id;
    if ((switch_id > SWITCHS_ID_NUM) || (switch_id < 1))
        switch_id = DEFAULT_SWITCH_ID;
    switch_index = switch_id - 1;
}

void switch_index_reset(void)
{
    eeprom_update_byte((uint8_t *)EECONFIG_BASE_SIZE + OFFSET_CURVE_INDEX_START, DEFAULT_SWITCH_ID);
}

uint8_t switch_index_get(void)
{
    return switch_index;
}

void switch_id_get(uint8_t *dat)
{
    uint32_t switch_bit = SUPPORT_SWITCHS;
    uint16_t travel_max =
        switch_data[switch_index].curve_data.full_travel_unit - switch_data[switch_index].curve_data.btm_dead_travel;
    dat[0] = switch_id;
    dat[1] = (travel_max & 0x00ff) >> 0;
    dat[2] = (travel_max & 0xff00) >> 8;
    dat[3] = (switch_bit & 0xff000000) >> 24;
    dat[4] = (switch_bit & 0x00ff0000) >> 16;
    dat[5] = (switch_bit & 0x0000ff00) >> 8;
    dat[6] = (switch_bit & 0x000000ff) >> 0;
}

bool switch_id_set(uint8_t *dat)
{
    uint8_t id = dat[0];
    if ((switch_id == id) || (id > SWITCHS_ID_NUM))
        return false;
    switch_id = id;
    switch_index = switch_id - 1;
    uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_CURVE_INDEX_START;
    eeprom_update_byte((uint8_t *)addr, switch_id);
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_SIZE + OFFSET_CALIBRATION), 0);
    //qingchu curve
    point_t pt[CURVE_POINTS_COUNT] = {0};
    game_controller_set_curve(pt);
    game_controller_curve_init(pt);
    analog_matrix_init();
    profile_init(true);
    return true;
}

static void clear_toggle_runtime(uint8_t row, uint8_t col, analog_key_t *key)
{
    if (key->mode == AKM_TOGGLE && key->hold) {
        key->hold = 0;
        key->state = AKS_REGULAR_RELEASED;
        action_exec(MAKE_KEYEVENT(row, col, false));
    }
}

uint16_t analog_matrix_get_travel(uint8_t row, uint8_t col)
{
    return analog_key_matrix[row][col].travel;
}

static void clear_key_runtime(uint8_t row, uint8_t col)
{
    matrix_row_t key_mask = (matrix_row_t)(0x01U << col);
    analog_key_t *key = &analog_key_matrix[row][col];
    analog_matrix_profile_t *prof = profile_get_current();

    clear_toggle_runtime(row, col, key);
    okmc_release_for_key(prof, key);

    okmc_matrix[row] &= ~key_mask;
    game_controller_matrix[row] &= ~key_mask;

#if defined(JOYSTICK_ENABLE) || defined(XINPUT_ENABLE)
    if (key->mode == AKM_GAMEPAD) {
#ifdef XINPUT_ENABLE
        if (game_controller_xinput_enabled())
            xinput_clear_key(key);
#endif
#ifdef JOYSTICK_ENABLE
        if (!game_controller_xinput_enabled())
            joystick_clear_key(key);
#endif
    }
#endif

#ifdef REPEAT_KEY_ENABLE
    dkr_clear_key_runtime(key, row, col);
#endif
}

void clear_profile_runtime(void)
{
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            clear_key_runtime(row, col);
        }
    }

    extern void clear_matrix_row(void);
    clear_matrix_row();

    /* The old profile may never deliver the release of its last key. */
    tap_dance_clear();
#ifdef MACRO_REPEAT_ENABLE
    macro_repeat_stop();
#endif
#ifdef LATCHING_KEY_ENABLE
    /* Release all active latching-key locks so they do not persist across
     * profile switches.  The latching config itself (EEPROM) is untouched;
     * only the runtime "held" state is cleared. */
    extern void latching_key_release_latches(void);
    latching_key_release_latches();
#endif
}

void update_key_config(uint8_t row, uint8_t col)
{
    if (row >= MATRIX_ROWS || col >= MATRIX_COLS) {
        return;
    }
    analog_key_t *p_key;
    analog_key_config_t *p_key_cfg;
    analog_matrix_profile_t *cur_prof = profile_get_current();

    p_key = &analog_key_matrix[row][col];

    clear_key_runtime(row, col);

    p_key->state = AKS_REGULAR_RELEASED;
    p_key->last_travel = 0;
    p_key->travel = 0;
    p_key->last_val = 0;
    p_key->value = 0;

    p_key_cfg = &cur_prof->key_config[row][col];
#ifdef REPEAT_KEY_ENABLE
    p_key->repeat_idx = REPEAT_INVALID_IDX;
#endif
    // For debug purpose
    p_key->r = row;
    p_key->c = col;

    // Update basic mode
    if (p_key_cfg->mode == AKM_GLOBAL)
        p_key->mode = cur_prof->global.mode;
    else
        p_key->mode = p_key_cfg->mode;

    // Use the advanced mode when configured.
    if (p_key_cfg->adv_mode != 0) {
        p_key->mode = p_key_cfg->adv_mode;
    }

    // Update the actuation point.
    if (p_key_cfg->act_pt == 0)
        p_key->regular.actn_pt = cur_prof->global.act_pt;
    else
        p_key->regular.actn_pt = p_key_cfg->act_pt;

    // Update the release point.
    p_key->regular.deactn_pt = p_key->regular.actn_pt - 5 > 0 ? p_key->regular.actn_pt - 5 : 0;

    // Update rapid trigger sensitivity
    if (p_key_cfg->rpd_trig_sen == 0)
        p_key->rpd_trig_sen = cur_prof->global.rpd_trig_sen;
    else
        p_key->rpd_trig_sen = p_key_cfg->rpd_trig_sen;

    // Update rapid trigger release sensitivity
    if (p_key_cfg->rpd_trig_sen_deact == 0)
        p_key->rpd_trig_sen_rls = cur_prof->global.rpd_trig_sen_deact == 0 ? cur_prof->global.rpd_trig_sen
                                                                           : cur_prof->global.rpd_trig_sen_deact;
    else
        p_key->rpd_trig_sen_rls = p_key_cfg->rpd_trig_sen_deact;

    /* Scale by TRAVEL_SCALE */
    p_key->regular.actn_pt *= TRAVEL_SCALE;
    p_key->regular.deactn_pt *= TRAVEL_SCALE;
    p_key->rpd_trig_sen *= TRAVEL_SCALE;
    p_key->rpd_trig_sen_rls *= TRAVEL_SCALE;

    // Update the advanced mode settings.
    if (p_key_cfg->adv_mode == AKM_DKS && p_key_cfg->okmc_idx < OKMC_COUNT) {
        p_key->okmc_idx = p_key_cfg->okmc_idx;
    } else if (p_key_cfg->adv_mode == AKM_GAMEPAD && p_key_cfg->js_axis < GC_BUTTON_MAX &&
               p_key_cfg->js_axis != GC_MAX) {
        p_key->js_axis = p_key_cfg->js_axis;
    } else if (p_key_cfg->adv_mode == AKM_TOGGLE) {
        p_key->hold = 0;
#ifdef REPEAT_KEY_ENABLE
    } else if (
#if defined(DKR_ENABLE) && defined(TURBO_ENABLE)
        p_key_cfg->adv_mode == AKM_DKR || p_key_cfg->adv_mode == AKM_TURBO
#elif defined(DKR_ENABLE)
        p_key_cfg->adv_mode == AKM_DKR
#else
        p_key_cfg->adv_mode == AKM_TURBO
#endif
    ) {
        if (p_key_cfg->freq > DKR_MAX_FREQ || p_key_cfg->freq < DKR_MIN_FREQ)
            p_key_cfg->freq = DKR_MAX_FREQ;

        repeat_key_list_add(p_key);
        repeat_state_init(p_key);
#endif
    } else
        p_key_cfg->adv_mode = 0;
}

void update_travel_configs(void)
{
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            update_key_config(r, c);
        }
    }
}

static void update_default_travel(void)
{
    // clang-format off
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            if ((analog_matrix_mask[r] & (0x01<<c)) == 0) continue;

            if (saved_calib_values[r][c].zero_travel == 0)
                saved_calib_values[r][c].zero_travel = switch_data[switch_index].curve_data.ref_zero_val;

            if (saved_calib_values[r][c].full_travel == 0)
                saved_calib_values[r][c].full_travel = switch_data[switch_index].curve_data.ref_full_val;
        }
    }
    // clang-format off
}

static inline void update_scale_factor(uint8_t row, uint8_t col) {
    calibrated_value_t *p_calib = &calib_values[row][col];

    if (calibrated | CALI_FULL_TRAVEL) {
        int16_t offset      = p_calib->zero_travel - switch_data[switch_index].curve_data.ref_zero_val;
        uint16_t x          = p_calib->full_travel - offset;

        float    full_travel = full_travel_calc(x,switch_index);
        scale_factor[row][col]   = switch_data[switch_index].curve_data.full_travel_unit / full_travel;
    } else
        scale_factor[row][col] = 1.0f;

}

void update_scale_factors(void) {
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            update_scale_factor(r, c);

        }
    }
}

static void save_calibration_value(uint8_t row, uint8_t col) {
    static uint8_t eeprom_calibrated;

    // if (eeprom_calibrated != calibrated) {
    //     eeprom_calibrated = calibrated;
        eeprom_update_block(&calibrated, (void *)(EECONFIG_BASE_SIZE + OFFSET_CALIBRATION), 1);
    // }

    uint32_t offset = (&saved_calib_values[row][col]-&saved_calib_values[0][0])* sizeof(saved_calib_values[0][0]);
    eeprom_update_block(&saved_calib_values[row][col], (void *)(EECONFIG_BASE_SIZE + CALIBRATED_CONFIG_START + offset), sizeof(saved_calib_values[0][0]));

}

static void save_calibration_values(void) {
    // Save to external EEPROM
    // static uint8_t eeprom_calibrated;
    
    // if (eeprom_calibrated != calibrated) {
    //     eeprom_calibrated = calibrated;
        eeprom_update_block(&calibrated, (void *)(EECONFIG_BASE_SIZE + OFFSET_CALIBRATION), 1);
    // }

    eeprom_update_block(saved_calib_values, (void *)(EECONFIG_BASE_SIZE + CALIBRATED_CONFIG_START), sizeof(saved_calib_values));
    update_default_travel();
    update_travel_configs();
    update_scale_factors();
}
bool update = false;

extern void rgb_flash_flg_set(bool val);
extern bool factory_mode_get(void);
extern void factory_mode_set(bool val);
static bool calibrate(void) {
    static uint32_t calib_timer = 0;
    uint32_t sum = 0;
    uint8_t r,c;
    uint16_t avg_cal_val;
    if (cali_state == CALIB_OFF) return false;

    update = false;

    if (cali_state == CALIB_FULL_TRAVEL_MANUAL) {
        bool done = true;

        for (uint8_t r = 0; r < MATRIX_ROWS; r++)
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                if ((analog_matrix_mask[r] & (0x01<<c)) == 0) continue;

                uint32_t sum = 0;
                for (uint8_t i=0; i<CAL_SAMPL_CNT; i++) {
                    if (calibrate_values[r][c][cur_calib] > switch_data[switch_index].min_value)
                        sum += calibrate_values[r][c][cur_calib];
                    else {
                        sum = 0;
                        break;
                    }
                }

                if (sum) {
                    uint16_t avg = sum/CAL_SAMPL_CNT;
                    // Mixed-switch builds clamp this ADC average to at least 2000 counts.
                    #ifdef Mechanical_Magnetic_Switch_Enble
                    if (avg < 2000) avg = 2000;
                    #endif
                    uint16_t extra = (extra_dead_mask_tbl[r] & (MATRIX_ROW_SHIFTER << c)) ? EXTRA_DEAD_VAL : 0;
                    // clang-format off
                    if ((calib_values[r][c].full_travel == 0 && avg < calib_values[r][c].zero_travel - switch_data[switch_index].default_range + CALIB_COMPENSATION_VAL) ||
                        (calib_values[r][c].full_travel != 0 && avg + BOTTOM_JITTER + switch_data[switch_index].curve_data.normal_btn_dead_val + extra < calib_values[r][c].full_travel)) {
                        // clang-format on
                        saved_calib_values[r][c].zero_travel = calib_values[r][c].zero_travel;
                        saved_calib_values[r][c].full_travel = calib_values[r][c].full_travel =
                            avg + BOTTOM_JITTER + switch_data[switch_index].curve_data.normal_btn_dead_val + extra;

                        calib_state_matrix[r] |= (0x01 << c);
                        calib_ind_timer = timer_read32();
                        last_calib_row = r;
                        last_calib_col = c;
                    }
                }

                // Check if calibration is finished
                if (calib_values[r][c].full_travel == 0) {
                    done = false;
                }
            }

        if (++cur_calib >= CAL_SAMPL_CNT)
            cur_calib = 0;

        // Set the timer to delay exit calibrating so that we can get enough samples of last key
        if (done && calib_timer == 0)
            calib_timer = timer_read32();

        if (calib_timer && timer_elapsed32(calib_timer) > 3000) {
            calib_timer = 0;
            update = true;
            calibrated |= CALI_FULL_TRAVEL;
            profile_indication_enable();
        }
        if (!update)
            return false;
    } else if (cali_state == CALIB_ZERO_TRAVEL_POWER_ON || cali_state == CALIB_ZERO_TRAVEL_MANUAL) {
        if (cur_calib + 1 < CAL_SAMPL_CNT) {
            ++cur_calib;
            return false;
        }

        bool valid = true;

        for (r = 0; r < MATRIX_ROWS; r++)
            for (c = 0; c < MATRIX_COLS; c++) {
                if ((analog_matrix_mask[r] & (0x01 << c)) == 0)
                    continue;

                sum = 0;
                for (uint8_t i = 0; i < CAL_SAMPL_CNT; i++)
                    sum += calibrate_values[r][c][i];

                avg_cal_val = sum / CAL_SAMPL_CNT;

                // Check validity
                if ((avg_cal_val > switch_data[switch_index].max_value) ||
                    (avg_cal_val < (MIN_VALID_ZERO_TRAVEL_VALUE))) {
                    if (cali_state == CALIB_ZERO_TRAVEL_POWER_ON)
                        valid = false;
                    manual_calib_zero_invalid[r] |= 0x01 << c;
                    if (avg_cal_val < MIN_VALID_ZERO_TRAVEL_VALUE && cali_state == CALIB_ZERO_TRAVEL_POWER_ON) {
                        auto_calib[r][c].pressed = true;
                    }
                } else {
                    // new_calibrated_value[r][c] = avg_cal_val;
                    avg_cal_val -= ZERO_TRAVEL_DEAD_ZONE;
                    if (abs(avg_cal_val - calib_values[r][c].zero_travel) > 100) {
                        auto_calib[r][c].new_calib_value = true;
                        // Update calibration value
                        calib_values[r][c].zero_travel = avg_cal_val;
                        // if (cali_state == CALIB_ZERO_TRAVEL_POWER_ON) calib_values[r][c].full_travel = avg_cal_val - switch_data[switch_index].default_range + switch_data[switch_index].curve_data.normal_btn_dead_val;
                    }
                }
            }

        if (cali_state == CALIB_ZERO_TRAVEL_MANUAL) {
            cali_state = CALIB_FULL_TRAVEL_MANUAL;
        } else if (valid && (calibrated & CALI_ZERO_TRAVEL) == 0) {
            for (uint8_t r = 0; r < MATRIX_ROWS; r++)
                for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                    saved_calib_values[r][c].zero_travel = calib_values[r][c].zero_travel;
                }

            update = true;
        }

        if (valid)
            calibrated |= CALI_ZERO_TRAVEL;
        else
            cali_state = CALIB_OFF;
    } else if (cali_state == CALIB_SAVE_AND_EXIT) {
        if (last_cali_state == CALIB_FULL_TRAVEL_MANUAL) {
            update = true;
            for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
                for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                    if ((analog_matrix_mask[r] & (0x01 << c)) && calib_values[r][c].full_travel == 0) {
                        calib_values[r][c].full_travel = saved_calib_values[r][c].full_travel;
                    }
                }
            }
        }

        cali_state = CALIB_OFF;
    }

    if (update) {
        save_calibration_values();
        rgb_matrix_set_color_all(0, 0, 0);
        if (!(update && cali_state && factory_mode_get())) {

            rgb_flash_flg_set(false);
        }
        switch (cali_state) {
            case CALIB_ZERO_TRAVEL_POWER_ON:
            case CALIB_FULL_TRAVEL_MANUAL:
                cali_state = CALIB_OFF;
                break;

            default:
                break;
        }

    } else if (cali_state == CALIB_ZERO_TRAVEL_POWER_ON) {
        cali_state = CALIB_OFF;
    }

    return true;
}

void calibration_validate(void)
{
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            if ((analog_matrix_mask[r] & (0x01 << c)) == 0)
                continue;

            if (saved_calib_values[r][c].zero_travel < MIN_VALID_ZERO_TRAVEL_VALUE) {
                uint16_t extra = (extra_dead_mask_tbl[r] & (MATRIX_ROW_SHIFTER << c)) ? EXTRA_DEAD_VAL : 0;
                saved_calib_values[r][c].zero_travel = switch_data[switch_index].zero_travel;
                saved_calib_values[r][c].full_travel = saved_calib_values[r][c].zero_travel -
                                                       switch_data[switch_index].default_range +
                                                       switch_data[switch_index].curve_data.normal_btn_dead_val + extra;
            }
        }
}

void auto_calibration_init(void)
{
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            memset(&auto_calib[r][c], 0, sizeof(auto_calib[0][0]));
        }
#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
    /* Drop any in-flight drift samples; their baselines are now stale. */
    analog_matrix_drift_calibration_reset();
#endif
}

#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
/* Automatic temperature-drift (zero-travel) calibration.
 * Ported from the n32_he_8k firmware: the matrix-wide sampling / validation
 * logic lives in analog_matrix_drift_calibration.c, this glue builds the
 * per-scan "resting" mask and feeds the current raw values into it. */
static bool zero_travel_auto_calibration_is_enabled(void)
{
    /* Never drift-calibrate while a manual/power-on calibration is running. */
    return cali_state == CALIB_OFF;
}

static void zero_travel_auto_calibration_task(void)
{
    extern uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];
    matrix_row_t resting[MATRIX_ROWS] = {0};

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if ((analog_matrix_mask[row] & ((matrix_row_t)1U << col)) &&
                analog_key_matrix[row][col].travel <=
                    ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_IDLE_TRAVEL_THRESHOLD * TRAVEL_UNIT_OKMC_SCALE *
                        TRAVEL_SCALE) {
                resting[row] |= (matrix_row_t)1U << col;
            }
        }
    }

    analog_matrix_drift_calibration_task(zero_travel_auto_calibration_is_enabled(), analog_matrix_mask, resting,
                                         analog_val, calib_values, saved_calib_values);
}
#endif

void analog_matrix_factory_reset(void)
{
    /* Factory reset: preserve calibration data, reset everything else */
    if (!eeconfig_is_enabled()) {
        eeconfig_init();
    }
    /* Write back calibration data and switch type to fresh EEPROM */
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_SIZE + OFFSET_CURVE_INDEX_START), switch_id);
    eeprom_update_block(&calibrated, (void *)(EECONFIG_BASE_SIZE + OFFSET_CALIBRATION), 1);
    eeprom_update_block(saved_calib_values, (void *)(EECONFIG_BASE_SIZE + CALIBRATED_CONFIG_START),
                        sizeof(saved_calib_values));

    /* Reset curve to default */
    point_t curve[CURVE_POINTS_COUNT] = {0};
    game_controller_set_curve(curve);
    game_controller_curve_init(curve);
    /* Reset game controller mode */
    game_controller_mode_init(0);

    /* Reset profiles and key matrix */
    profile_init(true);
    memset(analog_key_matrix, 0, sizeof(analog_key_matrix));
    update_travel_configs();
    update_scale_factors();
}

void analog_matrix_eeconfig_init(void)
{
    bool reset_profiles = false;
    if (!eeconfig_is_enabled()) {
        eeconfig_init();
        reset_profiles = true;
    }

    // Load curve points
    point_t curve[CURVE_POINTS_COUNT] = {0};
    uint8_t curve_index = 0;
    uint8_t game_controller_mode = 0;
    if (eeconfig_is_kb_datablock_valid()) {
        eeprom_read_block(curve, (const void *)(EECONFIG_BASE_SIZE + OFFSET_CURVE_PTS_START), sizeof(curve));
        eeprom_read_block(&curve_index, (const void *)(EECONFIG_BASE_SIZE + OFFSET_CURVE_INDEX_START),
                          sizeof(curve_index));
        eeprom_read_block(&game_controller_mode, (const void *)(EECONFIG_BASE_SIZE + OFFSET_GAME_CONTROLLER_MODE_START),
                          sizeof(game_controller_mode));
    }
    switch_index_init(curve_index);
#if 1
    game_controller_curve_init(curve);
    game_controller_mode_init(game_controller_mode);
#endif
    // Load calibration data
    memset(calib_values, 0, sizeof(calib_values));
    memset(saved_calib_values, 0, sizeof(saved_calib_values));

    he_eeprom_read_block(&calibrated, (const void *)(EECONFIG_BASE_SIZE + OFFSET_CALIBRATION), sizeof(calibrated));
    if (calibrated) {
        he_eeprom_read_block(saved_calib_values, (const void *)(EECONFIG_BASE_SIZE + CALIBRATED_CONFIG_START),
                             sizeof(saved_calib_values));
    }

    profile_init(reset_profiles);
    if (calibrated) {
        calibration_validate();
    }
    update_default_travel();

    memcpy(calib_values, saved_calib_values, sizeof(saved_calib_values));

    // Reset the key states and load the travel settings.
    memset(analog_key_matrix, 0, sizeof(analog_key_matrix));
    update_travel_configs();

    auto_calibration_init();
    cali_state = CALIB_ZERO_TRAVEL_POWER_ON;
}

void analog_matrix_init(void)
{
    //    he_eeprom_driver_init();
    analog_matrix_eeconfig_init();
    analog_traval_init(switch_index, &traval_zero_init_val, &traval_full_init_val, switch_data);
    update_scale_factors();
    traval_zero_init_val =
        (switch_data[switch_index].curve_data.polynomial(switch_data[switch_index].curve_data.ref_zero_val) + 0.5);
    traval_full_init_val =
        (switch_data[switch_index].curve_data.polynomial(switch_data[switch_index].curve_data.ref_full_val) + 0.5);

    cur_calib = 0;
    memset(calibrate_values, 0, MATRIX_ROWS * MATRIX_COLS * CAL_SAMPL_CNT * sizeof(calibrate_values[0][0][0]));

    // Optional boot-key scan warm-up. Enabling it adds startup time.
    //for (uint8_t i = 0; i < CAL_SAMPL_CNT; i++)
    //   matrix_scan();
}

#if defined(KB_RT_GATE_BYPASS_ENABLE) && KB_RT_GATE_BYPASS_ENABLE
#define RT_GATE_BYPASS_ENABLE 1
/* Half-width of the central difference used for the local curve slope. Travel
 * is an integer in 0.2 um units, so a short span quantizes the slope (a
 * 32-count span gave up to +/-9 % error at 2.5-3.5 mm); 128 counts keeps it
 * within ~1 %. The slope is resampled after the same ADC distance. */
#define RT_SLOPE_HALF_SPAN 128
#define RT_SLOPE_REFRESH   RT_SLOPE_HALF_SPAN

/* Bypass the gate only deeper than this travel (um); 0 bypasses everywhere. */
#ifndef KB_RT_GATE_BYPASS_MIN_UM
#define KB_RT_GATE_BYPASS_MIN_UM 0
#endif
/* TRAVEL_UNIT_DIVISOR is the number of travel units in 0.1 mm. */
#define RT_GATE_BYPASS_MIN_TRAVEL \
    ((uint32_t)KB_RT_GATE_BYPASS_MIN_UM * TRAVEL_UNIT_DIVISOR * TRAVEL_SCALE / 100U)

/* Travel units per ADC count in Q8, measured around rt_slope_val. */
static int32_t rt_slope_q8[MATRIX_ROWS][MATRIX_COLS];
static uint16_t rt_slope_val[MATRIX_ROWS][MATRIX_COLS];

static void rt_slope_update(uint8_t row, uint8_t col, uint16_t value, bool refresh)
{
    if (!refresh && rt_slope_q8[row][col] != 0 && abs((int32_t)value - rt_slope_val[row][col]) < RT_SLOPE_REFRESH)
        return;
    uint16_t v_lo = value > RT_SLOPE_HALF_SPAN ? value - RT_SLOPE_HALF_SPAN : 0;
    uint16_t v_hi = value < UINT16_MAX - RT_SLOPE_HALF_SPAN ? value + RT_SLOPE_HALF_SPAN : UINT16_MAX;
    /* Lower ADC means deeper travel, so the slope is negative. Near the curve
     * clamps it reads smaller, which only makes the bypass more conservative. */
    int32_t t_hi = convert_to_travel(switch_index, row, col, v_hi, &calib_values[row][col]);
    int32_t t_lo = convert_to_travel(switch_index, row, col, v_lo, &calib_values[row][col]);
    rt_slope_q8[row][col] = (t_hi - t_lo) * 256 / (int32_t)(v_hi - v_lo);
    rt_slope_val[row][col] = value;
}

/*
 * The ADC gate quantizes travel into steps of up to several um, which adds
 * up to one step to every RT reversal. For RT keys, estimate the travel of a
 * gated sample from the local slope and let it through when it crosses the
 * RT reversal point or extends the tracked peak/trough. The state machine
 * still runs on the exact converted travel.
 */
static bool rt_gate_bypass(const analog_key_t *k, uint8_t row, uint8_t col, uint16_t value)
{
    if (k->mode != AKM_RAPID || rt_slope_q8[row][col] >= 0 || value == k->last_val)
        return false;
    /* Above this depth the curve is flat, so ADC noise spans more travel than
     * the RT distance; keep the ADC gate there. */
    if (k->travel <= RT_GATE_BYPASS_MIN_TRAVEL)
        return false;

    int32_t est = (int32_t)k->travel + ((int32_t)value - k->last_val) * rt_slope_q8[row][col] / 256;
    switch (k->state) {
        case AKS_REGULAR_PRESSED:
        case AKS_RAPID_PRESSED:
            return est <= k->rapid.deactn_pt || est > k->rapid.actn_pt;
        case AKS_RAPID_RELEASED:
            return est >= k->rapid.actn_pt || est < k->rapid.deactn_pt;
        default:
            return false;
    }
}
#else
#define RT_GATE_BYPASS_ENABLE 0
#endif

bool update_raw_value(uint8_t row, uint8_t col, uint16_t value)
{
    if (value < switch_data[switch_index].min_value || value > switch_data[switch_index].max_value) {
        auto_calib[row][col].cycle = 0;
        return false;
    }

    if (cali_state) {
        auto_calib[row][col].cycle = 0;
        calibrate_values[row][col][cur_calib] = value;
        analog_key_matrix[row][col].value = value; // for debug
        return false;
    }

    analog_key_t *k = &analog_key_matrix[row][col];
    bool ret = false;
    uint16_t travel_min_var = TRAVEL_MIN_VAR;
#if defined(TRAVEL_MIN_VAR_TOP) && defined(TRAVEL_MIN_VAR_MID) && defined(TRAVEL_MIN_VAR_BOTTOM) && \
    defined(TRAVEL_MIN_VAR_SPLIT) && defined(TRAVEL_MIN_VAR_SPLIT2)
    /*
     * Select the ADC gate from the actual accepted travel. Around each split,
     * extend the boundary by the configured RT press/release distance and use
     * the smaller adjacent gate. This prevents an RT movement such as
     * 1.00 -> 0.98 mm from changing to a coarser gate at the test boundary.
     */
    uint32_t actual_travel = k->last_travel;
    uint32_t split1 = (uint32_t)TRAVEL_MIN_VAR_SPLIT * TRAVEL_SCALE;
    uint32_t split2 = (uint32_t)TRAVEL_MIN_VAR_SPLIT2 * TRAVEL_SCALE;
    uint32_t rt_zone = 0;
    if (k->mode == AKM_RAPID) {
        rt_zone = k->rpd_trig_sen > k->rpd_trig_sen_rls ? k->rpd_trig_sen : k->rpd_trig_sen_rls;
    }

    if (actual_travel <= split1) {
        travel_min_var = TRAVEL_MIN_VAR_TOP;
    } else if (actual_travel <= split2) {
        travel_min_var = TRAVEL_MIN_VAR_MID;
    } else {
        travel_min_var = TRAVEL_MIN_VAR_BOTTOM;
    }

    if (actual_travel + rt_zone >= split1 && actual_travel <= split1 + rt_zone) {
        uint16_t boundary_min = TRAVEL_MIN_VAR_TOP < TRAVEL_MIN_VAR_MID ? TRAVEL_MIN_VAR_TOP : TRAVEL_MIN_VAR_MID;
        if (boundary_min < travel_min_var)
            travel_min_var = boundary_min;
    }
    if (actual_travel + rt_zone >= split2 && actual_travel <= split2 + rt_zone) {
        uint16_t boundary_min = TRAVEL_MIN_VAR_MID < TRAVEL_MIN_VAR_BOTTOM ? TRAVEL_MIN_VAR_MID : TRAVEL_MIN_VAR_BOTTOM;
        if (boundary_min < travel_min_var)
            travel_min_var = boundary_min;
    }
#elif defined(TRAVEL_MIN_VAR_TOP) && defined(TRAVEL_MIN_VAR_BOTTOM) && defined(TRAVEL_MIN_VAR_SPLIT)
    /*
     * Apply the same RT boundary zone to two-segment configurations.
     */
    uint32_t actual_travel = k->last_travel;
    uint32_t split = (uint32_t)TRAVEL_MIN_VAR_SPLIT * TRAVEL_SCALE;
    uint32_t rt_zone = 0;
    if (k->mode == AKM_RAPID) {
        rt_zone = k->rpd_trig_sen > k->rpd_trig_sen_rls ? k->rpd_trig_sen : k->rpd_trig_sen_rls;
    }

    travel_min_var = actual_travel <= split ? TRAVEL_MIN_VAR_TOP : TRAVEL_MIN_VAR_BOTTOM;
    if (actual_travel + rt_zone >= split && actual_travel <= split + rt_zone) {
        travel_min_var = TRAVEL_MIN_VAR_TOP < TRAVEL_MIN_VAR_BOTTOM ? TRAVEL_MIN_VAR_TOP : TRAVEL_MIN_VAR_BOTTOM;
    }
#endif

#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
    /* A drift refresh changed this key's calibration: refresh the cached scale
     * factor and force re-evaluation even if the raw ADC barely moved. */
    bool drift_refresh = analog_matrix_drift_calibration_take_refresh(row, col);
    if (drift_refresh)
        update_scale_factor(row, col);
#else
    const bool drift_refresh = false;
#endif

    if (!drift_refresh && (value == k->last_val || abs(k->last_val - value) < travel_min_var)) {
#if RT_GATE_BYPASS_ENABLE
        if (!rt_gate_bypass(k, row, col, value))
#endif
            goto auto_calibrate;
    }
    k->last_val = value;
    k->value = value;
    k->travel = convert_to_travel(switch_index, row, col, value, &calib_values[row][col]);
#if RT_GATE_BYPASS_ENABLE
    if (k->mode == AKM_RAPID)
        rt_slope_update(row, col, value, drift_refresh);
#endif
    if (k->travel == k->last_travel)
        goto auto_calibrate;

    k->last_travel = k->travel;

    switch (k->mode) {
        case AKM_RAPID:
            ret = rapid_trigger_action(k);
            break;
        case AKM_DKS:
            ret = okmc_action(k);
            break;
        case AKM_GAMEPAD:
#if defined(JOYSTICK_ENABLE) || defined(XINPUT_ENABLE)
            if (game_controller_disabled()) {
                ret = regular_trigger_action(k);
                break;
            }
#endif
#if defined(XINPUT_ENABLE)
#if defined(JOYSTICK_ENABLE)
            if (game_controller_xinput_enabled())
#endif
                ret = xinput_update(k);

#if defined(JOYSTICK_ENABLE)
            else
#endif
#endif
#ifdef JOYSTICK_ENABLE
                ret = joystick_update(k);
#endif
            break;
        case AKM_TOGGLE:
            ret = toggle_action(k);
            break;
#ifdef DKR_ENABLE
        case AKM_DKR:
            ret = dkr_action(k);
            break;
#endif
#ifdef TURBO_ENABLE
        case AKM_TURBO:
            ret = turbo_action(k);
            break;
#endif
        default:
            ret = regular_trigger_action(k);
            break;
    }

auto_calibrate:
    return ret;
}

uint8_t analog_matrix_get_key_mode(uint8_t row, uint8_t col)
{
    return analog_key_matrix[row][col].mode;
}

bool analog_matrix_get_key_state(uint8_t row, uint8_t col)
{
    analog_key_t *k = &analog_key_matrix[row][col];

    switch (k->mode) {
        case AKM_REGULAR: // fall through
            return (k->state == AKS_REGULAR_PRESSED);

        case AKM_RAPID:
            return (k->state == AKS_REGULAR_PRESSED || k->state == AKS_RAPID_PRESSED);

        case AKM_GAMEPAD:
            if (game_controller_disabled()) {
                return (k->state == AKS_REGULAR_PRESSED);
            }
            return (game_controller_type_enabled() && k->state == AKS_REGULAR_PRESSED);
        case AKM_TOGGLE:
            return k->hold;

#ifdef REPEAT_KEY_ENABLE
#ifdef DKR_ENABLE
        case AKM_DKR:
#endif
#ifdef TURBO_ENABLE
        case AKM_TURBO:
#endif
            return dkr_get_key_state(k, row, col);
#endif

        default:
            return false;
    }
}

uint16_t pos2actuation(uint8_t row, uint8_t col, uint8_t point)
{
    return 2000;
}

bool set_calibrate(uint8_t *data)
{
    uint8_t new_cali_state = data[0];

    switch (new_cali_state) {
        case CALIB_ZERO_TRAVEL_MANUAL:
            cali_state = data[0];
            cur_calib = 0;
            memset(calibrate_values, 0, MATRIX_ROWS * MATRIX_COLS * CAL_SAMPL_CNT * sizeof(calibrate_values[0][0][0]));
            calib_ind_timer = 0;

            memset(calib_values, 0, sizeof(calib_values));
            memset(calib_state_matrix, 0, sizeof(calib_state_matrix));
            memset(manual_calib_zero_invalid, 0, sizeof(manual_calib_zero_invalid));
            break;

        case CALIB_SAVE_AND_EXIT:
            if (cali_state == CALIB_ZERO_TRAVEL_MANUAL || cali_state == CALIB_FULL_TRAVEL_MANUAL) {
                last_cali_state = cali_state;
                cali_state = data[0];
            }
            break;

        default:
            return false;
    }

    return true;
}

/* Pack a bit for each valid key whose ADC value is above 43000 counts. */
static void get_mechanical_axis_status(uint8_t *data)
{
    extern uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];
    uint8_t i = 0;

    data[i++] = MATRIX_ROWS;
    data[i++] = MATRIX_COLS;

    /* Build one bitmap per matrix row. */
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        matrix_row_t row_bits = 0;
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            /* Skip keys outside the analog matrix mask. */
            if ((analog_matrix_mask[r] & (0x01 << c)) == 0)
                continue;

            if (analog_val[r][c] > 43000) {
                row_bits |= (1 << c);
            }
        }
        /* Send three bytes per row, least significant byte first. */
        data[i++] = (row_bits >> 0) & 0xFF;
        data[i++] = (row_bits >> 8) & 0xFF;
        data[i++] = (row_bits >> 16) & 0xFF;
    }
}

#ifdef Mechanical_Magnetic_Switch_Enble
/* Store the current ADC-based switch bitmap in last_status. */
static void scan_mechanical_axis_status(matrix_row_t *last_status)
{
    extern uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];

    /* Build one bitmap per matrix row. */
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        matrix_row_t row_bits = 0;
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            /* Skip keys outside the analog matrix mask. */
            if ((analog_matrix_mask[r] & (0x01 << c)) == 0)
                continue;

            /* An ADC value above 42000 counts sets the mechanical switch bit. */
            if (analog_val[r][c] > 42000) {
                row_bits |= (1 << c);
            } else {
                row_bits &= ~(1 << c);
            }
        }
        last_status[r] = row_bits;
    }
}

/* Return true if any key bit differs between the scans. */
static bool compare_mechanical_axis_status(matrix_row_t *old_status, matrix_row_t *new_status)
{
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {

        if ((old_status[r] ^ new_status[r]) != 0) {
            return true;
        }
    }
    return false;
}

/* Report changes to the mechanical switch bitmap over Raw HID. */
static void auto_report_mechanical_axis_status(void)
{
    matrix_row_t current_status[MATRIX_ROWS] = {0};
    uint8_t data[64] = {0};
    uint8_t i = 0;

    scan_mechanical_axis_status(current_status);

    if (compare_mechanical_axis_status(last_mechanical_axis_status, current_status)) {
        /* Build a report only when the switch bitmap changes. */
        data[i++] = 0xA9;                    /* Report prefix. */
        data[i++] = AMC_GET_MECHANICAL_AXIS; /* Command ID. */

        /* Append the dimensions and per-row switch bits. */
        data[i++] = MATRIX_ROWS;
        data[i++] = MATRIX_COLS;

        for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
            data[i++] = (current_status[r] >> 0) & 0xFF;
            data[i++] = (current_status[r] >> 8) & 0xFF;
            data[i++] = (current_status[r] >> 16) & 0xFF;
        }

        interface_raw_send(data, i);

        /* Save the reported bitmap for the next comparison. */
        memcpy(last_mechanical_axis_status, current_status, sizeof(last_mechanical_axis_status));
    }
}
#endif

bool get_realtime_travel(uint8_t *data)
{
    uint8_t i = 0;
    uint8_t row = data[0];
    uint8_t col = data[1];
    uint16_t scaled_travel = 0;
    extern matrix_row_t raw_matrix[MATRIX_ROWS];

    if (row >= MATRIX_ROWS || col >= MATRIX_COLS)
        return false;
    scaled_travel = analog_key_matrix[row][col].travel / TRAVEL_SCALE;
    i++;
    data[i++] = row;
    data[i++] = col;
    data[i++] = scaled_travel & 0xFF; //5
    data[i++] = scaled_travel >> 8;   //6
    data[i++] = analog_key_matrix[row][col].value & 0xFF;
    data[i++] = (analog_key_matrix[row][col].value >> 8) & 0xFF;
    data[i++] = calib_values[row][col].zero_travel & 0xFF;
    data[i++] = (calib_values[row][col].zero_travel >> 8) & 0xFF;
    data[i++] = calib_values[row][col].full_travel & 0xFF;
    data[i++] = (calib_values[row][col].full_travel >> 8) & 0xFF;
    data[i++] = raw_matrix[row] & (0x01 << col) ? 0x11 : 0x10;

    return true;
}

void analog_matrix_task(void)
{
    calibrate();
#ifdef ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE
    zero_travel_auto_calibration_task();
#endif
    profile_indication_timer_check();
    socd_action();
#ifdef REPEAT_KEY_ENABLE
    repeat_task();
#endif
#ifdef JOYSTICK_ENABLE
    extern void joystick_task(void);
    joystick_task();
#endif
#ifdef XINPUT_ENABLE
    extern void xinput_task(void);
    xinput_task();
#endif

#ifdef Mechanical_Magnetic_Switch_Enble

    if (!mechanical_axis_initialized) {
        /* Capture the baseline on the first task iteration. */
        scan_mechanical_axis_status(last_mechanical_axis_status);
        mechanical_axis_scan_timer = timer_read32();
        mechanical_axis_initialized = true;
    } else {

        if (timer_elapsed32(mechanical_axis_scan_timer) >= 1000) {
            /* Rescan once per second and report only changes. */
            auto_report_mechanical_axis_status();

            mechanical_axis_scan_timer = timer_read32();
        }
    }
#endif
}

static void get_calibrate_state(uint8_t *data)
{
    uint32_t rows[MATRIX_ROWS] = {0};

    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        rows[r] = calib_state_matrix[r];
    }

    data[0] = calibrated;
    data[1] = cali_state;
    for (uint8_t i = 0; i < MATRIX_ROWS; i++)
        memcpy(data + 2 + i * 3, &rows[i], 3);
}

static bool get_calibrated_value(uint8_t row, uint8_t col, uint8_t *data)
{
    uint8_t i = 0;

    if (row == 0xFF && col == 0xFF) {
        data[i++] = MATRIX_ROWS;
        data[i++] = 0;
        data[i++] = MATRIX_COLS;
        data[i++] = 0;
    } else if (row >= MATRIX_ROWS || col >= MATRIX_COLS)
        return false;

    if (analog_matrix_mask[row] & (0x01 << col)) {
        data[i++] = saved_calib_values[row][col].zero_travel & 0xFF;
        data[i++] = (saved_calib_values[row][col].zero_travel >> 8) & 0xFF;
        data[i++] = saved_calib_values[row][col].full_travel & 0xFF;
        data[i++] = (saved_calib_values[row][col].full_travel >> 8) & 0xFF;
    } else {
        memset(data + i, 0, 4);
        i += 4;
    }
    memcpy(&data[i], &scale_factor[row][col], sizeof(float));
    i += sizeof(float);

    return true;
}

void analog_matrix_rx(uint8_t *data, uint8_t length)
{
    uint32_t row_mask[MATRIX_ROWS] = {0};
    uint16_t act_pt;
    uint16_t offset;
    uint16_t sens;
    uint16_t rls_sens;
    uint8_t index;
    uint8_t size;
    uint8_t profile;
    uint8_t mode;
    bool entire;

    if (data[0] != 0xA9)
        return;

    uint8_t cmd = data[1];
    bool success = true;
    switch (cmd) {
        case AMC_GET_VERSION:
#if (SWITCHS_ID_NUM > 1)
            data[2] = (KC_ANALOG_MATRIX_VERSION & 0x00ff) >> 0;
            data[3] = (KC_ANALOG_MATRIX_VERSION & 0xff00) >> 8;
            data[4] = ANALOG_FEATURE | FEATURE_AM_RESET_KEYS
#ifdef DKR_ENABLE
                      | FEATURE_AM_DYNAMIC_KEY_REPEAT
#endif
#ifdef TURBO_ENABLE
                      | FEATURE_AM_TURBO_MODE
#endif
#if (defined(JOYSTICK_ENABLE) || defined(XINPUT_ENABLE))
                      | FEATURE_AM_DISABLE_GAMEPAD_INTERFACES
#endif
                ;
#else
            data[2] = KC_ANALOG_MATRIX_VERSION & 0xFF;
            data[3] = 0;
            data[4] = FEATURE_AM_RESET_KEYS
#ifdef DKR_ENABLE
                      | FEATURE_AM_DYNAMIC_KEY_REPEAT
#endif
#ifdef TURBO_ENABLE
                      | FEATURE_AM_TURBO_MODE
#endif
#if (defined(JOYSTICK_ENABLE) || defined(XINPUT_ENABLE))
                      | FEATURE_AM_DISABLE_GAMEPAD_INTERFACES
#endif
                ;
#endif
            break;
        case AMC_GET_PROFILES_INFO:
            data[2] = profile_get_current_index();
            data[3] = PROFILE_COUNT;
            data[4] = PROFILE_SIZE & 0xFF;
            data[5] = (PROFILE_SIZE >> 8) & 0xFF;
            data[8] = TRAVEL_UNIT;
            break;

        case AMC_GET_PROFILE_RAW: {
            index = data[2];
            offset = (data[4] << 8) | data[3];
            size = data[5];
            success = profile_get_raw_data(index, offset, size, &data[6]);

        } break;

        case AMC_SET_PROFILE_NAME:
            success = profile_set_name(data[2], data[3], &data[4]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_SELECT_PROFILE:
            success = profile_select(data[2], false);
            data[2] = success ? 0 : 1;
            break;
        case AMC_SET_TRAVAL: {
            profile = data[2];
            mode = data[3];
            act_pt = data[4] | (data[5] << 8);
            sens = data[6] | (data[7] << 8);
            rls_sens = data[8] | (data[9] << 8);
            entire = data[10];

            if (!entire) {
                for (uint8_t i = 0, j = 11; i < MATRIX_ROWS; i++, j += 3) {
                    memcpy(&row_mask[i], &data[j], 3);
                }
            }

            success = profile_set_traval(profile, mode, act_pt, sens, rls_sens, entire, row_mask);
            data[2] = success ? 0 : 1;
        } break;
        case AMC_SET_ADVANCE_MODE:
            success = profile_set_adv_mode(&data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_GET_REALTIME_TRAVEL:
            success = get_realtime_travel(&data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_SET_SOCD:
            success = profile_set_socd(&data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_SAVE_PROFILE:
            success = profile_save(data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_CLEAR_KEYS: {
            profile = data[2];
            for (uint8_t i = 0, j = 3; i < MATRIX_ROWS; i++, j += 3) {
                memcpy(&row_mask[i], &data[j], 3);
            }
            success = profile_clear_keys(profile, row_mask);
            data[2] = success ? 0 : 1;
        } break;

        case AMC_RESET_PROFILE:
            success = profile_reset(data[2]);
            if (data[2] == profile_get_current_index()) {
                update_travel_configs();
            }
            data[2] = success ? 0 : 1;
            break;

        case AMC_GET_CURVE:
            game_controller_get_curve(&data[2]);
            break;

        case AMC_SET_CURVE:
            success = game_controller_set_curve((point_t *)&data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_GET_GAME_CONTROLLER_MODE:
            success = game_controller_mode_get(&data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_SET_GAME_CONTROLLER_MODE:
            success = game_controller_mode_set(data[2]);
            data[2] = success ? 0 : 1;
            break;

        case AMC_CALIBRATE:
            success = set_calibrate(&data[2]);
            data[2] = success ? 0 : 1;
            data[3] = switch_data[switch_index].curve_data.normal_btn_dead_val & 0xFF;
            data[4] = (switch_data[switch_index].curve_data.normal_btn_dead_val >> 8) & 0xFF;
            break;

        case AMC_GET_CALIBRATE_STATE:
            get_calibrate_state(&data[2]);
            break;

        case AMC_GET_CALIBRATED_VALUE:
            success = get_calibrated_value(data[2], data[3], &data[5]);
            data[4] = success ? 0 : 1;
            break;

        case AMC_GET_SWITCH:
            switch_id_get(&data[2]);
            break;

        case AMC_SET_SWITCH:
            success = switch_id_set(&data[2]);
            data[2] = success ? 0 : 1;
            break;
#ifdef Mechanical_Magnetic_Switch_Enble
        case AMC_GET_MECHANICAL_AXIS:
            get_mechanical_axis_status(&data[2]);
            break;
#endif
        default:
            return;
            break;
    }
    interface_raw_send(data, length);
}

void analog_matrix_indicator(void)
{
    if (!rgb_matrix_is_enabled())
        return;

    if (cali_state == CALIB_FULL_TRAVEL_MANUAL) {
        rgb_matrix_set_color_all(150, 0, 150);
        rgb_flash_flg_set(true);
        for (uint8_t r = 0; r < MATRIX_ROWS; r++)
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                if ((analog_matrix_mask[r] & (0x01 << c)) == 0)
                    continue;

                // clang-format off
                if (calib_state_matrix[r] & (0x01 << c)) {
                    // clang-format on
                    if (last_calib_row == r && last_calib_col == c && timer_elapsed32(calib_ind_timer) < 500)
                        continue;

                    uint8_t index = g_led_config.matrix_co[r][c];
                    rgb_matrix_set_color(index, 0, 255, 0);
                } else if (manual_calib_zero_invalid[r] & (0x01 << c)) {
                    uint8_t index = g_led_config.matrix_co[r][c];
                    rgb_matrix_set_color(index, 255, 0, 0);
                }
            }
        return;
    }
    profile_indication();
}

inline matrix_row_t analog_matrix_get_row(uint8_t row)
{
    return virtual_matrix[row];
}
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
void profile_changed_notify(uint8_t profile)
{
    static uint8_t last_profile = 0xFF;
    if (profile != last_profile) {
        uint8_t data[32] = {0};
        data[0] = 0xA9;
        data[1] = AMC_SELECT_PROFILE;
        data[2] = profile;
        last_profile = profile;

        interface_raw_send(data, 32);
    }
}
#endif
