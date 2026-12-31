/* Copyright 2023 @ Keychron (https://www.keychron.com)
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

#include "config.h"
#include "raw_config.h"
#include "interface.h"
#include "eemap.h"
#include "matrix.h"
#include "keychron_common.h"
#include "analog_matrix.h"
#include "game_controller_common.h"
#include "rgb_matrix.h"
#include "log.h"
#include "timer.h"
#include "eeconfig.h"
#include "eeprom.h"
#include "profile.h"
#include "action_socd.h"
#include "action.h"
#include "usr_gpio.h"

extern void rgb_flash_flg_set(bool val);

#ifdef ANANLOG_MATRIX
/**********KC_P********************/
#ifndef PROF_TRIG_KEY_ROW
#define PROF_TRIG_KEY_ROW 2
#endif

#ifndef PROF_TRIG_KEY_COL
#define PROF_TRIG_KEY_COL 10
#endif
/**********KC_Z********************/
#ifndef PROF_1_KEY_ROW
#define PROF_1_KEY_ROW 4
#endif

#ifndef PROF_1_KEY_COL
#define PROF_1_KEY_COL 2
#endif
/**********KC_X********************/
#ifndef PROF_2_KEY_ROW
#define PROF_2_KEY_ROW 4
#endif

#ifndef PROF_2_KEY_COL
#define PROF_2_KEY_COL 3
#endif
/**********KC_C********************/
#ifndef PROF_3_KEY_ROW
#define PROF_3_KEY_ROW 4
#endif

#ifndef PROF_3_KEY_COL
#define PROF_3_KEY_COL 4
#endif

#define KEY_MASK(r, c) (virtual_matrix[r] & (1 << c))

enum {
    ADV_MODE_CLEAR = 0,
    ADV_MODE_OKMC,
    ADV_MODE_GAME_CONTROLLER,
    ADV_MODE_TOGGLE,
    ADV_MODE_DKR,
    ADV_MODE_TURBO,
};

extern uint8_t profile_gobal_mode[PROFILE_COUNT];
extern uint16_t default_profiles[PROFILE_COUNT][MATRIX_ROWS][MATRIX_COLS];

static analog_matrix_profile_t profile[PROFILE_COUNT];
static uint8_t current_profile_index;
static analog_matrix_profile_t *cur_prof = &profile[0]; // current profile
uint8_t prof_combo = 0;
static uint8_t prof_ind_state = 0;
static uint32_t pro_ind_timer = 0;

static uint8_t switch_idx = 0;

#ifdef PROFILE_GPIO_LED_PINS
static gpio_pin_t profile_gpio_led_pins[] = PROFILE_GPIO_LED_PINS;
static bool profile_gpio_led_initialized;
#ifdef PROFILE_GPIO_LED_STARTUP_MS
static bool profile_gpio_led_startup_active;
static uint32_t profile_gpio_led_startup_timer;
#endif

static void profile_gpio_led_init(void)
{
    /* profile_init(true) is also called by the Fn+J+Z factory reset path.
     * Reconfiguring an already active output low there causes a visible blink. */
    if (profile_gpio_led_initialized)
        return;

    for (uint8_t i = 0; i < sizeof(profile_gpio_led_pins) / sizeof(profile_gpio_led_pins[0]); i++) {
        gpio_pin_output_init(profile_gpio_led_pins[i],
#ifdef PROFILE_GPIO_LED_STARTUP_MS
                             1
#else
                             0
#endif
        );
    }
    profile_gpio_led_initialized = true;
#ifdef PROFILE_GPIO_LED_STARTUP_MS
    profile_gpio_led_startup_active = true;
    profile_gpio_led_startup_timer = timer_read32();
#endif
}

static void profile_gpio_led_update(uint8_t profile_index)
{
#ifdef PROFILE_GPIO_LED_STARTUP_MS
    if (profile_gpio_led_startup_active)
        return;
#endif
    for (uint8_t i = 0; i < sizeof(profile_gpio_led_pins) / sizeof(profile_gpio_led_pins[0]); i++) {
        gpio_state_set(profile_gpio_led_pins[i], i == profile_index);
    }
}

