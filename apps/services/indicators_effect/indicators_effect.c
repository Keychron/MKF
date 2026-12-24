/* Copyright 2023 Egahp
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
#define DBG_TAG "svc indicators"

#include <stdint.h>
#include <stdbool.h>
#include "log.h"
#include "config.h"
#include "eeprom.h"
#include "eeconfig.h"
#include "indicators_effect.h"
#include "rgb_matrix.h"
#include "interface.h"
#include "timer.h"

#ifdef NRF_DESKTOP_ENABLE
#ifndef POWER_MANAGER_ENABLE
#error "nrf_desktop depends on power_manager"
#endif
#include "power_manager.h"
#include "outputselect.h"
#include "nrf_desktop_qmk.h"
#endif

#if !defined(RGB_MATRIX_MAXIMUM_BRIGHTNESS) || RGB_MATRIX_MAXIMUM_BRIGHTNESS > UINT8_MAX
#define INDICATORS_MAXIMUM_BRIGHTNESS UINT8_MAX
#else
#define INDICATORS_MAXIMUM_BRIGHTNESS RGB_MATRIX_MAXIMUM_BRIGHTNESS
#endif

#if !defined(RGB_MATRIX_DEFAULT_HUE)
#ifndef INDICATORS_DEFAULT_HUE
#define INDICATORS_DEFAULT_HUE 85
#endif
#else
#ifndef INDICATORS_DEFAULT_HUE
#define INDICATORS_DEFAULT_HUE RGB_MATRIX_DEFAULT_HUE
#endif
#endif

#if !defined(RGB_MATRIX_DEFAULT_SAT)
#ifndef INDICATORS_DEFAULT_SAT
#define INDICATORS_DEFAULT_SAT 0
#endif
#else
#ifndef INDICATORS_DEFAULT_SAT
#define INDICATORS_DEFAULT_SAT RGB_MATRIX_DEFAULT_SAT
#endif
#endif

#if !defined(RGB_MATRIX_DEFAULT_VAL)
#ifndef INDICATORS_DEFAULT_VAL
#define INDICATORS_DEFAULT_VAL INDICATORS_MAXIMUM_BRIGHTNESS
#endif
#else
#ifndef INDICATORS_DEFAULT_VAL
#define INDICATORS_DEFAULT_VAL RGB_MATRIX_DEFAULT_VAL
#endif
#endif

#if !defined(RGB_MATRIX_DEFAULT_SPD)
#ifndef INDICATORS_DEFAULT_SPD
#define INDICATORS_DEFAULT_SPD UINT8_MAX / 2
#endif
#else
#ifndef INDICATORS_DEFAULT_SPD
#define INDICATORS_DEFAULT_SPD RGB_MATRIX_DEFAULT_SPD
#endif
#endif

#if !defined(INDICATORS_0_DEFAULT_USAGE)
#define INDICATORS_0_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_1_DEFAULT_USAGE)
#define INDICATORS_1_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_2_DEFAULT_USAGE)
#define INDICATORS_2_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_3_DEFAULT_USAGE)
#define INDICATORS_3_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_4_DEFAULT_USAGE)
#define INDICATORS_4_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_5_DEFAULT_USAGE)
#define INDICATORS_5_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_6_DEFAULT_USAGE)
#define INDICATORS_6_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_7_DEFAULT_USAGE)
#define INDICATORS_7_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_8_DEFAULT_USAGE)
#define INDICATORS_8_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_9_DEFAULT_USAGE)
#define INDICATORS_9_DEFAULT_USAGE INDICATORS_USAGE_DISABLE
#endif

#if !defined(INDICATORS_0_DEFAULT_ALT_USAGE)
#define INDICATORS_0_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_1_DEFAULT_ALT_USAGE)
#define INDICATORS_1_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_2_DEFAULT_ALT_USAGE)
#define INDICATORS_2_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_3_DEFAULT_ALT_USAGE)
#define INDICATORS_3_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_4_DEFAULT_ALT_USAGE)
#define INDICATORS_4_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_5_DEFAULT_ALT_USAGE)
#define INDICATORS_5_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_6_DEFAULT_ALT_USAGE)
#define INDICATORS_6_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_7_DEFAULT_ALT_USAGE)
#define INDICATORS_7_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_8_DEFAULT_ALT_USAGE)
#define INDICATORS_8_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

#if !defined(INDICATORS_9_DEFAULT_ALT_USAGE)
#define INDICATORS_9_DEFAULT_ALT_USAGE INDICATORS_ALT_USAGE_DISABLE
#endif

extern const led_config_t g_led_config;

// clang-format off
static const uint8_t  indicators_effect_breath_table[] = {
    0x00, 0x00, 0x00, 0x00, 0x06, 0x0A, 0x0F, 0x14, 0x1A, 0x22,
    0x30, 0x3C, 0x50, 0x6A, 0x80, 0xA8, 0xBE, 0xD6, 0xE4, 0xEE, 
    0xF6, 0xFA, 0xFD, 0xFE, 0xFF, 0xFF, 0xFD, 0xF8, 0xF0, 0xE6, 
    0xD2, 0xA8, 0x92, 0x78, 0x64, 0x58, 0x4E, 0x46, 0x3E, 0x36,
    0x2E, 0x28, 0x22, 0x1C, 0x16, 0x10, 0x0A, 0x06, 0x03, 0x00,
};
// clang-format on

__attribute__((weak)) void indicators_effect_advanced(indicators_effect_param_t param, uint8_t led_min, uint8_t led_max)
{
    (void)param;
    (void)led_min;
    (void)led_max;
}

static uint16_t indicators_effect_freq = 250;
static uint16_t indicators_effect_ticks = 0;

static indicator_config_t indicators_config[10];
static indicators_effect_param_t indicators_param = {
    .config =
        {
            &indicators_config[0],
            &indicators_config[1],
            &indicators_config[2],
            &indicators_config[3],
            &indicators_config[4],
            &indicators_config[5],
            &indicators_config[6],
            &indicators_config[7],
            &indicators_config[8],
            &indicators_config[9],
        },
};

EECONFIG_DEBOUNCE_HELPER(indicators, EECONFIG_INDICATORS, indicators_config);

void eeconfig_update_indicators(void)
{
    eeconfig_flush_indicators(true);
}

void eeconfig_update_indicators_default(void)
{
    LOG_W("eeconfig_update_indicators_default\r\n");
    for (uint8_t i = 0; i < 10; i++) {
        indicators_config[i].mode = INDICATORS_EFFECT_SOLID;
        indicators_config[i].speed = INDICATORS_DEFAULT_SPD;
        indicators_config[i].invert = 0;
        indicators_config[i].nocover = 0;
        indicators_config[i].hsv = (HSV){INDICATORS_DEFAULT_HUE, INDICATORS_DEFAULT_SAT, INDICATORS_DEFAULT_VAL};
    }

    indicators_config[0].usage = INDICATORS_0_DEFAULT_USAGE;
    indicators_config[0].alt_usage = INDICATORS_0_DEFAULT_ALT_USAGE;
    indicators_config[1].usage = INDICATORS_1_DEFAULT_USAGE;
    indicators_config[1].alt_usage = INDICATORS_1_DEFAULT_ALT_USAGE;
    indicators_config[2].usage = INDICATORS_2_DEFAULT_USAGE;
    indicators_config[2].alt_usage = INDICATORS_2_DEFAULT_ALT_USAGE;
    indicators_config[3].usage = INDICATORS_3_DEFAULT_USAGE;
    indicators_config[3].alt_usage = INDICATORS_3_DEFAULT_ALT_USAGE;
    indicators_config[4].usage = INDICATORS_4_DEFAULT_USAGE;
    indicators_config[4].alt_usage = INDICATORS_4_DEFAULT_ALT_USAGE;
    indicators_config[5].usage = INDICATORS_5_DEFAULT_USAGE;
    indicators_config[5].alt_usage = INDICATORS_5_DEFAULT_ALT_USAGE;
    indicators_config[6].usage = INDICATORS_6_DEFAULT_USAGE;
    indicators_config[6].alt_usage = INDICATORS_6_DEFAULT_ALT_USAGE;
    indicators_config[7].usage = INDICATORS_7_DEFAULT_USAGE;
    indicators_config[7].alt_usage = INDICATORS_7_DEFAULT_ALT_USAGE;
    indicators_config[8].usage = INDICATORS_8_DEFAULT_USAGE;
    indicators_config[8].alt_usage = INDICATORS_8_DEFAULT_ALT_USAGE;
    indicators_config[9].usage = INDICATORS_9_DEFAULT_USAGE;
    indicators_config[9].alt_usage = INDICATORS_9_DEFAULT_ALT_USAGE;

    eeconfig_flush_indicators(true);
}

void eeconfig_debug_indicators(void)
{
    LOG_I("indicators_config EEPROM\r\n");
    for (uint8_t i = 0; i < 10; i++) {
        if (indicators_get_enabled(i)) {
            LOG_I("indicators_config[%u].usage     = %u\r\n", i, indicators_config[i].usage);
            LOG_I("indicators_config[%u].alt_usage = %u\r\n", i, indicators_config[i].alt_usage);
            LOG_I("indicators_config[%u].mode      = %u\r\n", i, indicators_config[i].mode);
            LOG_I("indicators_config[%u].speed     = %u\r\n", i, indicators_config[i].speed);
            LOG_I("indicators_config[%u].invert    = %u\r\n", i, indicators_config[i].invert);
            LOG_I("indicators_config[%u].nocover   = %u\r\n", i, indicators_config[i].nocover);
            LOG_I("indicators_config[%u].hsv.h     = %u\r\n", i, indicators_config[i].hsv.h);
            LOG_I("indicators_config[%u].hsv.s     = %u\r\n", i, indicators_config[i].hsv.s);
            LOG_I("indicators_config[%u].hsv.v     = %u\r\n", i, indicators_config[i].hsv.v);
        }
    }
}

void indicators_set_mode_eeprom_helper(uint8_t index, uint8_t mode, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    if (mode <= INDICATORS_EFFECT_MIN) {
        indicators_config[index].mode = INDICATORS_EFFECT_MIN + 1;
    } else if (mode >= INDICATORS_EFFECT_MAX) {
        indicators_config[index].mode = INDICATORS_EFFECT_MAX - 1;
    } else {
        indicators_config[index].mode = mode;
    }
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set mode [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].mode);
}

void indicators_set_mode_noeeprom(uint8_t index, uint8_t mode)
{
    indicators_set_mode_eeprom_helper(index, mode, false);
}

void indicators_set_mode(uint8_t index, uint8_t mode)
{
    indicators_set_mode_eeprom_helper(index, mode, true);
}

uint8_t indicators_get_mode(uint8_t index)
{
    if (index >= 10) {
        return INDICATORS_EFFECT_MIN + 1;
    }
    return indicators_config[index].mode;
}

void indicators_set_hsv_eeprom_helper(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    indicators_config[index].hsv.h = hue;
    indicators_config[index].hsv.s = sat;
    indicators_config[index].hsv.v = (val > INDICATORS_MAXIMUM_BRIGHTNESS) ? INDICATORS_MAXIMUM_BRIGHTNESS : val;
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set hsv [%s]: %u,%u,%u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].hsv.h, indicators_config[index].hsv.s, indicators_config[index].hsv.v);
}

void indicators_set_hsv_noeeprom(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val)
{
    indicators_set_hsv_eeprom_helper(index, hue, sat, val, false);
}

void indicators_set_hsv(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val)
{
    indicators_set_hsv_eeprom_helper(index, hue, sat, val, true);
}

HSV indicators_get_hsv(uint8_t index)
{
    if (index >= 10) {
        return (HSV){0, 0, 0};
    }
    return indicators_config[index].hsv;
}

uint8_t indicators_get_hue(uint8_t index)
{
    if (index >= 10) {
        return 0;
    }
    return indicators_config[index].hsv.h;
}

uint8_t indicators_get_sat(uint8_t index)
{
    if (index >= 10) {
        return 0;
    }
    return indicators_config[index].hsv.s;
}

uint8_t indicators_get_val(uint8_t index)
{
    if (index >= 10) {
        return 0;
    }
    return indicators_config[index].hsv.v;
}

void indicators_set_speed_eeprom_helper(uint8_t index, uint8_t speed, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    indicators_config[index].speed = speed;
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set speed [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].speed);
}

void indicators_set_speed_noeeprom(uint8_t index, uint8_t speed)
{
    return indicators_set_speed_eeprom_helper(index, speed, false);
}

void indicators_set_speed(uint8_t index, uint8_t speed)
{
    return indicators_set_speed_eeprom_helper(index, speed, true);
}

uint8_t indicators_get_speed(uint8_t index)
{
    if (index >= 10) {
        return 0;
    }
    return indicators_config[index].speed;
}

void indicators_set_usage_eeprom_helper(uint8_t index, uint8_t usage, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    if (usage < INDICATORS_USAGE_MAX) {
        indicators_config[index].usage = usage;
    }
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set usage [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].usage);
}

void indicators_set_usage_noeeprom(uint8_t index, uint8_t usage)
{
    return indicators_set_usage_eeprom_helper(index, usage, false);
}

void indicators_set_usage(uint8_t index, uint8_t usage)
{
    return indicators_set_usage_eeprom_helper(index, usage, true);
}

uint8_t indicators_get_usage(uint8_t index)
{
    if (index >= 10) {
        return INDICATORS_USAGE_DISABLE;
    }
    return indicators_config[index].usage;
}

void indicators_set_alt_usage_eeprom_helper(uint8_t index, uint8_t alt_usage, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    if (alt_usage < INDICATORS_ALT_USAGE_MAX) {
        indicators_config[index].alt_usage = alt_usage;
    }
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set alt_usage [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].alt_usage);
}

void indicators_set_alt_usage_noeeprom(uint8_t index, uint8_t alt_usage)
{
    return indicators_set_alt_usage_eeprom_helper(index, alt_usage, false);
}

void indicators_set_alt_usage(uint8_t index, uint8_t alt_usage)
{
    return indicators_set_alt_usage_eeprom_helper(index, alt_usage, true);
}

uint8_t indicators_get_alt_usage(uint8_t index)
{
    if (index >= 10) {
        return INDICATORS_ALT_USAGE_DISABLE;
    }
    return indicators_config[index].alt_usage;
}

void indicators_set_invert_eeprom_helper(uint8_t index, bool invert, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    indicators_config[index].invert = invert;
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set invert [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].invert);
}

void indicators_set_invert_noeeprom(uint8_t index, bool invert)
{
    indicators_set_invert_eeprom_helper(index, invert, false);
}

void indicators_set_invert(uint8_t index, bool invert)
{
    indicators_set_invert_eeprom_helper(index, invert, true);
}

bool indicators_get_invert(uint8_t index)
{
    if (index >= 10) {
        return false;
    }
    return indicators_config[index].invert;
}

void indicators_set_nocover_eeprom_helper(uint8_t index, bool nocover, bool write_to_eeprom)
{
    if (index >= 10) {
        return;
    }
    indicators_config[index].nocover = nocover;
    eeconfig_flag_indicators(write_to_eeprom);
    LOG_I("indicators %u set nocover [%s]: %u\r\n", index, (write_to_eeprom) ? "EEPROM" : "NOEEPROM",
          indicators_config[index].nocover);
}

void indicators_set_nocover_noeeprom(uint8_t index, bool nocover)
{
    indicators_set_nocover_eeprom_helper(index, nocover, false);
}

void indicators_set_nocover(uint8_t index, bool nocover)
{
    indicators_set_nocover_eeprom_helper(index, nocover, true);
}

bool indicators_get_nocover(uint8_t index)
{
    if (index >= 10) {
        return false;
    }
    return indicators_config[index].nocover;
}

static bool indicators_check_need_render(uint8_t idx, uint8_t flags)
{
#ifdef NRF_DESKTOP_ENABLE
    if (indicators_config[idx].alt_usage != INDICATORS_ALT_USAGE_DISABLE) {
        if (indicators_config[idx].alt_usage <= INDICATORS_ALT_USAGE_BATTERY) {
            if (HAS_ANY_FLAGS(flags, LDFG_BATTERY_ALT)) {
                return true;
            }
        } else if (indicators_config[idx].alt_usage <= INDICATORS_ALT_USAGE_PEER_CH7) {
            if (HAS_ANY_FLAGS(flags, LDFG_PEER_ALT)) {
                return true;
            }
        }
    }
#endif

    if (indicators_config[idx].usage != INDICATORS_USAGE_DISABLE) {
        if (indicators_config[idx].usage <= INDICATORS_USAGE_KANA) {
            if (HAS_ANY_FLAGS(flags, LDFG_MODIFIER)) {
                return true;
            }
        } else if (indicators_config[idx].usage <= INDICATORS_USAGE_BATTERY) {
            if (HAS_ANY_FLAGS(flags, LDFG_BATTERY)) {
                return true;
            }
        } else if (indicators_config[idx].usage <= INDICATORS_USAGE_PEER_CH7) {
            if (HAS_ANY_FLAGS(flags, LDFG_PEER)) {
                return true;
            }
        }
    }

    return false;
}

bool indicators_get_enabled(uint8_t idx)
{
    switch (idx) {
#ifdef INDICATORS_0_ENABLE
        case 0:
            return true;
#endif
#ifdef INDICATORS_1_ENABLE
        case 1:
            return true;
#endif
#ifdef INDICATORS_2_ENABLE
        case 2:
            return true;
#endif
#ifdef INDICATORS_3_ENABLE
        case 3:
            return true;
#endif
#ifdef INDICATORS_4_ENABLE
        case 4:
            return true;
#endif
#ifdef INDICATORS_5_ENABLE
        case 5:
            return true;
#endif
#ifdef INDICATORS_6_ENABLE
        case 6:
            return true;
#endif
#ifdef INDICATORS_7_ENABLE
        case 7:
            return true;
#endif
#ifdef INDICATORS_8_ENABLE
        case 8:
            return true;
#endif
#ifdef INDICATORS_9_ENABLE
        case 9:
            return true;
#endif
        default:
            return false;
    }
}

bool indicators_get_any_work_mode(void)
{
    uint8_t flags = rgb_matrix_get_flags();
    (void)flags;
    (void)indicators_check_need_render;

    return false ||
#ifdef INDICATORS_0_ENABLE
           indicators_check_need_render(0, flags) ||
#endif
#ifdef INDICATORS_1_ENABLE
           indicators_check_need_render(1, flags) ||
#endif
#ifdef INDICATORS_2_ENABLE
           indicators_check_need_render(2, flags) ||
#endif
#ifdef INDICATORS_3_ENABLE
           indicators_check_need_render(3, flags) ||
#endif
#ifdef INDICATORS_4_ENABLE
           indicators_check_need_render(4, flags) ||
#endif
#ifdef INDICATORS_5_ENABLE
           indicators_check_need_render(5, flags) ||
#endif
#ifdef INDICATORS_6_ENABLE
           indicators_check_need_render(6, flags) ||
#endif
#ifdef INDICATORS_7_ENABLE
           indicators_check_need_render(7, flags) ||
#endif
#ifdef INDICATORS_8_ENABLE
           indicators_check_need_render(8, flags) ||
#endif
#ifdef INDICATORS_9_ENABLE
           indicators_check_need_render(9, flags) ||
#endif
           false;
}

void indicators_init(void)
{
    if (!eeconfig_is_enabled()) {
        LOG_I("indicators_init eeconfig is not enabled.\r\n");
        eeconfig_init();
    }
    eeconfig_init_indicators();
    for (uint8_t i = 0; i < 10; i++) {
        if (!indicators_config[i].mode) {
            LOG_I("indicators_init indicators_config[%u].mode 0. Write default values to EEPROM.\r\n", i);
            eeconfig_update_indicators_default();
            break;
        }
    }
    eeconfig_debug_indicators();
}

void indicators_task(void)
{
    eeconfig_flush_indicators(false);
}

void indicators_effect_on(int i, RGB rgb)
{
    rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
}

/*!< tMIN is 200, step 50 */
void indicators_effect_breath(int i, HSV hsv, uint16_t t)
{
    uint32_t div;
    uint8_t step;

    t /= sizeof(indicators_effect_breath_table);
    div = (1000U << 12) / t;
    div = ((indicators_effect_freq << 24) / div) >> 12;
    div = div > 0 ? div : 1;

    step = (indicators_effect_ticks / div) % sizeof(indicators_effect_breath_table);
    hsv.v = ((indicators_effect_breath_table[step] + 1) * hsv.v) >> 8;

    indicators_effect_on(i, hsv_to_rgb(hsv));
}

