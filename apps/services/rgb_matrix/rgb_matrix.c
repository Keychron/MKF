/* Copyright 2017 Jason Williams
 * Copyright 2017 Jack Humbert
 * Copyright 2018 Yiancar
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
#define DBG_TAG "svc rgb_matrix"

#include <string.h>
#include <math.h>

#include "log.h"
#include "config.h"
#include "timer.h"
#include "eeprom.h"
#include "eeconfig.h"
#include "lib8tion.h"
#include "rgb_matrix.h"
#include "indicators_effect.h"
#include "rgb_matrix_center.h"
#ifdef OPENRGB_ENABLE
#include "openrgb.h"
#endif

#ifndef RGB_MATRIX_CENTER
#define RGB_MATRIX_CENTER                                    \
        {                                                        \
            (RGB_MATRIX_COORDINATE_MIN_X + RGB_MATRIX_COORDINATE_MAX_X) / 2, \
            (RGB_MATRIX_COORDINATE_MIN_Y + RGB_MATRIX_COORDINATE_MAX_Y) / 2  \
        }
#endif
static const led_point_t k_rgb_matrix_center = RGB_MATRIX_CENTER;

__attribute__((weak)) RGB rgb_matrix_hsv_to_rgb(HSV hsv)
{
    return hsv_to_rgb(hsv);
}

// Generic effect runners
#include "rgb_matrix_runners.inc"

// ------------------------------------------
// -----Begin rgb effect includes macros-----
#define RGB_MATRIX_EFFECT(name)
#define RGB_MATRIX_CUSTOM_EFFECT_IMPLS

#include "rgb_matrix_effects.inc"
#ifdef RGB_MATRIX_CUSTOM_KB
#include "rgb_matrix_kb.inc"
#endif
#ifdef RGB_MATRIX_CUSTOM_USER
#include "rgb_matrix_user.inc"
#endif

#undef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
#undef RGB_MATRIX_EFFECT
// -----End rgb effect includes macros-------
// ------------------------------------------

// globals
rgb_config_t rgb_matrix_config; // TODO: Use the g_ prefix for consistency with other global variables.
uint32_t g_rgb_timer;
#ifdef RGB_MATRIX_FRAMEBUFFER_EFFECTS
uint8_t g_rgb_frame_buffer[MATRIX_ROWS][MATRIX_COLS] = {{0}};
#endif // RGB_MATRIX_FRAMEBUFFER_EFFECTS
#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
last_hit_t g_last_hit_tracker;
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED

// internals
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
static bool driver_shutdown = false;
#endif
static bool suspend_state = false;
static bool rgb_last_init = false;
static bool rgb_last_timeout = false;
static bool rgb_buff_timeout = false;
static led_flags_t rgb_last_flags = RGB_MATRIX_DEFAULT_FLAG;
static led_flags_t rgb_buff_flags = RGB_MATRIX_DEFAULT_FLAG;
static uint8_t rgb_last_enable = UINT8_MAX;
static uint8_t rgb_buff_enable = UINT8_MAX;
static uint8_t rgb_last_effect = UINT8_MAX;
static uint8_t rgb_buff_effect = UINT8_MAX;
static effect_params_t rgb_effect_params = {0, RGB_MATRIX_DEFAULT_FLAG, false};
static rgb_task_states rgb_task_state = SYNCING;
static uint32_t rgb_matrix_timeout = RGB_MATRIX_TIMEOUT;
static uint32_t rgb_anykey_timer;

// double buffers
static uint32_t rgb_timer_buffer;
#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
static last_hit_t last_hit_buffer;
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED

uint8_t rgb_regions[RGB_MATRIX_LED_COUNT];

EECONFIG_DEBOUNCE_HELPER(rgb_matrix, EECONFIG_RGB_MATRIX, rgb_matrix_config);

void rgb_matrix_increase_val_helper(bool write_to_eeprom);
void rgb_matrix_set_flags_eeprom_helper(led_flags_t flags, bool write_to_eeprom);

void eeconfig_update_rgb_matrix(void)
{
    eeconfig_flush_rgb_matrix(true);
}

void eeconfig_update_rgb_matrix_default(void)
{
    LOG_I("eeconfig_update_rgb_matrix_default\n");
    rgb_matrix_config.enable = 1;
    rgb_matrix_config.mode = RGB_MATRIX_DEFAULT_MODE;
    rgb_matrix_config.hsv = (HSV){RGB_MATRIX_DEFAULT_HUE, RGB_MATRIX_DEFAULT_SAT, RGB_MATRIX_DEFAULT_VAL};
    rgb_matrix_config.speed = RGB_MATRIX_DEFAULT_SPD;
    rgb_matrix_config.flags = RGB_MATRIX_DEFAULT_FLAG;
    eeconfig_flush_rgb_matrix(true);
}

void eeconfig_debug_rgb_matrix(void)
{
    LOG_I("rgb_matrix_config EEPROM\n");
    LOG_I("rgb_matrix_config.enable = %d\n", rgb_matrix_config.enable);
    LOG_I("rgb_matrix_config.mode = %d\n", rgb_matrix_config.mode);
    LOG_I("rgb_matrix_config.hsv.h = %d\n", rgb_matrix_config.hsv.h);
    LOG_I("rgb_matrix_config.hsv.s = %d\n", rgb_matrix_config.hsv.s);
    LOG_I("rgb_matrix_config.hsv.v = %d\n", rgb_matrix_config.hsv.v);
    LOG_I("rgb_matrix_config.speed = %d\n", rgb_matrix_config.speed);
    LOG_I("rgb_matrix_config.flags = %d\n", rgb_matrix_config.flags);
}

void rgb_matrix_reload_from_eeprom(void)
{
    rgb_matrix_disable_noeeprom();
    /* Reset back to what we have in eeprom */
    eeconfig_init_rgb_matrix();
    eeconfig_debug_rgb_matrix(); // display current eeprom values
    if (rgb_matrix_config.enable) {
        rgb_matrix_mode_noeeprom(rgb_matrix_config.mode);
    }
}