static void profile_gpio_led_task(void)
{
#ifdef PROFILE_GPIO_LED_STARTUP_MS
    if (profile_gpio_led_startup_active &&
        timer_elapsed32(profile_gpio_led_startup_timer) >= PROFILE_GPIO_LED_STARTUP_MS) {
        profile_gpio_led_startup_active = false;
        profile_gpio_led_update(current_profile_index);
    }
#endif
}

void profile_gpio_led_suspend(void)
{
#ifdef PROFILE_GPIO_LED_STARTUP_MS
    profile_gpio_led_startup_active = false;
#endif
    for (uint8_t i = 0; i < sizeof(profile_gpio_led_pins) / sizeof(profile_gpio_led_pins[0]); i++) {
        gpio_state_set(profile_gpio_led_pins[i], 0);
    }
}

void profile_gpio_led_wakeup(void)
{
    profile_gpio_led_update(current_profile_index);
}
#endif

void profile_update_index(uint8_t idx);

#ifdef PROFILE_SWITCH_ENABLE
#define PROFILE_SWITCH_DEBOUNCE_MS 50U

static gpio_pin_t profile_switch_pins[] = PROFILE_SWITCH_PINS;
static uint8_t profile_switch_stable_raw;
static uint8_t profile_switch_candidate_raw;
static uint32_t profile_switch_timer;

static uint8_t profile_switch_read_raw(void)
{
    uint8_t z1 = gpio_state_read(profile_switch_pins[0]);
    if (sizeof(profile_switch_pins) / sizeof(profile_switch_pins[0]) == 1) {
        return z1;
    }

    uint8_t z2 = gpio_state_read(profile_switch_pins[1]);
    return (z2 << 1) | z1;
}

static bool profile_switch_decode(uint8_t raw, uint8_t *profile_index)
{
    uint8_t profile_number;

    switch (raw) {
        case 0:
            profile_number = PROFILE_SWITCH_RAW_0_PROFILE;
            break;
        case 1:
            profile_number = PROFILE_SWITCH_RAW_1_PROFILE;
            break;
        case 2:
            profile_number = PROFILE_SWITCH_RAW_2_PROFILE;
            break;
        case 3:
            profile_number = PROFILE_SWITCH_RAW_3_PROFILE;
            break;
        default:
            return false;
    }

    if (profile_number == 0 || profile_number > PROFILE_COUNT) {
        return false;
    }
    *profile_index = profile_number - 1;
    return true;
}

static void profile_switch_apply(uint8_t raw)
{
    uint8_t profile_index;

    if (profile_switch_decode(raw, &profile_index)) {
        profile_select(profile_index, false);
        profile_update_index(profile_index);
    }
}

static void profile_switch_init(void)
{
    for (uint8_t i = 0; i < sizeof(profile_switch_pins) / sizeof(profile_switch_pins[0]); i++) {
        gpio_pin_input_init(profile_switch_pins[i]);
    }

    profile_switch_stable_raw = profile_switch_read_raw();
    profile_switch_candidate_raw = profile_switch_stable_raw;
    profile_switch_timer = timer_read32();
    profile_switch_apply(profile_switch_stable_raw);
}

static void profile_switch_task(void)
{
    uint8_t raw = profile_switch_read_raw();

    if (raw != profile_switch_candidate_raw) {
        profile_switch_candidate_raw = raw;
        profile_switch_timer = timer_read32();
    }

    if (profile_switch_candidate_raw != profile_switch_stable_raw &&
        timer_elapsed32(profile_switch_timer) >= PROFILE_SWITCH_DEBOUNCE_MS) {
        profile_switch_stable_raw = profile_switch_candidate_raw;
        profile_switch_apply(profile_switch_stable_raw);
    }
}
#endif

void profile_update_index(uint8_t idx)
{
    uint8_t data[HID_RAW_USAGE_IN_SIZE] = {0xa9, 0x11, 0x02};
    data[3] = idx;
#ifdef KB_DIP_SHARED_PROFILE_LAYER
    (void)interface_raw_try_notify(data);
#else
    interface_raw_send(data, sizeof(data));
#endif
}

