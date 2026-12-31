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

#include "keychron_tap_dance.h"
#include "keychron_common.h"
#include "config.h"
#include "action_layer.h"

#ifdef FACTORY_TEST_ENABLE
#include "factory_test.h"
#endif
#ifdef ANANLOG_MATRIX
#include "analog_matrix.h"
#endif
#ifdef DYNAMIC_DEBOUNCE_ENABLE
#include "keychron_debounce.h"
#endif
#ifdef SNAP_CLICK_ENABLE
#include "snap_click.h"
#endif
#include <string.h>
#include "usb_8k_report_rate.h"
#include "usr_gpio.h"
#include "keychron_debounce.h"
#include "keychron_tap_dance.h"
#include "keychron_common.h"
#include "matrix.h"
#include "keychron_raw_hid.h"
#include "bootloader_confirm.h"
#ifdef SIDE_LED_VDD
#include "via.h"
#endif
#ifdef LATCHING_KEY_ENABLE
#include "latching_key.h"
#endif
#ifdef KEYMAP_RESET_ENABLE
#include "dynamic_keymap.h"
#endif

extern void dfu_info_rx(uint8_t *data, uint8_t length);

#ifdef OPENRGB_ENABLE
extern uint8_t is_orgb_mode;
#ifdef RGB_MATRIX_ENABLE
#include "rgb_matrix.h"
#endif
#endif

extern layer_state_t default_layer_state;

void get_support_feature(uint8_t *data)
{
    uint8_t i = 0;
    uint16_t caps = 0
#ifdef HSUSB_8K_ENABLE
                    | CAP_HSUSB_8K
#endif
#ifdef ANANLOG_MATRIX
                    | CAP_ANALOG_MATRIX
#endif
#ifdef NKRO_ENABLE
                    | CAP_NKRO
#endif
#ifdef LED_MATRIX_ENABLE
                    | CAP_LED_MATRIX
#endif
#ifdef RGB_MATRIX_ENABLE
                    | CAP_RGB_MATRIX
#endif
#ifdef LCD_ENABLE
                    | CAP_LCD_DISPLAY
#endif
#ifdef BOOTLOADER_ENABLE
                    | CAP_BOOTLOADER
#endif
#ifdef THREE_CFG_SWITCH_ENABLE
                    | CAP_3_CFG_SWITCH
#endif
        ;

    uint32_t features = FEATURE_TAP_DANCE | FEATURE_DEFAULT_LAYER | FEATURE_DFU_INFO | FEATURE_LANGUAGE
#ifdef VIA_ENABLE
                        | FEATURE_VIA
#endif
#ifdef KEYCHRON_RGB_ENABLE
                        | FEATURE_KEYCHRON_RGB
#endif
#ifdef FACTORY_TEST_ENABLE
                        | FEATURE_FACTORY_TEST
#endif
#ifdef DYNAMIC_DEBOUNCE_ENABLE
                        | FEATURE_DYNAMIC_DEBOUNCE
#endif
#ifdef SNAP_CLICK_ENABLE
                        | FEATURE_SNAP_CLICK
#endif
#ifdef HSUSB_8K_ENABLE
                        | FEATURE_REPORT_RATE
#endif
#ifdef THREE_CFG_SWITCH_ENABLE
                        | FEATURE_3_CFG_SWITCH
#endif
#ifdef REMOTE_FACTORY_RESET_ENABLE
                        | FEATURE_REMOTE_FACTORY_RESET
#endif
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
                        | FEATURE_SETTINGS_CHANGED_NOTIFY
#endif
#ifdef NKRO_ENABLE
                        | FEATURE_NKRO
#endif
#ifdef KEYMAP_RESET_ENABLE
                        | FEATURE_KEYMAP_RESET
#endif
#ifdef RESERVED_KEYCODE_RANGE
                        | FEATURE_QUICK_START_KEYCODE
#endif
#ifdef BOOTLOADER_TRIGGER_ENABLE
                        | FEATURE_BOOTLOADER_TRIGGER
#endif
#ifdef LATCHING_KEY_ENABLE
                        | FEATURE_LATCHING_KEY
#endif
#ifdef MACRO_REPEAT_ENABLE
                        | FEATURE_MACRO_REPEAT
#endif
        ;

    data[i++] = KC_SUCCESS;
    /* This byte ensures forward compatibility for PC drivers when new capabilities are added.
       - `CAP_IDX_MAX` indicates the maximum capability index supported by the current hardware.
       - If a new capability bit is added in the future, the driver will check `CAP_IDX_MAX` to
         understand the total number of supported capabilities. */
    data[i++] = CAP_IDX_MAX;
    memcpy(&data[i], &caps, sizeof(caps));

    i += sizeof(caps);
    data[i++] = FEATURE_IDX_MAX;
    memcpy(&data[i], &features, sizeof(features));
}