__attribute__((weak)) uint8_t rgb_matrix_map_row_column_to_led_kb(uint8_t row, uint8_t column, uint8_t *led_i)
{
    (void)row;
    (void)column;
    (void)led_i;
    return 0;
}

uint8_t rgb_matrix_map_row_column_to_led(uint8_t row, uint8_t column, uint8_t *led_i)
{
    uint8_t led_count = rgb_matrix_map_row_column_to_led_kb(row, column, led_i);
    uint8_t led_index = g_led_config.matrix_co[row][column];
    if (led_index != NO_LED && led_index < RGB_MATRIX_LED_COUNT && led_count < LED_HITS_TO_REMEMBER) {
        led_i[led_count] = led_index;
        led_count++;
    }
    return led_count;
}

void rgb_matrix_power(bool enable)
{
    rgb_matrix_driver.power(enable);
}

void rgb_matrix_update_pwm_buffers(void)
{
    rgb_matrix_driver.flush();
}

void rgb_matrix_set_color(int index, uint8_t red, uint8_t green, uint8_t blue)
{
    rgb_matrix_driver.set_color(index, red, green, blue);
}

void rgb_matrix_set_color_all(uint8_t red, uint8_t green, uint8_t blue)
{
    rgb_matrix_driver.set_color_all(red, green, blue);
}

void rgb_matrix_region_set_color(uint8_t region, int index, uint8_t red, uint8_t green, uint8_t blue)
{
    if (rgb_regions[index] == region) {
        rgb_matrix_driver.set_color(index, red, green, blue);
    }
}

void rgb_matrix_region_set_color_all(uint8_t region, uint8_t red, uint8_t green, uint8_t blue)
{
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++)
        if (((g_led_config.flags[i] & 0xF0) >> 4) == region)
            rgb_matrix_set_color(i, red, green, blue);
}

__attribute__((weak)) void process_rgb_matrix_kb(uint8_t row, uint8_t col, bool pressed)
{
}