#ifdef DIP_3POS_FUNC_ENABLE
static void apply_dip_profile(uint8_t position)
{
    if (position == 0 || position > PROFILE_COUNT)
        return;
#ifdef KB_DIP_SHARED_PROFILE_LAYER
    /* One debounced PA08 sample selects both the profile and its base layer. */
    extern bool dip_switch_update_kb(uint8_t index, bool active);
    dip_switch_update_kb(0, position == 2);
#endif
    if (profile_select(position - 1, false))
        profile_update_index(position - 1);
}
#endif

void profile_init(bool reset)
{
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_init();
#endif
    switch_idx = switch_index_get();
    if (reset) {
        // Write default profile setting
        current_profile_index = 0;
        for (uint8_t i = 0; i < PROFILE_COUNT; i++)
            profile_reset(i);
        uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_CURRENT_PROFILE;
        eeprom_update_block(&current_profile_index, (uint8_t *)addr, 1);
    } else {
        if (eeconfig_is_kb_datablock_valid()) {
            eeprom_read_block(&current_profile_index, (const void *)(EECONFIG_BASE_SIZE + OFFSET_CURRENT_PROFILE),
                              sizeof(current_profile_index));
            eeprom_read_block(profile, (const void *)(EECONFIG_BASE_SIZE + OFFSET_PROFILES_START), sizeof(profile));
        } else {
            current_profile_index = 0;
            memset(profile, 0, sizeof(profile));
        }

        if (current_profile_index >= PROFILE_COUNT)
            current_profile_index = 0;
#ifdef PROFILE_BOOT_PROFILE_0
        /* Always start on profile 0; runtime switching still persists as before. */
        current_profile_index = 0;
#endif

        cur_prof = &profile[current_profile_index];

        for (uint8_t i = 0; i < PROFILE_COUNT; i++) {
            if (profile[i].global.mode == 0)
                profile[i].global.mode = profile_gobal_mode[i]; // global mode can't be 0

            // Restore the default value if the setting is out of range.
            if (profile[i].global.act_pt == 0 ||
                profile[i].global.act_pt > (switch_data[switch_idx].curve_data.full_travel_unit -
                                            switch_data[switch_idx].curve_data.btm_dead_travel))
                profile[i].global.act_pt = DEFAULT_ACTUATION_POINT;
            if (profile[i].global.rpd_trig_sen == 0 ||
                profile[i].global.rpd_trig_sen > (switch_data[switch_idx].curve_data.full_travel_unit -
                                                  switch_data[switch_idx].curve_data.btm_dead_travel))
                profile[i].global.rpd_trig_sen = DEFAULT_RAPID_TRIGGER_SENSITIVITY;
            if (profile[i].global.rpd_trig_sen_deact == 0 ||
                profile[i].global.rpd_trig_sen > (switch_data[switch_idx].curve_data.full_travel_unit -
                                                  switch_data[switch_idx].curve_data.btm_dead_travel))
                profile[i].global.rpd_trig_sen_deact = profile[i].global.rpd_trig_sen;
        }
    }
#ifdef DIP_3POS_FUNC_ENABLE
    if (dip_3pos_func_val_get() == DIP_PROFILE) {
        uint8_t dip_sta = get_3pos_dip_sw_state();
        apply_dip_profile(dip_sta);
    }
#endif
#ifdef PROFILE_SWITCH_ENABLE
    profile_switch_init();
#endif
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_update(current_profile_index);
#endif
}

analog_matrix_profile_t *profile_get(uint8_t index)
{
    return &profile[index];
}

analog_matrix_profile_t *profile_get_current(void)
{
    return cur_prof;
}

uint8_t profile_get_current_index(void)
{
    return current_profile_index;
}

bool profile_select(uint8_t prof_idx, bool indication)
{
    if (prof_idx >= PROFILE_COUNT)
        return false;

    if (prof_idx != current_profile_index) {
        extern void clear_profile_runtime(void);
        clear_profile_runtime();

        current_profile_index = prof_idx;

        cur_prof = &profile[prof_idx];
        update_travel_configs();

        eeprom_update_dword(EECONFIG_KEYBOARD, (EECONFIG_KB_DATA_VERSION));
        uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_CURRENT_PROFILE;
        eeprom_update_block(&prof_idx, (uint8_t *)addr, 1);
    }
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_update(current_profile_index);
#endif
    if (indication) {
#ifdef LED_MATRIX_ENABLE
        if (!led_matrix_is_enabled())
            led_matrix_enable_noeeprom();
#endif
#ifdef RGB_MATRIX_ENABLE
//        if (!rgb_matrix_is_enabled()) rgb_matrix_enable_noeeprom();
#endif
        pro_ind_timer = timer_read32();
        prof_ind_state = 0x86;
    }

    return true;
}