/*!< tMIN is 250, step 250 */
void indicators_effect_rainbow(int i, HSV hsv, uint16_t t)
{
    uint32_t div;
    uint8_t step;

    t /= 250;
    div = (1000U << 12) / t;
    div = ((indicators_effect_freq << 24) / div) >> 12;
    div = div > 0 ? div : 1;

    step = (indicators_effect_ticks / div) % 250;
    hsv.h = step;

    indicators_effect_on(i, hsv_to_rgb(hsv));
}

static void indicators_effect_modifyer(int i, indicator_config_t cfg, bool lock_state)
{
    if (lock_state ^ cfg.invert) {
        switch (cfg.mode) {
            default:
            case INDICATORS_EFFECT_SOLID:
                indicators_effect_on(i, hsv_to_rgb(cfg.hsv));
                break;
            case INDICATORS_EFFECT_BREATH:
                indicators_effect_breath(i, cfg.hsv, 2700 - (cfg.speed / 10) * 100);
                break;
            case INDICATORS_EFFECT_RAINBOW:
                indicators_effect_rainbow(i, cfg.hsv, 5500 - (cfg.speed / 12) * 250);
                break;
        }
    } else {
        if (!cfg.nocover) {
            indicators_effect_on(i, (RGB){0});
        }
    }
}