void get_firmware_version(uint8_t *data)
{
    uint8_t i = 0;
    data[i++] = 'v';
    if ((DEVICE_VER & 0xF000) != 0)
        itoa((DEVICE_VER >> 12), (char *)&data[i++], 16);
    itoa((DEVICE_VER >> 8) & 0xF, (char *)&data[i++], 16);
    data[i++] = '.';
    itoa((DEVICE_VER >> 4) & 0xF, (char *)&data[i++], 16);
    data[i++] = '.';
    itoa(DEVICE_VER & 0xF, (char *)&data[i++], 16);
    data[i++] = ' ';
    memcpy(&data[i], QMK_BUILDDATE, strlen(QMK_BUILDDATE));
    i += strlen(QMK_BUILDDATE);
}

#ifdef ANANLOG_MATRIX
void send_analog_matrix(uint8_t *data, uint8_t length)
{
    uint8_t offset = data[2];
    uint8_t rows = 28 / ((MATRIX_COLS + 7) / 8);
    uint8_t i = 3;
    for (uint8_t row = 0; row < rows && row + offset < MATRIX_ROWS; row++) {
        matrix_row_t value = analog_matrix_get_row(row + offset);
#if (MATRIX_COLS > 24)
        data[i++] = (value >> 24) & 0xFF;
#endif
#if (MATRIX_COLS > 16)
        data[i++] = (value >> 16) & 0xFF;
#endif
#if (MATRIX_COLS > 8)
        data[i++] = (value >> 8) & 0xFF;
#endif
        data[i++] = value & 0xFF;
    }
    interface_raw_send(data, length);
}
#endif