void process_rgb_matrix(uint8_t row, uint8_t col, bool pressed)
{
#ifndef POWER_MANAGER_ENABLE
    rgb_anykey_timer = 0;
#endif

#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
    uint8_t led[LED_HITS_TO_REMEMBER];
    uint8_t led_count = 0;

#if defined(RGB_MATRIX_KEYRELEASES)
    if (!pressed)
#elif defined(RGB_MATRIX_KEYPRESSES)
    if (pressed)
#endif // defined(RGB_MATRIX_KEYRELEASES)
    {
        led_count = rgb_matrix_map_row_column_to_led(row, col, led);
    }

    if (last_hit_buffer.count + led_count > LED_HITS_TO_REMEMBER) {
        const uint8_t keep = LED_HITS_TO_REMEMBER - led_count;
        const uint8_t drop = last_hit_buffer.count - keep;
        memmove(last_hit_buffer.x, last_hit_buffer.x + drop, keep * sizeof(last_hit_buffer.x[0]));
        memmove(last_hit_buffer.y, last_hit_buffer.y + drop, keep * sizeof(last_hit_buffer.y[0]));
        memmove(last_hit_buffer.tick, last_hit_buffer.tick + drop, keep * sizeof(last_hit_buffer.tick[0]));
        memmove(last_hit_buffer.index, last_hit_buffer.index + drop, keep * sizeof(last_hit_buffer.index[0]));
        last_hit_buffer.count = keep;
    }

    for (uint8_t i = 0; i < led_count; i++) {
        uint8_t index = last_hit_buffer.count;
        last_hit_buffer.x[index] = g_led_config.point[led[i]].x;
        last_hit_buffer.y[index] = g_led_config.point[led[i]].y;
        last_hit_buffer.index[index] = led[i];
        last_hit_buffer.tick[index] = 0;
        last_hit_buffer.count++;
    }
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED

#if defined(RGB_MATRIX_FRAMEBUFFER_EFFECTS) && defined(ENABLE_RGB_MATRIX_TYPING_HEATMAP)
#if defined(RGB_MATRIX_KEYRELEASES)
    if (!pressed)
#else
    if (pressed)
#endif // defined(RGB_MATRIX_KEYRELEASES)
    {
        if (rgb_matrix_config.mode == RGB_MATRIX_TYPING_HEATMAP) {
            process_rgb_matrix_typing_heatmap(row, col);
        }
    }
#endif // defined(RGB_MATRIX_FRAMEBUFFER_EFFECTS) && defined(ENABLE_RGB_MATRIX_TYPING_HEATMAP)
    process_rgb_matrix_kb(row, col, pressed);
}

void rgb_matrix_test(void)
{
    // Mask out bits 4 and 5
    // Increase the factor to make the test animation slower (and reduce to make it faster)
    uint8_t factor = 10;
    switch ((g_rgb_timer & (0b11 << factor)) >> factor) {
        case 0: {
            rgb_matrix_set_color_all(20, 0, 0);
            break;
        }
        case 1: {
            rgb_matrix_set_color_all(0, 20, 0);
            break;
        }
        case 2: {
            rgb_matrix_set_color_all(0, 0, 20);
            break;
        }
        case 3: {
            rgb_matrix_set_color_all(20, 20, 20);
            break;
        }
    }
}

static bool rgb_matrix_none(effect_params_t *params)
{
    (void)params;
    rgb_matrix_set_color_all(0, 0, 0);
    return false;
}

static void rgb_task_timers(void)
{
    uint32_t deltaTime = sync_timer_elapsed32(rgb_timer_buffer);
    rgb_timer_buffer = sync_timer_read32();

#ifndef POWER_MANAGER_ENABLE
    // Update double buffer timers
    if (rgb_anykey_timer + deltaTime <= UINT32_MAX) {
        rgb_anykey_timer += deltaTime;
    }
#endif

    // Update double buffer last hit timers
#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
    uint8_t count = last_hit_buffer.count;
    for (uint8_t i = 0; i < count; ++i) {
        if (UINT16_MAX - deltaTime < last_hit_buffer.tick[i]) {
            last_hit_buffer.count--;
            continue;
        }
        last_hit_buffer.tick[i] += deltaTime;
    }
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED
}

static void rgb_task_sync(void)
{
    eeconfig_flush_rgb_matrix(false);
    // next task
    if (sync_timer_elapsed32(g_rgb_timer) >= RGB_MATRIX_LED_FLUSH_LIMIT)
        rgb_task_state = STARTING;
}

static void rgb_task_start(void)
{
    // reset iter
    rgb_effect_params.iter = 0;

    // update double buffers
    g_rgb_timer = rgb_timer_buffer;
#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
    g_last_hit_tracker = last_hit_buffer;
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED

    // next task
    rgb_task_state = RENDERING;
}

