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

//#include QMK_KEYBOARD_H
#include "keychron_tap_dance.h"
#include "keychron_common.h"
//#include "raw_hid.h"
#include "version.h"
#include "config.h"
#include "usb_8k_report_rate.h"
#include "timer.h"

#ifdef FACTORY_TEST_ENABLE
#include "factory_test.h"
#include "keychron_common.h"
#endif
#include "usr_gpio.h"
#include "send_string.h"

#ifdef ANANLOG_MATRIX
#include "profile.h"
#endif
#include "action.h"
#include "action_layer.h"
#ifdef LATCHING_KEY_ENABLE
#include "latching_key.h"
#endif
#ifdef MACRO_REPEAT_ENABLE
#include "macro_repeat.h"
#endif
/* Override in the board configuration; keep Enter keycodes outside the URL. */
#ifndef LAUNCHER_URL
#define LAUNCHER_URL "https://launcher.keychron.com"
#endif

bool is_siri_active = false;
uint32_t siri_timer = 0;

static uint8_t mac_keycode[4] = {
    KC_LOPT,
    KC_ROPT,
    KC_LCMD,
    KC_RCMD,
};

static key_combination_t key_comb_list[] = {
    {2, {KC_LWIN, KC_TAB}}, {2, {KC_LWIN, KC_E}}, {3, {KC_LSFT, KC_LCMD, KC_4}}, {2, {KC_LWIN, KC_C}},
#ifdef KC_VOICE
    {2, {KC_LWIN, KC_H}},
#endif
};
#ifdef OPENRGB_ENABLE
extern uint8_t is_orgb_mode;
#endif
void keychron_common_init(void)
{
#ifdef DIP_3POS_FUNC_ENABLE
    dip_3pos_func_init();
#endif
#ifdef HSUSB_8K_ENABLE
    report_rate_init();
#endif
#ifdef REPORT_RATE_SWITCH_ENABLE
    report_rate_switch_init();
#endif
    dip_layer_init();
    tap_dance_init();
#if defined(RGB_MATRIX_ENABLE) && defined(KEYCHRON_RGB_ENABLE)
    extern void eeconfig_init_custom_rgb(void);
    eeconfig_init_custom_rgb();
#endif
#ifdef LATCHING_KEY_ENABLE
    latching_key_init();
#endif
#ifdef MACRO_REPEAT_ENABLE
    macro_repeat_init();
#endif
}

#ifdef KC_OSSW_ENABLE
__attribute__((weak)) bool kc_ossw_process_record_kb(keyrecord_t *record)
{
    (void)record;
    return true;
}
#endif

bool process_record_keychron_common(uint16_t keycode, keyrecord_t *record)
{
    bool state = true;
    switch (keycode) {
        case KC_MCTRL:
            if (record->event.pressed) {
                register_code(KC_MISSION_CONTROL);
            } else {
                unregister_code(KC_MISSION_CONTROL);
            }
            return false; // Skip all further processing of this key
        case KC_LNPAD:
            if (record->event.pressed) {
                register_code(KC_LAUNCHPAD);
            } else {
                unregister_code(KC_LAUNCHPAD);
            }
            return false; // Skip all further processing of this key
        case KC_LOPTN:
        case KC_ROPTN:
        case KC_LCMMD:
        case KC_RCMMD:
            if (record->event.pressed) {
                register_code(mac_keycode[keycode - KC_LOPTN]);
            } else {
                unregister_code(mac_keycode[keycode - KC_LOPTN]);
            }
            return false; // Skip all further processing of this key
        case KC_GLOBE:
            action_send_consumer_report(record->event.pressed ? 0x29D : 0);
            return false;
        case KC_FOCUS:
            action_send_system_report(record->event.pressed ? 0x9B : 0);
            return false;
        case KC_SIRI:
            if (record->event.pressed) {
                if (!is_siri_active) {
                    is_siri_active = true;
                    register_code(KC_LCMD);
                    register_code(KC_SPACE);
                }
                siri_timer = timer_read32();
            } else {
                // Do something else when release
            }
            return false; // Skip all further processing of this key
        case KC_TASK:
        case KC_FILE:
        case KC_SNAP:
        case KC_CTANA:
#ifdef KC_VOICE
        case KC_VOICE:
#endif
            if (record->event.pressed) {
                for (uint8_t i = 0; i < key_comb_list[keycode - KC_TASK].len; i++) {
                    register_code(key_comb_list[keycode - KC_TASK].keycode[i]);
                }
            } else {
                for (uint8_t i = 0; i < key_comb_list[keycode - KC_TASK].len; i++) {
                    unregister_code(key_comb_list[keycode - KC_TASK].keycode[i]);
                }
            }
            return false; // Skip all further processing of this key
#ifdef OPENRGB_ENABLE
        case SW_ORGB_VIA:
            if (record->event.pressed) {
                //is_orgb_mode = ~is_orgb_mode;
                if (is_orgb_mode == 0x01)
                    is_orgb_mode = 0x00;
                else
                    is_orgb_mode = 0x01;
            }
            break;
#endif
#ifdef KC_OSSW_ENABLE
        case KC_OSSW:
            if (!kc_ossw_process_record_kb(record)) {
                return false;
            }
            return true;
#endif
            /* Keypad Enter avoids input methods that intercept the main Enter key. */
#ifndef KC_MAC_LAUNCHER_DISABLE
        case MAC_LCHR:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI(" ") SS_DELAY(400) LAUNCHER_URL SS_TAP(X_KP_ENTER) SS_TAP(X_KP_ENTER)
                                SS_TAP(X_KP_ENTER));
            }
            return false;
#endif
#ifndef KC_WIN_LAUNCHER_DISABLE
        case WIN_LCHR:
            if (record->event.pressed) {
                SEND_STRING(SS_LGUI("r") SS_DELAY(300) LAUNCHER_URL SS_TAP(X_KP_ENTER) SS_TAP(X_KP_ENTER));
            }
            return false;
#endif

        default:
#ifdef ANANLOG_MATRIX
            state = process_record_profile(keycode, record);
#endif
#ifdef REPORT_RATE_COMB_KEY
            state &= process_record_report_rate(keycode, record);
#endif
            return state;
            break;
    }

    return true;
}

void keychron_common_task(void)
{
    if (is_siri_active && timer_elapsed32(siri_timer) > 500) {
        unregister_code(KC_LCMD);
        unregister_code(KC_SPACE);
        is_siri_active = false;
        siri_timer = 0;
    }
#ifdef ANANLOG_MATRIX
    process_profile_select_combo();
#endif
#ifdef REPORT_RATE_COMB_KEY
    process_report_rate_select_combo();
#endif
}