#include <string.h>
extern void kc_rgb_matrix_rx(uint8_t *data, uint8_t length);
bool kc_raw_hid_rx(uint8_t *data, uint8_t length)
{

#if defined(ANANLOG_MATRIX) && defined(VIA_ENABLE)
    if (data[0] == id_get_keyboard_value && data[1] == id_switch_matrix_state) {
        send_analog_matrix(data, length);
        return false;
    }
#endif
#if defined(SIDE_LED_VDD)
    if (((data[0] == id_custom_set_value) || (data[0] == id_custom_get_value) || (data[0] == id_custom_save)) &&
#ifdef SIDE_LED_USE_RGB_MATRIX
        (data[1] == id_side_rgb_matrix_channel)
#else
        (data[1] == id_side_rgb_strip_channel)
#endif
    ) {
        extern void side_rgb_matrix_command(uint8_t * data, uint8_t length);
        side_rgb_matrix_command(data, length);
        interface_raw_send(data, length);
        return true;
    }
#endif
    switch (data[0]) {
        case KC_GET_PROTOCOL_VERSION:
            data[1] = PROTOCOL_VERSION;
            data[2] = 0;
            data[3] = QMK_COMMAND_SET;
            break;

        case KC_GET_FIRMWARE_VERSION:
            get_firmware_version(&data[1]);
            break;

        case KC_GET_SUPPORT_FEATURE:
            get_support_feature(&data[1]);
            break;

        case KC_GET_DEFAULT_LAYER:
            if (length >= 8) {
                layer_status_build(data);
            }
            break;

        case KC_MISC_CMD_GROUP:
            switch (data[1]) {
                case MISC_GET_PROTOCOL_VER:
                    data[2] = 0;
                    data[3] = MISC_PROTOCOL_VERSION & 0xFF;
                    data[4] = (MISC_PROTOCOL_VERSION >> 8) & 0xFF;
                    data[5] = 0;
                    data[6] = 0
#ifdef KEYMAP_RESET_ENABLE
                              | 0x02
#endif
                        ;
                    break;

                case DFU_INFO_GET:
                    dfu_info_rx(data, length);
                    break;

#ifdef HSUSB_8K_ENABLE
                case REPORT_RATE_GET ... REPORT_RATE_SET:
                    report_rate_hid_rx(data, length);
                    break;
#endif
#ifdef DIP_3POS_FUNC_ENABLE
                case DIP_SWITCH_GET ... DIP_SWITCH_SET:
                    dip_3pos_func_hid_rx(data, length);
                    break;
#endif
                case DEBOUNCE_GET ... DEBOUNCE_SET:
                    debounce_rx(data, length);
                    break;

#ifdef KEYMAP_RESET_ENABLE
                case KEYMAP_RESET: {
                    uint8_t layer_mask = data[2];
                    uint8_t encoder_mask = data[3];
                    uint32_t row_mask[MATRIX_ROWS] = {0};
                    for (uint8_t i = 0, j = 4; i < MATRIX_ROWS; i++, j += 3) {
                        memcpy(&row_mask[i], &data[j], 3);
                    }
                    /* Clear all pressed key states before resetting keymap to prevent stuck keys */
                    action_clr_all_keys();
                    action_send_consumer_report(0);
                    action_send_system_report(0);
#ifdef ANANLOG_MATRIX
                    extern void clear_matrix_row(void);
                    clear_matrix_row();
#endif
                    data[2] = dynamic_keymap_reset_keys(layer_mask, encoder_mask, row_mask) ? 0 : 1;
                } break;
#endif
                case TAP_DANCE_CFG_GET:
                case TAP_DANCE_CFG_SET:
                    tap_dance_rx(data, length);
                    break;
                case BOOTLOADER_JUMP:
                    bootloader_confirm_rx(data, length);
                    return true;
#ifdef LATCHING_KEY_ENABLE
                case LATCH_CFG_GET_COUNT ... LATCH_CFG_SET:
                case LATCH_TURBO_MS_GET:
                case LATCH_TURBO_MS_SET:
                    latching_key_raw_hid_rx(data, length);
                    break;
#endif
#ifdef MACRO_REPEAT_ENABLE
                case MACRO_REPEAT_GET ... MACRO_REPEAT_SET:
                    extern void macro_repeat_raw_hid_rx(uint8_t * data, uint8_t length);
                    macro_repeat_raw_hid_rx(data, length);
                    break;
#endif

                default:
                    data[0] = 0xFF;
                    data[1] = 0;
                    break;
            }
            break;
#ifdef KEYCHRON_RGB_ENABLE
        case KC_KEYCHRON_RGB:
            kc_rgb_matrix_rx(data, length);
            break;
#endif
#ifdef ANANLOG_MATRIX
        case KC_ANALOG_MATRIX:
            analog_matrix_rx(data, length);
            return true;
#endif
#ifdef FACTORY_TEST_ENABLE
        case KC_FACTORY_TEST:
            factory_test_rx(data, length);
            return true;
#endif
#ifdef OPENRGB_ENABLE
        case KC_SET_OPENRGB_VIA:
            is_orgb_mode = (data[1] != 0x00) ? 1 : 0;
            if (!is_orgb_mode) {
                rgb_matrix_reload_from_eeprom(); /* restore lighting effect to pre-OpenRGB state */
            }
            break;
#endif
        default:
            return false;
    }

    interface_raw_send(data, length);
    return true;
}

#if defined(VIA_ENABLE)
bool via_command_kb(uint8_t *data, uint8_t length)
{
#ifdef LATCHING_KEY_ENABLE
    latching_key_keymap_set(data, length);
#endif
    return kc_raw_hid_rx(data, length);
}
#else
void raw_hid_receive(uint8_t *data, uint8_t length)
{
    kc_raw_hid_rx(data, length);
}
#endif