static void rgb_task_render(uint8_t effect, bool timeout)
{
    bool rendering = false;
    rgb_effect_params.init = (effect != rgb_last_effect) || (timeout != rgb_last_timeout) ||
                             (rgb_matrix_config.enable != rgb_last_enable) ||
                             (rgb_matrix_config.flags != rgb_last_flags);

    /*!< buff status */
    rgb_buff_effect = effect;
    rgb_buff_timeout = timeout;
    rgb_buff_enable = rgb_matrix_config.enable;
    rgb_buff_flags = rgb_matrix_config.flags;

    /*!< update current flags */
    rgb_effect_params.flags = rgb_buff_flags;

    /*!< clear iter once to rerender all */
    if (rgb_effect_params.init != rgb_last_init) {
        rgb_effect_params.iter = 0;
        rgb_last_init = rgb_effect_params.init;
    }

    if (effect != rgb_last_effect) {
        memset(rgb_regions, 0, RGB_MATRIX_LED_COUNT);
        rgb_config_t rgb_cfg;
        eeprom_read_block(&rgb_cfg, EECONFIG_RGB_MATRIX, sizeof(rgb_cfg));
        rgb_matrix_config.hsv = rgb_cfg.hsv;
        rgb_matrix_config.speed = rgb_cfg.speed;
    }

    /*!< do clear all leds */
    if (rgb_effect_params.init) {
        RGB_MATRIX_USE_LIMITS_ITER(led_min, led_max, rgb_effect_params.iter);
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
        rendering |= rgb_matrix_check_finished_leds(led_max);

        //if (effect == RGB_MATRIX_NONE)
        //{
        //    rgb_matrix_power(false);
        //}
        //else
        //{
        //    rgb_matrix_power(true);
        //}
    }

    /*!< each effect can opt to do calculations */
    /*!< and/or request PWM buffer updates. */
    switch (effect) {
        case RGB_MATRIX_NONE:
            rendering |= rgb_matrix_none(&rgb_effect_params);
            break;

// ---------------------------------------------
// -----Begin rgb effect switch case macros-----
#define RGB_MATRIX_EFFECT(name, ...)           \
    case RGB_MATRIX_##name:                    \
        rendering |= name(&rgb_effect_params); \
        break;
#include "rgb_matrix_effects.inc"
#undef RGB_MATRIX_EFFECT

#if defined(RGB_MATRIX_CUSTOM_KB) || defined(RGB_MATRIX_CUSTOM_USER)
#define RGB_MATRIX_EFFECT(name, ...)           \
    case RGB_MATRIX_CUSTOM_##name:             \
        rendering |= name(&rgb_effect_params); \
        break;
#ifdef RGB_MATRIX_CUSTOM_KB
#include "rgb_matrix_kb.inc"
#endif
#ifdef RGB_MATRIX_CUSTOM_USER
#include "rgb_matrix_user.inc"
#endif
#undef RGB_MATRIX_EFFECT
#endif
            // -----End rgb effect switch case macros-------
            // ---------------------------------------------

        /*!< Factory default magic value */
        /*!< ignore other render */
        case 0x3f:
            rgb_matrix_test();
            rgb_task_state = FLUSHING;
            return;
    }

    if (!timeout) {
        rendering |= rgb_matrix_indicators();
        rendering |= rgb_matrix_indicators_advanced(&rgb_effect_params);
    }

    rgb_effect_params.iter++;

    // wait all render finished, go next task
    if (!rendering) {
        rgb_task_state = FLUSHING;
        if (!rgb_effect_params.init &&
            (effect == RGB_MATRIX_NONE ||
             !HAS_ANY_FLAGS(rgb_effect_params.flags, (LED_FLAG_KEYLIGHT | LED_FLAG_UNDERGLOW))) &&
            (!indicators_get_any_work_mode() ||
             !HAS_ANY_FLAGS(rgb_effect_params.flags, (LED_FLAG_MODIFIER | LED_FLAG_BATTERY | LED_FLAG_PEER |
                                                      LED_FLAG_BATTERY_ALT | LED_FLAG_PEER_ALT)))) {
            // We only need to flush once if we are RGB_MATRIX_NONE
            rgb_task_state = SYNCING;
        }
    }
}