bool profile_get_raw_data(uint8_t prof_idx, uint16_t offset, uint8_t size, uint8_t *data)
{
    if (prof_idx >= PROFILE_COUNT || size > 26 || offset + size > sizeof(profile)) {
        return false;
    }

    memset(data, 0, size);

    if (offset + size > PROFILE_SIZE) {
        size = PROFILE_SIZE - offset;
    }
    memcpy(data, (uint8_t *)(&profile[prof_idx]) + offset, size);
    return true;
}

bool profile_set_traval(uint8_t prof_idx, uint8_t mode, uint16_t act_pt, uint16_t sens, uint16_t rls_sens, bool global,
                        uint32_t row[])
{

    analog_matrix_profile_t *prof = profile_get(prof_idx);

    // Check validity
    if (prof_idx >= PROFILE_COUNT || mode > AKM_RAPID || act_pt < 0 ||
        act_pt > (switch_data[switch_idx].curve_data.full_travel_unit -
                  switch_data[switch_idx].curve_data.btm_dead_travel) ||
        sens > (switch_data[switch_idx].curve_data.full_travel_unit -
                switch_data[switch_idx].curve_data.btm_dead_travel) ||
        rls_sens > (switch_data[switch_idx].curve_data.full_travel_unit -
                    switch_data[switch_idx].curve_data.btm_dead_travel) ||
        (global && (mode == AKM_GLOBAL))) {
        return false;
    }

    if (global) {
        prof->global.mode = mode;
        prof->global.act_pt = act_pt;
        prof->global.rpd_trig_sen = sens;
        prof->global.rpd_trig_sen_deact = rls_sens;
        memset(row, 0xFF, sizeof(row[0]) * MATRIX_ROWS);
    } else {
        for (uint8_t r = 0; r < MATRIX_ROWS; r++)
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                if (row[r] & (0x01 << c)) {
                    prof->key_config[r][c].mode = mode;
                    prof->key_config[r][c].act_pt = act_pt;
                    prof->key_config[r][c].rpd_trig_sen = sens;
                    prof->key_config[r][c].rpd_trig_sen_deact = rls_sens;

                    if (prof_idx == profile_get_current_index())
                        update_key_config(r, c);
                }
            }
    }
    LOG_RF("%s:profile_0_0_act_pt:%03x\n\r", __func__, profile[0].key_config[0][0].act_pt);
    return true;
}
static okmc_config_t okmc_config;
bool profile_set_adv_mode(uint8_t *data)
{
    uint8_t prof_idx = data[0];
    if (prof_idx >= PROFILE_COUNT)
        return false;

    uint8_t mode = data[1];
    uint8_t row = data[2];
    uint8_t col = data[3];
    uint8_t index = data[4];

    if (row >= MATRIX_ROWS || col >= MATRIX_COLS)
        return false;
    memset(&okmc_config, 0, sizeof(okmc_config));
    analog_matrix_profile_t *prof = profile_get(prof_idx);
    analog_key_config_t *p_key_cfg = &prof->key_config[row][col];

    switch (mode) {
        case ADV_MODE_CLEAR:
            p_key_cfg->adv_mode = 0;
            p_key_cfg->adv_mode_data = 0;
            break;

        case ADV_MODE_OKMC:
            if (index >= OKMC_COUNT)
                return false;

            okmc_config.travel.shallow_act = data[5] | (data[6] << 8);
            okmc_config.travel.shallow_deact = data[7] | (data[8] << 8);
            okmc_config.travel.deep_act = data[9] | (data[10] << 8);
            okmc_config.travel.deep_deact = data[11] | (data[12] << 8);
            memcpy(okmc_config.keycode, &data[13], sizeof(okmc_config.keycode));
            memcpy(okmc_config.action, &data[21], sizeof(okmc_config.action));

            prof->okmc[index] = okmc_config;
            p_key_cfg->adv_mode = AKM_DKS;
            p_key_cfg->okmc_idx = index;
            break;

        case ADV_MODE_GAME_CONTROLLER:
            if (index >= GC_BUTTON_MAX)
                return false;

            p_key_cfg->adv_mode = AKM_GAMEPAD;
            p_key_cfg->js_axis = index;
            break;

        case ADV_MODE_TOGGLE:
            p_key_cfg->adv_mode = AKM_TOGGLE;
            p_key_cfg->adv_mode_data = 0;
            break;

#ifdef REPEAT_KEY_ENABLE
#ifdef DKR_ENABLE
        case ADV_MODE_DKR: // fall through
#endif
#ifdef TURBO_ENABLE
        case ADV_MODE_TURBO:
#endif
        {
            extern uint8_t repeat_key_list_count;
            if (repeat_key_list_count >= 20)
                return false;
            uint8_t freq = data[4];
            if (freq > 100 || freq < 1)
                return false;

#if defined(DKR_ENABLE) && defined(TURBO_ENABLE)
            p_key_cfg->adv_mode = (mode == ADV_MODE_TURBO) ? AKM_TURBO : AKM_DKR;
#elif defined(DKR_ENABLE)
                p_key_cfg->adv_mode = AKM_DKR;
#else
                p_key_cfg->adv_mode = AKM_TURBO;
#endif
            p_key_cfg->freq = freq;
        } break;
#endif

        default:
            return false;
    }

    if (prof_idx == profile_get_current_index()) {
        update_key_config(row, col);
#ifdef REPEAT_KEY_ENABLE
        if (mode == ADV_MODE_CLEAR) {
            extern void repeat_key_list_remove(uint8_t row, uint8_t col);
            repeat_key_list_remove(row, col);
        }
#endif
    }

    return true;
}

