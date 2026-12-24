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

#pragma once

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "eeconfig.h"
#include "rgb_matrix.h"

typedef union {
    uint8_t raw[8];
    struct __attribute__((packed)) {
        uint8_t usage;
        uint8_t alt_usage;
        uint8_t mode;
        uint8_t speed;
        uint8_t invert : 1;
        uint8_t nocover : 1;
        uint8_t : 6;
        HSV hsv;
    };
} indicator_config_t;

_Static_assert(sizeof(indicator_config_t) == 8, "RGB Indicator EECONFIG out of spec.");

typedef struct {
    indicator_config_t *config[10];
    uint8_t flags;
} indicators_effect_param_t;

enum {
    INDICATORS_EFFECT_MIN,
    INDICATORS_EFFECT_SOLID,
    INDICATORS_EFFECT_BREATH,
    INDICATORS_EFFECT_RAINBOW,
    INDICATORS_EFFECT_MAX,
};

enum {
    INDICATORS_USAGE_DISABLE,
    INDICATORS_USAGE_NUM_LOCK,
    INDICATORS_USAGE_CAPS_LOCK,
    INDICATORS_USAGE_SCROLL_LOCK,
    INDICATORS_USAGE_COMPOSE,
    INDICATORS_USAGE_KANA,
    INDICATORS_USAGE_BATTERY,
    INDICATORS_USAGE_PEER_CH0,
    INDICATORS_USAGE_PEER_CH1,
    INDICATORS_USAGE_PEER_CH2,
    INDICATORS_USAGE_PEER_CH3,
    INDICATORS_USAGE_PEER_CH4,
    INDICATORS_USAGE_PEER_CH5,
    INDICATORS_USAGE_PEER_CH6,
    INDICATORS_USAGE_PEER_CH7,
    INDICATORS_USAGE_MAX,
};

enum {
    INDICATORS_ALT_USAGE_DISABLE,
    INDICATORS_ALT_USAGE_BATTERY,
    INDICATORS_ALT_USAGE_PEER_CH0,
    INDICATORS_ALT_USAGE_PEER_CH1,
    INDICATORS_ALT_USAGE_PEER_CH2,
    INDICATORS_ALT_USAGE_PEER_CH3,
    INDICATORS_ALT_USAGE_PEER_CH4,
    INDICATORS_ALT_USAGE_PEER_CH5,
    INDICATORS_ALT_USAGE_PEER_CH6,
    INDICATORS_ALT_USAGE_PEER_CH7,
    INDICATORS_ALT_USAGE_MAX,
};

extern void eeconfig_update_indicators(void);
extern void eeconfig_update_indicators_default(void);

extern void indicators_set_mode_eeprom_helper(uint8_t index, uint8_t mode, bool write_to_eeprom);
extern void indicators_set_mode_noeeprom(uint8_t index, uint8_t mode);
extern void indicators_set_mode(uint8_t index, uint8_t mode);
extern uint8_t indicators_get_mode(uint8_t index);
extern void indicators_set_hsv_eeprom_helper(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val,
                                             bool write_to_eeprom);
extern void indicators_set_hsv_noeeprom(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val);
extern void indicators_set_hsv(uint8_t index, uint8_t hue, uint8_t sat, uint8_t val);
extern HSV indicators_get_hsv(uint8_t index);
extern uint8_t indicators_get_hue(uint8_t index);
extern uint8_t indicators_get_sat(uint8_t index);
extern uint8_t indicators_get_val(uint8_t index);
extern void indicators_set_speed_eeprom_helper(uint8_t index, uint8_t speed, bool write_to_eeprom);
extern void indicators_set_speed_noeeprom(uint8_t index, uint8_t speed);
extern void indicators_set_speed(uint8_t index, uint8_t speed);
extern uint8_t indicators_get_speed(uint8_t index);
extern void indicators_set_usage_eeprom_helper(uint8_t index, uint8_t usage, bool write_to_eeprom);
extern void indicators_set_usage_noeeprom(uint8_t index, uint8_t usage);
extern void indicators_set_usage(uint8_t index, uint8_t usage);
extern uint8_t indicators_get_usage(uint8_t index);
extern void indicators_set_alt_usage_eeprom_helper(uint8_t index, uint8_t alt_usage, bool write_to_eeprom);
extern void indicators_set_alt_usage_noeeprom(uint8_t index, uint8_t alt_usage);
extern void indicators_set_alt_usage(uint8_t index, uint8_t alt_usage);
extern uint8_t indicators_get_alt_usage(uint8_t index);
extern void indicators_set_invert_eeprom_helper(uint8_t index, bool invert, bool write_to_eeprom);
extern void indicators_set_invert_noeeprom(uint8_t index, bool invert);
extern void indicators_set_invert(uint8_t index, bool invert);
extern bool indicators_get_invert(uint8_t index);
extern void indicators_set_nocover_eeprom_helper(uint8_t index, bool nocover, bool write_to_eeprom);
extern void indicators_set_nocover_noeeprom(uint8_t index, bool nocover);
extern void indicators_set_nocover(uint8_t index, bool nocover);
extern bool indicators_get_nocover(uint8_t index);

extern bool indicators_get_enabled(uint8_t idx);
extern bool indicators_get_any_work_mode(void);

extern void indicators_init(void);
extern void indicators_task(void);

extern void indicators_effect_on(int i, RGB rgb);
extern void indicators_effect_breath(int i, HSV hsv, uint16_t t);
extern void indicators_effect_rainbow(int i, HSV hsv, uint16_t t);
extern void indicators_effect_indicator(int i, uint8_t flags, indicator_config_t cfg);

#define INDICATOR_EFFECT_INDICATOR_HELPER(i, config_idx) indicators_effect_indicator(i, param.flags, *param.config[config_idx])