static void rgb_task_flush(uint8_t effect, bool timeout)
{
    (void)effect;
    (void)timeout;
    // update last trackers after the first full render so we can init over several frames
    rgb_last_effect = rgb_buff_effect;
    rgb_last_timeout = rgb_buff_timeout;
    rgb_last_enable = rgb_buff_enable;
    rgb_last_flags = rgb_buff_flags;

    // update pwm buffers
    rgb_matrix_update_pwm_buffers();

    // next task
    rgb_task_state = SYNCING;
}

void rgb_matrix_task(void)
{
    rgb_task_timers();

    bool timeout_state = rgb_matrix_get_timeout_state();

    uint8_t effect = ((suspend_state | timeout_state) || !rgb_matrix_config.enable) ? 0 : rgb_matrix_config.mode;

    switch (rgb_task_state) {
        case STARTING:
            rgb_task_start();
            break;
        case RENDERING:
            rgb_task_render(effect, timeout_state);
            break;
        case FLUSHING:
            rgb_task_flush(effect, timeout_state);
            break;
        case SYNCING:
            rgb_task_sync();
            break;
    }
}

bool rgb_matrix_indicators(void)
{
    return rgb_matrix_indicators_kb();
}

__attribute__((weak)) bool rgb_matrix_indicators_kb(void)
{
    return rgb_matrix_indicators_user();
}

__attribute__((weak)) bool rgb_matrix_indicators_user(void)
{
    return true;
}

bool rgb_matrix_indicators_advanced(effect_params_t *params)
{
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    return rgb_matrix_indicators_advanced_kb(led_min, led_max);
}

__attribute__((weak)) bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max)
{
    return rgb_matrix_indicators_advanced_user(led_min, led_max);
}

__attribute__((weak)) bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max)
{
    (void)led_min;
    (void)led_max;
    return false;
}

void rgb_matrix_init(void)
{
    static bool inited_flg = false;
    if (inited_flg == false) {
        rgb_matrix_driver.init();
        inited_flg = true;
    }

#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
    driver_shutdown = false;
#endif

#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
    g_last_hit_tracker.count = 0;
    for (uint8_t i = 0; i < LED_HITS_TO_REMEMBER; ++i) {
        g_last_hit_tracker.tick[i] = UINT16_MAX;
    }

    last_hit_buffer.count = 0;
    for (uint8_t i = 0; i < LED_HITS_TO_REMEMBER; ++i) {
        last_hit_buffer.tick[i] = UINT16_MAX;
    }
#endif // RGB_MATRIX_KEYREACTIVE_ENABLED

    if (!eeconfig_is_enabled()) {
        LOG_W("eeconfig is not enabled.\n");
        eeconfig_init();
        eeconfig_update_rgb_matrix_default();
    }

    eeconfig_init_rgb_matrix();
    if (!rgb_matrix_config.mode) {
        LOG_W("rgb_matrix_config.mode = 0. Write default values to EEPROM.\n");
        eeconfig_update_rgb_matrix_default();
    }
    eeconfig_debug_rgb_matrix(); // display current eeprom values
}

uint32_t rgb_matrix_get_anykey_timer(void)
{
    return rgb_anykey_timer;
}

void rgb_matrix_set_anykey_timer(uint32_t val)
{
    rgb_anykey_timer = val;
}

uint32_t rgb_matrix_get_timeout(void)
{
    return rgb_matrix_timeout;
}

void rgb_matrix_set_timeout(uint32_t val)
{
    rgb_matrix_timeout = val;
}

bool rgb_matrix_get_timeout_state(void)
{
    if (rgb_matrix_timeout > 0) {
        return rgb_anykey_timer >= rgb_matrix_timeout;
    } else {
        return false;
    }
}

void rgb_matrix_set_suspend_state(bool state)
{
    if (state && !suspend_state) { // only run if turning off, and only once
        rgb_task_render(0, true);  // turn off all LEDs when suspending
        rgb_task_flush(0, true);   // and actually flash led state to LEDs
    }
    suspend_state = state;
}

bool rgb_matrix_get_suspend_state(void)
{
    return suspend_state;
}

#include "snled27351-spi.h"