#ifdef NRF_DESKTOP_ENABLE
static void indicators_effect_battery(int i, indicator_config_t cfg, uint8_t battery_level, uint8_t battery_state)
{
    RGB rgb;
    HSV hsv;

    if (battery_state == NRF_DESKTOP_BATTERY_IDLE) {
        if (battery_level > 5) {
            indicators_effect_modifyer(i, cfg, false);
        } else {
            rgb.r = 5;
            rgb.g = 0;
            rgb.b = 0;
            indicators_effect_on(i, rgb);
        }
    } else if (battery_state == NRF_DESKTOP_BATTERY_CHARGING) {
        indicators_effect_modifyer(i, cfg, true);
    } else {
        hsv.h = 0;
        hsv.s = 250;
        hsv.v = 255;
        indicators_effect_breath(i, hsv, 500);
    }
}
#endif

#ifdef NRF_DESKTOP_ENABLE
void indicators_effect_peer(int i, indicator_config_t cfg, uint8_t peer_state)
{
    HSV hsv;
    hsv.v = cfg.hsv.v;

    switch (peer_state) {
        case NRF_DESKTOP_PEER_DISCONNECTED:
            indicators_effect_on(i, (RGB){0, 0, 0});
            break;
        case NRF_DESKTOP_PEER_CONNECTED:
            hsv.h = 0;
            hsv.s = 0;
            indicators_effect_on(i, hsv_to_rgb(hsv));
            break;
        case NRF_DESKTOP_PEER_SEARCH:
            hsv.h = 0;
            hsv.s = 0;
            indicators_effect_breath(i, hsv, 800);
            break;
        case NRF_DESKTOP_PEER_CONFIRM_SELECT:
            hsv.h = 38;
            hsv.s = 250;
            indicators_effect_breath(i, hsv, 200);
            break;
        case NRF_DESKTOP_PEER_CONFIRM_ERASE:
            hsv.h = 38;
            hsv.s = 250;
            indicators_effect_breath(i, hsv, 200);
            break;
        case NRF_DESKTOP_PEER_ERASE_ADV:
            hsv.h = 0;
            hsv.s = 0;
            indicators_effect_breath(i, hsv, 200);
            break;
        default:
            hsv.h = 0;
            hsv.s = 250;
            indicators_effect_breath(i, hsv, 500);
            break;
    }
}
#endif

