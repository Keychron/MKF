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
#define DBG_TAG "svc via"

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "log.h"

#include "config.h"
#include "keycode.h"
#include "keyboard.h"
#include "via.h"
#include "eeprom.h"
#include "eeconfig.h"
#include "action.h"
#include "via.h"
#include "via_extensions.h"
#include "linear.h"
#include "rgb_matrix.h"
#include "indicators_effect.h"
#ifdef NKRO_ENABLE
#include "../keycode_cfg/keycode_config.h"
extern keymap_config_t keymap_config;
#endif

enum via_apc_enums {
    id_via_clear_eeprom = 1,
    id_via_enter_bootloader = 2,
    id_via_rgb_flag_modifier = 3,
    id_via_rgb_flag_underglow = 4,
    id_via_rgb_flag_keylight = 5,
    id_via_rgb_flag_indicator = 6,
    id_via_rgb_flag_battery = 7,
    id_via_rgb_flag_peer = 8,
    id_via_output_select = 9,
    id_via_debounce_time = 10,
    id_via_nkro = 11,
    id_via_rsvd0 = 12,
    id_via_rsvd1 = 13,
    id_via_rsvd2 = 14,
    id_via_rsvd3 = 15,
    id_via_pm_weak_timeout = 16,
    id_via_pm_deep_timeout = 17,
    id_via_pm_rsvd0 = 18,
    id_via_pm_rsvd1 = 19,
    id_via_pm_rsvd2 = 20,
    id_via_pm_rsvd3 = 21,
    id_via_indicators_usage = 22,
    id_via_indicators_alt_usage = 23,
    id_via_indicators_mode = 24,
    id_via_indicators_color = 25,
    id_via_indicators_speed = 26,
    id_via_indicators_brightness = 27,
    id_via_indicators_supported = 28,
    id_via_indicators_invert = 29,
    id_via_indicators_nocover = 30,
    id_via_indicators_rsvd2 = 31,
    id_via_indicators_rsvd3 = 32,
    id_via_nrf_desktop_noselector = 33,
    id_via_nrf_desktop_selector = 34,
    id_via_nrf_desktop_ble_mode = 35,
    id_via_nrf_desktop_llpm_mode = 36,
    id_via_nrf_desktop_esb_mode = 37,
    id_via_nrf_desktop_failsafe = 38,
    id_via_nrf_desktop_llpm_supported = 39,
    id_via_nrf_desktop_esb_supported = 40,
    id_via_nrf_desktop_rsvd0 = 41,
    id_via_nrf_desktop_rsvd1 = 42,
    id_via_nrf_desktop_rsvd2 = 43,
    id_via_nrf_desktop_rsvd3 = 44,
    id_via_linear_calibration_losetup = 97,
    id_via_linear_calibration_lodone_hisetup = 98,
    id_via_linear_calibration_hidone = 99,
};