void rgb_matrix_toggle_eeprom_helper(bool write_to_eeprom)
{
    rgb_matrix_config.enable ^= 1;
    rgb_task_state = STARTING;
    if (write_to_eeprom) {
        uint8_t mode = (rgb_matrix_config.mode << 2) | rgb_matrix_config.enable;
        eeprom_write_byte((uint8_t *)EECONFIG_RGB_MATRIX, mode);
    }
    while (rgb_matrix_config.enable && rgb_matrix_config.hsv.v < RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL) {
        rgb_matrix_increase_val_helper(write_to_eeprom);
    }
    LOG_I("rgb matrix toggle [%s]: rgb_matrix_config.enable = %u\n", (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          rgb_matrix_config.enable);
}
void rgb_matrix_toggle_noeeprom(void)
{
    rgb_matrix_toggle_eeprom_helper(false);
}
void rgb_matrix_toggle(void)
{
    rgb_matrix_toggle_eeprom_helper(true);
}

void rgb_matrix_enable(void)
{
    rgb_matrix_enable_noeeprom();
    eeconfig_flag_rgb_matrix(true);
    while (rgb_matrix_config.hsv.v < RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL) {
        rgb_matrix_increase_val_helper(true);
    }
}

void rgb_matrix_enable_noeeprom(void)
{
    if (!rgb_matrix_config.enable)
        rgb_task_state = STARTING;
    rgb_matrix_config.enable = 1;
}

void rgb_matrix_disable(void)
{
    rgb_matrix_disable_noeeprom();
    eeconfig_flag_rgb_matrix(true);
}

void rgb_matrix_disable_noeeprom(void)
{
    if (rgb_matrix_config.enable)
        rgb_task_state = STARTING;
    rgb_matrix_config.enable = 0;
}

uint8_t rgb_matrix_is_enabled(void)
{
    return rgb_matrix_config.enable;
}

void rgb_matrix_mode_eeprom_helper(uint8_t mode, bool write_to_eeprom)
{
    if (!rgb_matrix_config.enable) {
        return;
    }
    if (mode < 1) {
        rgb_matrix_config.mode = 1;
    } else if (mode >= RGB_MATRIX_EFFECT_MAX) {
        rgb_matrix_config.mode = RGB_MATRIX_EFFECT_MAX - 1;
    } else {
        rgb_matrix_config.mode = mode;
    }
    rgb_task_state = STARTING;
    if (write_to_eeprom) {
        uint8_t mode = (rgb_matrix_config.mode << 2) | rgb_matrix_config.enable;
        eeprom_write_byte((uint8_t *)EECONFIG_RGB_MATRIX, mode);
    }
    LOG_I("rgb matrix mode [%s]: %u\n", (write_to_eeprom) ? "EEPROM" : "NOEEPROM", rgb_matrix_config.mode);
}
void rgb_matrix_mode_noeeprom(uint8_t mode)
{
    rgb_matrix_mode_eeprom_helper(mode, false);
}
void rgb_matrix_mode(uint8_t mode)
{
    rgb_matrix_mode_eeprom_helper(mode, true);
}

uint8_t rgb_matrix_get_mode(void)
{
    return rgb_matrix_config.mode;
}

void rgb_matrix_step_helper(bool write_to_eeprom)
{
    uint8_t mode = rgb_matrix_config.mode + 1;
    rgb_matrix_mode_eeprom_helper((mode < RGB_MATRIX_EFFECT_MAX) ? mode : 1, write_to_eeprom);
}
void rgb_matrix_step_noeeprom(void)
{
    rgb_matrix_step_helper(false);
}
void rgb_matrix_step(void)
{
    rgb_matrix_step_helper(true);
}

void rgb_matrix_step_reverse_helper(bool write_to_eeprom)
{
    uint8_t mode = rgb_matrix_config.mode - 1;
    rgb_matrix_mode_eeprom_helper((mode < 1) ? RGB_MATRIX_EFFECT_MAX - 1 : mode, write_to_eeprom);
}
void rgb_matrix_step_reverse_noeeprom(void)
{
    rgb_matrix_step_reverse_helper(false);
}
void rgb_matrix_step_reverse(void)
{
    rgb_matrix_step_reverse_helper(true);
}

void rgb_matrix_sethsv_eeprom_helper(uint16_t hue, uint8_t sat, uint8_t val, bool write_to_eeprom)
{
    if (!rgb_matrix_config.enable) {
        return;
    }
    rgb_matrix_config.hsv.h = hue;
    rgb_matrix_config.hsv.s = sat;
    rgb_matrix_config.hsv.v = (val > RGB_MATRIX_MAXIMUM_BRIGHTNESS) ? RGB_MATRIX_MAXIMUM_BRIGHTNESS : val;
    if (write_to_eeprom) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, hsv);
        eeprom_write_block(&rgb_matrix_config.hsv, addr, sizeof(rgb_matrix_config.hsv));
    }
    LOG_I("rgb matrix set hsv [%s]: %u,%u,%u\n", (write_to_eeprom) ? "EEPROM" : "NOEEPROM", rgb_matrix_config.hsv.h,
          rgb_matrix_config.hsv.s, rgb_matrix_config.hsv.v);
}
void rgb_matrix_sethsv_noeeprom(uint16_t hue, uint8_t sat, uint8_t val)
{
    rgb_matrix_sethsv_eeprom_helper(hue, sat, val, false);
}
void rgb_matrix_sethsv(uint16_t hue, uint8_t sat, uint8_t val)
{
    rgb_matrix_sethsv_eeprom_helper(hue, sat, val, true);
}

