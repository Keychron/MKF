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

#include <stdlib.h>
#include "keychron_tap_dance.h"
#include "via.h"
#include "keychron_task.h"
//#include "quantum.h"
#include "keychron_common.h"
#ifdef FACTORY_TEST_ENABLE
#include "factory_test.h"
#endif
#ifdef ANANLOG_MATRIX
#include "analog_matrix.h"
#endif

#include "usb_8k_report_rate.h"
#include "action.h"
#include "process_space_cadet.h"
#include "config.h"
#include "usr_gpio.h"
#include "rgb_matrix.h"
#include "keycode_config.h"
#include "usb_8k_report_rate.h"
#include "retail_demo.h"
#ifdef LATCHING_KEY_ENABLE
#include "latching_key.h"
#endif
#ifdef MACRO_REPEAT_ENABLE
#include "macro_repeat.h"
#endif

__attribute__((weak)) bool process_record_keychron_kb(uint16_t keycode, keyrecord_t *record)
{
    return true;
}

bool pre_process_record_kb(uint16_t keycode, keyrecord_t *record)
{
#ifdef MACRO_REPEAT_ENABLE
    if (!macro_repeat_process_record(keycode, record))
        return false;
#endif
    if (!tap_dance_process(keycode, record)) {
        return false;
    }
#ifdef LATCHING_KEY_ENABLE
    if (!latching_key_process_record(keycode, record))
        return false;
#endif
    return true;
}

bool process_record_keychron(uint16_t keycode, keyrecord_t *record)
{
#ifdef FACTORY_TEST_ENABLE
    if (!process_record_factory_test(keycode, record))
        return false;
#endif
    // extern bool process_record_keychron_kb(uint16_t keycode, keyrecord_t *record);

    if (!process_record_keychron_kb(keycode, record))
        return false;

    return true;
}

#if defined(LED_MATRIX_ENABLE)
bool led_matrix_indicators_keychron(void)
{
#ifdef FACTORY_TEST_ENABLE
    factory_test_indicator();
#endif
#ifdef ANANLOG_MATRIX
    analog_matrix_indicator();
#endif
    return true;
}
#endif

#if defined(RGB_MATRIX_ENABLE)
bool rgb_matrix_indicators_keychron(void)
{
#ifdef FACTORY_TEST_ENABLE
    factory_test_indicator();
#endif
#ifdef ANANLOG_MATRIX
    analog_matrix_indicator();
#endif
#ifdef REPORT_RATE_COMB_KEY
    report_rate_indication();
#endif
    return true;
}
#endif

__attribute__((weak)) bool keychron_task_kb(void)
{
    return true;
}

__attribute__((weak)) void usr_process_task_kb(void)
{
}

void keychron_task(void)
{
#ifdef FACTORY_TEST_ENABLE
    factory_test_task();
#endif
    keychron_common_task();
    usr_process_task_kb();
    //    keychron_task_kb();
    dip_layer_set_task();

#if defined(DIP_3POS_FUNC_ENABLE) && !defined(REPORT_RATE_SWITCH_ENABLE)
    report_rate_dip_set_task();
#endif
#ifdef REPORT_RATE_SWITCH_ENABLE
    report_rate_switch_task();
#endif

    via_rgb_notify_task();
    tap_dance_task();
    action_mouse_task();
    space_cadet_task();

    factory_test_indicator();

    retail_demo_task();

#ifdef MACRO_REPEAT_ENABLE
    macro_repeat_task();
#endif
#ifdef LATCHING_KEY_ENABLE
    latching_key_task();
#endif
}

__attribute__((weak)) bool usr_process_record_kb(uint16_t keycode, keyrecord_t *record)
{
    return true;
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record)
{
    //    if (!process_record_user(keycode, record)) return false;
    usr_process_record_kb(keycode, record);
    if (keycode_config(keycode) == KC_NO) {
        return false;
    }
    if (!process_record_keychron(keycode, record)) {
        return false;
    }
    if (!process_record_keychron_common(keycode, record)) {
        return false;
    }
    return true;
}

#ifdef RGB_MATRIX_ENABLE
bool rgb_matrix_indicators_kb(void)
{
    if (!rgb_matrix_indicators_user())
        return false;

    rgb_matrix_indicators_keychron();

    return false;
}
#endif

#ifdef LED_MATRIX_ENABLE
bool led_matrix_indicators_kb(void)
{
    if (!led_matrix_indicators_user())
        return false;

    led_matrix_indicators_keychron();

    return true;
}
#endif