// Handle the data received by the keyboard from the VIA menus
void via_extensions_set_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);

    switch (*value_id) {
        case id_via_clear_eeprom: {
            if (value_data[0]) {
                eeconfig_disable();

                soft_reset_keyboard();
            }
            break;
        }
        case id_via_enter_bootloader: {
            if (value_data[0]) {
                reset_keyboard();
            }
            break;
        }
        case id_via_rgb_flag_modifier: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_MODIFIER);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_MODIFIER);
            }
            break;
        }
        case id_via_rgb_flag_underglow: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_UNDERGLOW);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_UNDERGLOW);
            }
            break;
        }
        case id_via_rgb_flag_keylight: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_KEYLIGHT);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_KEYLIGHT);
            }
            break;
        }
        case id_via_rgb_flag_indicator: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_INDICATOR);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_INDICATOR);
            }
            break;
        }
        case id_via_rgb_flag_battery: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_BATTERY);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_BATTERY);
            }
            break;
        }
        case id_via_rgb_flag_peer: {
            if (value_data[0]) {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() | LDFG_PEER);
            } else {
                rgb_matrix_set_flags_noeeprom(rgb_matrix_get_flags() & ~LDFG_PEER);
            }
            break;
        }
        case id_via_nkro: {
#ifdef NKRO_ENABLE
            //        clear_keyboard();
            action_clr_keys();
            keymap_config.nkro = value_data[0];
            eeconfig_update_keymap(keymap_config.raw);
            action_clr_keys();
//        clear_keyboard();
#endif
            break;
        }
        case id_via_indicators_usage: {
            indicators_set_usage_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_indicators_alt_usage: {
            indicators_set_alt_usage_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_indicators_mode: {
            indicators_set_mode_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_indicators_color: {
            indicators_set_hsv_noeeprom(value_data[0], value_data[1], value_data[2], indicators_get_val(value_data[0]));
            break;
        }
        case id_via_indicators_speed: {
            indicators_set_speed_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_indicators_brightness: {
            indicators_set_hsv_noeeprom(value_data[0], indicators_get_hue(value_data[0]),
                                        indicators_get_sat(value_data[0]), value_data[1]);
            break;
        }
        case id_via_indicators_supported: {
            break;
        }
        case id_via_indicators_invert: {
            indicators_set_invert_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_indicators_nocover: {
            indicators_set_nocover_noeeprom(value_data[0], value_data[1]);
            break;
        }
        case id_via_linear_calibration_losetup: {
            //linear_calibration_lo_setup();
            break;
        }
        case id_via_linear_calibration_lodone_hisetup: {
            //linear_calibration_lo_done_hi_setup();
            break;
        }
        case id_via_linear_calibration_hidone: {
            //linear_calibration_hi_done();
            break;
        }
    }
}

// Handle the data sent by the keyboard to the VIA menus
void via_extensions_get_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);

    switch (*value_id) {
        case id_via_clear_eeprom: {
            value_data[0] = 0;
            break;
        }
        case id_via_enter_bootloader: {
            value_data[0] = 0;
            break;
        }
        case id_via_rgb_flag_modifier: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_MODIFIER) != 0;
            break;
        }
        case id_via_rgb_flag_underglow: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_UNDERGLOW) != 0;
            break;
        }
        case id_via_rgb_flag_keylight: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_KEYLIGHT) != 0;
            break;
        }
        case id_via_rgb_flag_indicator: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_INDICATOR) != 0;
            break;
        }
        case id_via_rgb_flag_battery: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_BATTERY) != 0;
            break;
        }
        case id_via_rgb_flag_peer: {
            value_data[0] = (rgb_matrix_get_flags() & LDFG_PEER) != 0;
            break;
        }
        case id_via_nkro: {
#ifdef NKRO_ENABLE
            value_data[0] = keymap_config.nkro;
#else
            value_data[0] = 1;
#endif
            break;
        }
        case id_via_indicators_usage: {
            value_data[1] = indicators_get_usage(value_data[0]);
            break;
        }
        case id_via_indicators_alt_usage: {
            value_data[1] = indicators_get_alt_usage(value_data[0]);
            break;
        }
        case id_via_indicators_mode: {
            value_data[1] = indicators_get_mode(value_data[0]);
            break;
        }
        case id_via_indicators_color: {
            value_data[1] = indicators_get_hue(value_data[0]);
            value_data[2] = indicators_get_sat(value_data[0]);
            break;
        }
        case id_via_indicators_speed: {
            value_data[1] = indicators_get_speed(value_data[0]);
            break;
        }
        case id_via_indicators_brightness: {
            value_data[1] = indicators_get_val(value_data[0]);
            break;
        }
        case id_via_indicators_supported: {
            value_data[1] = indicators_get_enabled(value_data[0]);
            break;
        }
        case id_via_indicators_invert: {
            value_data[1] = indicators_get_invert(value_data[0]);
            break;
        }
        case id_via_indicators_nocover: {
            value_data[1] = indicators_get_nocover(value_data[0]);
            break;
        }
        case id_via_linear_calibration_losetup: {
            value_data[0] = 0;
            break;
        }
        case id_via_linear_calibration_lodone_hisetup: {
            value_data[0] = 0;
            break;
        }
        case id_via_linear_calibration_hidone: {
            value_data[0] = 0;
            break;
        }
    }
}

// Save the data to persistent memory after changes are made
void via_extensions_save(void)
{
    eeconfig_update_rgb_matrix();
    eeconfig_update_indicators();
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length)
{
    (void)length;
    // data = [ command_id, channel_id, value_id, value_data ]
    uint8_t *command_id = &(data[0]);
    uint8_t *channel_id = &(data[1]);
    uint8_t *value_id_and_data = &(data[2]);

    if (*channel_id == id_custom_channel) {
        switch (*command_id) {
            case id_custom_set_value: {
                via_extensions_set_value(value_id_and_data);
                break;
            }
            case id_custom_get_value: {
                via_extensions_get_value(value_id_and_data);
                break;
            }
            case id_custom_save: {
                via_extensions_save();
                break;
            }
            default: {
                // Unhandled message.
                *command_id = id_unhandled;
                break;
            }
        }
        return;
    }

    *command_id = id_unhandled;
}