HSV rgb_matrix_get_hsv(void)
{
    return rgb_matrix_config.hsv;
}
uint8_t rgb_matrix_get_hue(void)
{
    return rgb_matrix_config.hsv.h;
}
uint8_t rgb_matrix_get_sat(void)
{
    return rgb_matrix_config.hsv.s;
}
uint8_t rgb_matrix_get_val(void)
{
    return rgb_matrix_config.hsv.v;
}

void rgb_matrix_increase_hue_helper(bool write_to_eeprom)
{
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h + RGB_MATRIX_HUE_STEP, rgb_matrix_config.hsv.s,
                                    rgb_matrix_config.hsv.v, write_to_eeprom);
}
void rgb_matrix_increase_hue_noeeprom(void)
{
    rgb_matrix_increase_hue_helper(false);
}
void rgb_matrix_increase_hue(void)
{
    rgb_matrix_increase_hue_helper(true);
}

void rgb_matrix_decrease_hue_helper(bool write_to_eeprom)
{
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h - RGB_MATRIX_HUE_STEP, rgb_matrix_config.hsv.s,
                                    rgb_matrix_config.hsv.v, write_to_eeprom);
}
void rgb_matrix_decrease_hue_noeeprom(void)
{
    rgb_matrix_decrease_hue_helper(false);
}
void rgb_matrix_decrease_hue(void)
{
    rgb_matrix_decrease_hue_helper(true);
}

void rgb_matrix_increase_sat_helper(bool write_to_eeprom)
{
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h, qadd8(rgb_matrix_config.hsv.s, RGB_MATRIX_SAT_STEP),
                                    rgb_matrix_config.hsv.v, write_to_eeprom);
}
void rgb_matrix_increase_sat_noeeprom(void)
{
    rgb_matrix_increase_sat_helper(false);
}
void rgb_matrix_increase_sat(void)
{
    rgb_matrix_increase_sat_helper(true);
}

void rgb_matrix_decrease_sat_helper(bool write_to_eeprom)
{
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h, qsub8(rgb_matrix_config.hsv.s, RGB_MATRIX_SAT_STEP),
                                    rgb_matrix_config.hsv.v, write_to_eeprom);
}
void rgb_matrix_decrease_sat_noeeprom(void)
{
    rgb_matrix_decrease_sat_helper(false);
}
void rgb_matrix_decrease_sat(void)
{
    rgb_matrix_decrease_sat_helper(true);
}

void rgb_matrix_increase_val_helper(bool write_to_eeprom)
{
    if (!rgb_matrix_config.enable) {
        rgb_matrix_toggle_eeprom_helper(write_to_eeprom);
        return;
    }
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h, rgb_matrix_config.hsv.s,
                                    qadd8(rgb_matrix_config.hsv.v, RGB_MATRIX_VAL_STEP), write_to_eeprom);
}
void rgb_matrix_increase_val_noeeprom(void)
{
    rgb_matrix_increase_val_helper(false);
}
void rgb_matrix_increase_val(void)
{
    rgb_matrix_increase_val_helper(true);
}