bool profile_set_socd(uint8_t *data)
{
    uint8_t prof_idx = data[0];
    uint8_t row1 = data[1];
    uint8_t col1 = data[2];
    uint8_t row2 = data[3];
    uint8_t col2 = data[4];
    uint8_t index = data[5];
    uint8_t type = data[6];
    if (prof_idx >= PROFILE_COUNT || row1 >= MATRIX_ROWS || col1 >= MATRIX_COLS || row2 >= MATRIX_ROWS ||
        col2 >= MATRIX_COLS || index >= SOCD_COUNT || type >= SOCD_PRI_MAX)
        return false;
    // Same key is not allowed
    if (type && row1 == row2 && col1 == col2)
        return false;
    analog_matrix_profile_t *prof = &profile[prof_idx];
    if (type) {
        prof->socd[index].key_1_row = row1;
        prof->socd[index].key_1_col = col1;
        prof->socd[index].key_2_row = row2;
        prof->socd[index].key_2_col = col2;
        prof->socd[index].type = type;
    } else {
        memset(&prof->socd[index], 0, sizeof(socd_config_t));
    }
    return true;
}


bool profile_reset(uint8_t prof_index)
{
    if (prof_index >= PROFILE_COUNT)
        return false;

    if (prof_index == current_profile_index) {
        extern void clear_profile_runtime(void);
        clear_profile_runtime();
    }

    analog_matrix_profile_t *prof = &profile[prof_index];
    memset(prof, 0, sizeof(profile[0]));
    // Default
    prof->global.mode = profile_gobal_mode[prof_index];
    prof->global.act_pt = DEFAULT_ACTUATION_POINT;
    prof->global.rpd_trig_sen_deact = prof->global.rpd_trig_sen = DEFAULT_RAPID_TRIGGER_SENSITIVITY;
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            prof->key_config[r][c].mode = default_profiles[prof_index][r][c] & 0x3;
            prof->key_config[r][c].adv_mode = (default_profiles[prof_index][r][c] >> 2) & 0x07;
            if (prof->key_config[r][c].adv_mode == AKM_GAMEPAD) {
                prof->key_config[r][c].js_axis = default_profiles[prof_index][r][c] >> 5;
            }
        }
    cur_prof = &profile[current_profile_index];
    uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_PROFILES_START + prof_index * sizeof(analog_matrix_profile_t);
    eeprom_update_block(prof, (uint8_t *)addr, sizeof(profile[0]));
    return true;
}