void indicators_effect_indicator(int i, uint8_t flags, indicator_config_t cfg)
{
    static uint8_t caps_led_state = 0;
    flags = flags & g_led_config.flags[i];

#ifdef NRF_DESKTOP_ENABLE
    if (cfg.alt_usage != INDICATORS_ALT_USAGE_DISABLE) {
        if (cfg.alt_usage == INDICATORS_ALT_USAGE_BATTERY) {
            if (HAS_ANY_FLAGS(flags, LDFG_BATTERY_ALT)) {
                uint8_t battery_level = nrf_desktop_get_battery_level();
                uint8_t battery_state = nrf_desktop_get_battery_state();
                return indicators_effect_battery(i, cfg, battery_level, battery_state);
            }
        } else if ((INDICATORS_ALT_USAGE_PEER_CH0 <= cfg.alt_usage) &&
                   (cfg.alt_usage <= INDICATORS_ALT_USAGE_PEER_CH7)) {
            if (HAS_ANY_FLAGS(flags, LDFG_PEER_ALT)) {
                uint8_t peer_state = nrf_desktop_get_peer_state(cfg.alt_usage - INDICATORS_ALT_USAGE_PEER_CH0);
                return indicators_effect_peer(i, cfg, peer_state);
            }
        }
    }
#endif

    if (cfg.usage != INDICATORS_USAGE_DISABLE) {
        if (cfg.usage <= INDICATORS_USAGE_KANA) {
            if (HAS_ANY_FLAGS(flags, LDFG_MODIFIER)) {
                bool lock_state = ((interface_keyboard_led() & (0x1 << (cfg.usage - 1))) != 0);
                return indicators_effect_modifyer(i, cfg, lock_state);
            }
        }
#ifdef NRF_DESKTOP_ENABLE
        else if (cfg.usage == INDICATORS_USAGE_BATTERY) {
            if (HAS_ANY_FLAGS(flags, LDFG_BATTERY)) {
                uint8_t battery_level = nrf_desktop_get_battery_level();
                uint8_t battery_state = nrf_desktop_get_battery_state();
                return indicators_effect_battery(i, cfg, battery_level, battery_state);
            }
        } else if ((INDICATORS_USAGE_PEER_CH0 <= cfg.usage) && (cfg.usage <= INDICATORS_USAGE_PEER_CH7)) {
            if (HAS_ANY_FLAGS(flags, LDFG_PEER)) {
                uint8_t peer_state = nrf_desktop_get_peer_state(cfg.usage - INDICATORS_USAGE_PEER_CH0);
                return indicators_effect_peer(i, cfg, peer_state);
            }
        }
#endif
    }
}

bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max)
{
#ifdef NRF_DESKTOP_ENABLE
    static bool peer_unstable = false;
    static bool alt_mode = true;
    static uint16_t alt_mode_timer = 0;
    static uint8_t output_last = OUTPUT_NONE;
    uint8_t output;
    static uint8_t peer_last[8] = {0};
    uint8_t peer_state[8];
    uint8_t peer_count = nrf_desktop_get_peer_count();

    /*!< get new peer state */
    for (uint8_t i = 0; i < peer_count; i++) {
        peer_state[i] = nrf_desktop_get_peer_state(i);
    }

    output = where_to_send();

    if (!alt_mode || peer_unstable) {
        /*!< compare peer state */
        if (memcmp(peer_last, peer_state, peer_count)) {
            memcpy(peer_last, peer_state, peer_count);

            /*!< peer_state != NRF_DESKTOP_PEER_DISCONNECTED */
            /*!< peer_state != NRF_DESKTOP_PEER_CONNECTED */
            peer_unstable = 0;
            for (uint8_t i = 0; i < peer_count; i++) {
                peer_unstable |= (peer_state[i] & ~0x1) != 0;
            }

            alt_mode = true;
            alt_mode_timer = timer_read();
            uint8_t flag = rgb_matrix_get_flags();
            flag |= (flag & LDFG_BATTERY) ? LDFG_BATTERY_ALT : 0;
            flag |= (flag & LDFG_PEER) ? LDFG_PEER_ALT : 0;
            rgb_matrix_set_flags_noeeprom(flag);
            power_manager_refresh_timeout();
        }
    }

    if (output != output_last) {
        output_last = output;
        if (output == OUTPUT_USB) {
            alt_mode = false;
            rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~(LDFG_BATTERY_ALT | LDFG_PEER_ALT));
        } else if (output == OUTPUT_BLUETOOTH) {
            alt_mode = true;
            alt_mode_timer = timer_read();
            uint8_t flag = rgb_matrix_get_flags();
            flag |= (flag & LDFG_BATTERY) ? LDFG_BATTERY_ALT : 0;
            flag |= (flag & LDFG_PEER) ? LDFG_PEER_ALT : 0;
            rgb_matrix_set_flags_noeeprom(flag);
            power_manager_refresh_timeout();
        }
    } else if (alt_mode && (output == OUTPUT_USB)) {
        alt_mode = false;
        rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~(LDFG_BATTERY_ALT | LDFG_PEER_ALT));
    }

    indicators_param.flags = rgb_matrix_get_flags();
#else
    indicators_param.flags = rgb_matrix_get_flags() & ~(LDFG_BATTERY_ALT | LDFG_PEER_ALT);
#endif

    //    indicators_effect_advanced(indicators_param, led_min, led_max);

#ifdef NRF_DESKTOP_ENABLE
    if (alt_mode && !peer_unstable) {
        uint16_t timer_now = timer_read();
        if (TIMER_DIFF_16(timer_now, alt_mode_timer) > 3000) {
            alt_mode = false;
            rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~(LDFG_BATTERY_ALT | LDFG_PEER_ALT));
        }
    }
#endif

    indicators_effect_ticks = timer_read() / 4;

    return rgb_matrix_indicators_advanced_user(led_min, led_max) && rgb_matrix_check_finished_leds(led_max);
}