void rgb_matrix_decrease_val_helper(bool write_to_eeprom)
{
    if (!rgb_matrix_config.enable) {
        return;
    }
    rgb_matrix_sethsv_eeprom_helper(rgb_matrix_config.hsv.h, rgb_matrix_config.hsv.s,
                                    qsub8(rgb_matrix_config.hsv.v, RGB_MATRIX_VAL_STEP), write_to_eeprom);
    if (rgb_matrix_config.enable && rgb_matrix_config.hsv.v < RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL) {
        rgb_matrix_toggle_eeprom_helper(write_to_eeprom);
    }
}
void rgb_matrix_decrease_val_noeeprom(void)
{
    rgb_matrix_decrease_val_helper(false);
}
void rgb_matrix_decrease_val(void)
{
    rgb_matrix_decrease_val_helper(true);
}

void rgb_matrix_set_speed_eeprom_helper(uint8_t speed, bool write_to_eeprom)
{
    if (!rgb_matrix_config.enable) {
        return;
    }
    rgb_matrix_config.speed = speed;
    if (write_to_eeprom) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, speed);
        eeprom_write_byte(addr, rgb_matrix_config.speed);
    }
    LOG_I("rgb matrix set speed [%s]: %u\n", (write_to_eeprom) ? "EEPROM" : "NOEEPROM", rgb_matrix_config.speed);
}
void rgb_matrix_set_speed_noeeprom(uint8_t speed)
{
    rgb_matrix_set_speed_eeprom_helper(speed, false);
}
void rgb_matrix_set_speed(uint8_t speed)
{
    rgb_matrix_set_speed_eeprom_helper(speed, true);
}

uint8_t rgb_matrix_get_speed(void)
{
    return rgb_matrix_config.speed;
}

void rgb_matrix_increase_speed_helper(bool write_to_eeprom)
{
    rgb_matrix_set_speed_eeprom_helper(qadd8(rgb_matrix_config.speed, RGB_MATRIX_SPD_STEP), write_to_eeprom);
}
void rgb_matrix_increase_speed_noeeprom(void)
{
    rgb_matrix_increase_speed_helper(false);
}
void rgb_matrix_increase_speed(void)
{
    rgb_matrix_increase_speed_helper(true);
}

void rgb_matrix_decrease_speed_helper(bool write_to_eeprom)
{
    rgb_matrix_set_speed_eeprom_helper(qsub8(rgb_matrix_config.speed, RGB_MATRIX_SPD_STEP), write_to_eeprom);
}
void rgb_matrix_decrease_speed_noeeprom(void)
{
    rgb_matrix_decrease_speed_helper(false);
}
void rgb_matrix_decrease_speed(void)
{
    rgb_matrix_decrease_speed_helper(true);
}

void rgb_matrix_set_flags_eeprom_helper(led_flags_t flags, bool write_to_eeprom)
{
    rgb_matrix_config.flags = flags;
    if (write_to_eeprom) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, flags);
        eeprom_write_byte(addr, rgb_matrix_config.flags);
    }
    LOG_I("rgb matrix set flags [%s]: 0x%02x\n", (write_to_eeprom) ? "EEPROM" : "NOEEPROM", rgb_matrix_config.flags);
}

led_flags_t rgb_matrix_get_flags(void)
{
    return rgb_matrix_config.flags;
}

void rgb_matrix_set_flags(led_flags_t flags)
{
    rgb_matrix_set_flags_eeprom_helper(flags, true);
}

void rgb_matrix_set_flags_noeeprom(led_flags_t flags)
{
    rgb_matrix_set_flags_eeprom_helper(flags, false);
}

#include "wdg_driver.h"
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
void rgb_matrix_driver_shutdown(void)
{
#ifdef WDG_ENABLE
    ewdg_reset_init(5000);
#endif
    rgb_matrix_driver.shutdown();
    driver_shutdown = true;
};

void rgb_matrix_driver_exit_shutdown(void)
{
    rgb_matrix_driver.exit_shutdown();
    driver_shutdown = false;
#ifdef WDG_ENABLE
    ewdg_reset_init(1000);
#endif
};

bool rgb_matrix_is_driver_shutdown(void)
{
    return driver_shutdown;
}

__attribute__((weak)) bool rgb_matrix_driver_allow_shutdown(void)
{
    return true;
};
#endif