static void profile_clear_key(uint8_t prof_index, uint8_t row, uint8_t col)
{
    if (prof_index >= PROFILE_COUNT)
        return;

    analog_matrix_profile_t *prof = &profile[prof_index];
    analog_key_config_t *key = &prof->key_config[row][col];
    socd_config_t *socd;

    // Clear relative OKMC(DKS)
    if (key->adv_mode == AKM_DKS) {
        if (prof_index == current_profile_index) {
            extern void okmc_release_for_idx(const analog_matrix_profile_t *, uint8_t);
            okmc_release_for_idx(prof, key->okmc_idx);
        }

        okmc_config_t *okmc = &prof->okmc[key->okmc_idx];
        memset(okmc, 0, sizeof(okmc_config_t));
        key->okmc_idx = 0xFF;
    }

    // Reset key
    memset(key, 0, sizeof(analog_key_config_t));
    key->mode = default_profiles[prof_index][row][col] & 0x3;
    key->adv_mode = (default_profiles[prof_index][row][col] >> 2) & 0x07;
    if (key->adv_mode == AKM_GAMEPAD) {
        key->js_axis = default_profiles[prof_index][row][col] >> 5;
    }

    // Clear SOCD
    for (uint8_t i = 0; i < SOCD_COUNT; i++) {
        socd = &prof->socd[i];
        if (socd->type) {
            if ((socd->key_1_row == row && socd->key_1_col == col) ||
                (socd->key_2_row == row && socd->key_2_col == col)) {
                memset(socd, 0, sizeof(socd_config_t));
            }
        }
    }

    if (prof_index == current_profile_index)
        update_key_config(row, col);
}

bool profile_clear_keys(uint8_t prof_index, uint32_t row[])
{
    if (prof_index >= PROFILE_COUNT)
        return false;

    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            if (row[r] & (0x01 << c)) {
                profile_clear_key(prof_index, r, c);
            }
        }

    return true;
}

bool profile_save(uint8_t prof_index)
{
    if (prof_index >= PROFILE_COUNT)
        return false;

    analog_matrix_profile_t *prof = &profile[prof_index];
    uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_PROFILES_START + prof_index * sizeof(analog_matrix_profile_t);
    if (!eeconfig_is_kb_datablock_valid())
        eeprom_update_dword(EECONFIG_KEYBOARD, (EECONFIG_KB_DATA_VERSION));
    eeprom_update_block(prof, (uint8_t *)addr, sizeof(analog_matrix_profile_t));
    return true;
}

#ifdef DIP_3POS_FUNC_ENABLE
static dip_switch_state_t profile_switch_state = {0, 0, 0, 300, get_3pos_dip_sw_state};
#endif

void process_profile_select_combo(void)
{
    extern matrix_row_t virtual_matrix[MATRIX_ROWS];
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_task();
#endif
#ifdef PROFILE_SWITCH_ENABLE
    profile_switch_task();
#endif
#ifdef DIP_3POS_FUNC_ENABLE
    uint8_t dip_sta = 0;
#endif

#ifdef PROFILE_COMB_KEY
    extern void profile_changed_notify(uint8_t prof_idx);
    if (prof_combo & KEY_PRESS_FN) {
        if ((prof_combo & KEY_PRESS_P) == 0 && KEY_MASK(PROF_TRIG_KEY_ROW, PROF_TRIG_KEY_COL)) {
            prof_combo |= KEY_PRESS_P;
        } else if ((prof_combo & KEY_PRESS_P) && KEY_MASK(PROF_TRIG_KEY_ROW, PROF_TRIG_KEY_COL) == 0) {
            prof_combo &= ~KEY_PRESS_P;
        }

        if ((prof_combo & KEY_PRESS_PROF_COMBO) == KEY_PRESS_PROF_COMBO) {
            // action_clr_all_keys();
            if (COUNT_PRESSED_KEYS() < 4) {
                if (KEY_MASK(PROF_1_KEY_ROW, PROF_1_KEY_COL)) {
                    profile_select(0, true);
                    profile_update_index(0);
                    profile_changed_notify(0);
                } else if (KEY_MASK(PROF_2_KEY_ROW, PROF_2_KEY_COL)) {
                    profile_select(1, true);
                    profile_update_index(1);
                    profile_changed_notify(1);
                } else if (KEY_MASK(PROF_3_KEY_ROW, PROF_3_KEY_COL)) {
                    profile_select(2, true);
                    profile_update_index(2);
                    profile_changed_notify(2);
                }
            }
        }
    }
#endif
#ifdef DIP_3POS_FUNC_ENABLE
#ifdef KB_DIP_SHARED_PROFILE_LAYER
    /* Read PA08 once after the stored switch mode has been loaded. */
    static uint8_t dip_fun_sta_pre = 0;
#else
    static uint8_t dip_fun_sta_pre = DIP_PROFILE;
#endif
    uint8_t dip_fun_sta = dip_3pos_func_val_get();
    if (dip_fun_sta == DIP_PROFILE) {
        if (dip_fun_sta != dip_fun_sta_pre) {
            dip_sta = get_3pos_dip_sw_state();
#ifdef KB_DIP_SHARED_PROFILE_LAYER
            profile_switch_state.state_old = dip_sta;
            profile_switch_state.debounce_active = false;
#endif
        } else {
            dip_sta = get_dip_state_debounce(&profile_switch_state);
        }
        apply_dip_profile(dip_sta);
    }
    dip_fun_sta_pre = dip_fun_sta;
#endif
}

bool profile_set_name(uint8_t prof_idx, uint8_t len, uint8_t *name)
{
    if (prof_idx >= PROFILE_COUNT || len > 28)
        return false;

    memset(profile[prof_idx].name, 0, PROFILE_NAME_LEN);
    memcpy(profile[prof_idx].name, name, len);

    return true;
}

bool process_record_profile(uint16_t keycode, keyrecord_t *record)
{
    switch (keycode) {
        case PROF1:
        case PROF2:
#if PROFILE_COUNT > 2
        case PROF3:
#endif
            if (record->event.pressed)
                profile_select(keycode - PROF1, true);
            return false; // Skip all further processing of this key

#ifdef PROFILE_COMB_KEY
        case MO(0)... MO(15):
            if (record->event.pressed)
                prof_combo |= KEY_PRESS_FN;
            else
                prof_combo &= ~KEY_PRESS_FN;
            break;
#endif

        default:
            break;
    }
    // extern matrix_row_t matrix[MATRIX_ROWS];
    // if((prof_combo & KEY_PRESS_FN) && (matrix[PROF_TRIG_KEY_ROW] & (1 << PROF_TRIG_KEY_COL)))
    // {
    //    return false;
    // }
    return true;
}

void profile_indication_enable(void)
{
    pro_ind_timer = timer_read32();
    prof_ind_state = 1;
}

void profile_indication_timer_check(void)
{
    if (pro_ind_timer && timer_elapsed32(pro_ind_timer) > 500) {
        if ((prof_ind_state++ & 0xF) > 6) {
            pro_ind_timer = prof_ind_state = 0;
            rgb_flash_flg_set(false);
#ifdef LED_MATRIX_ENABLE
            if (!led_matrix_is_enabled())
                led_matrix_disable_noeeprom();
#endif
#ifdef RGB_MATRIX_ENABLE
            eeprom_read_block(&rgb_matrix_config, EECONFIG_RGB_MATRIX, sizeof(rgb_matrix_config));
            if (!rgb_matrix_config.mode) {
                eeconfig_update_rgb_matrix_default();
            }

            if (!rgb_matrix_is_enabled())
                rgb_matrix_disable_noeeprom();
#endif
        } else {
            pro_ind_timer = timer_read32();
        }
    }
}

void profile_indication(void)
{
    if (prof_ind_state) {
        static uint8_t prof_led_list[3] = PROFILE_LED_MATRIX_LIST;
        rgb_matrix_set_color_all(prof_ind_state % 2 ? 0 : 255, 0, 0);
        rgb_flash_flg_set(true);
        if (prof_ind_state & 0x80) {
            rgb_matrix_set_color(prof_led_list[current_profile_index], prof_ind_state % 2 ? 0 : 255,
                                 prof_ind_state % 2 ? 0 : 255, prof_ind_state % 2 ? 0 : 255);
        }
    }
}
#endif
