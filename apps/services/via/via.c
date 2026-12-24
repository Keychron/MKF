/* Copyright 2019 Jason Williams (Wilba)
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
#include "log.h"
#include "config.h"
#include "keycode.h"
#include "via.h"
#include "eeprom.h"
#include "interface.h"
#include "dynamic_keymap.h"
#include "matrix.h"
#include "lib8tion.h"
#include "timer.h"
#include "raw_config.h"
#include "rgb_matrix.h"
#include "wdg_driver.h"
#ifdef SIDE_LED_VDD
#include "SideLed_common.h"
#endif

#ifdef OPENRGB_ENABLE
extern uint8_t is_orgb_mode;
extern void orgb_raw_hid_receive(uint8_t *data, uint8_t length);
#endif

bool via_eeprom_is_valid(void)
{
    uint8_t magic0 = ((__DATE__[9u] - '0') * 10u + (__DATE__[10u] - '0'));
    uint8_t magic1 = ((__DATE__[2u] == 'n' && __DATE__[1u] == 'a')   ? 1u  /*Jan*/
                      : (__DATE__[2u] == 'b')                        ? 2u  /*Feb*/
                      : (__DATE__[2u] == 'r' && __DATE__[1u] == 'a') ? 3u  /*Mar*/
                      : (__DATE__[2u] == 'r')                        ? 4u  /*Apr*/
                      : (__DATE__[2u] == 'y')                        ? 5u  /*May*/
                      : (__DATE__[2u] == 'n')                        ? 6u  /*Jun*/
                      : (__DATE__[2u] == 'l')                        ? 7u  /*Jul*/
                      : (__DATE__[2u] == 'g')                        ? 8u  /*Aug*/
                      : (__DATE__[2u] == 'p')                        ? 9u  /*Sep*/
                      : (__DATE__[2u] == 't')                        ? 10u /*Oct*/
                      : (__DATE__[2u] == 'v')                        ? 11u /*Nov*/
                                                                     : 12u /*Dec*/);
    uint8_t magic2 = ((__DATE__[4u] == ' ' ? 0 : __DATE__[4u] - '0') * 10u + (__DATE__[5u] - '0'));

    return (eeprom_read_byte((void *)VIA_EEPROM_MAGIC_ADDR + 0) == magic0 &&
            eeprom_read_byte((void *)VIA_EEPROM_MAGIC_ADDR + 1) == magic1 &&
            eeprom_read_byte((void *)VIA_EEPROM_MAGIC_ADDR + 2) == magic2);
}

void via_eeprom_set_valid(bool valid)
{
    uint8_t magic0 = ((__DATE__[9u] - '0') * 10u + (__DATE__[10u] - '0'));
    uint8_t magic1 = ((__DATE__[2u] == 'n' && __DATE__[1u] == 'a')   ? 1u  /*Jan*/
                      : (__DATE__[2u] == 'b')                        ? 2u  /*Feb*/
                      : (__DATE__[2u] == 'r' && __DATE__[1u] == 'a') ? 3u  /*Mar*/
                      : (__DATE__[2u] == 'r')                        ? 4u  /*Apr*/
                      : (__DATE__[2u] == 'y')                        ? 5u  /*May*/
                      : (__DATE__[2u] == 'n')                        ? 6u  /*Jun*/
                      : (__DATE__[2u] == 'l')                        ? 7u  /*Jul*/
                      : (__DATE__[2u] == 'g')                        ? 8u  /*Aug*/
                      : (__DATE__[2u] == 'p')                        ? 9u  /*Sep*/
                      : (__DATE__[2u] == 't')                        ? 10u /*Oct*/
                      : (__DATE__[2u] == 'v')                        ? 11u /*Nov*/
                                                                     : 12u /*Dec*/);
    uint8_t magic2 = ((__DATE__[4u] == ' ' ? 0 : __DATE__[4u] - '0') * 10u + (__DATE__[5u] - '0'));

    eeprom_update_byte((void *)VIA_EEPROM_MAGIC_ADDR + 0, valid ? magic0 : 0xFF);
    eeprom_update_byte((void *)VIA_EEPROM_MAGIC_ADDR + 1, valid ? magic1 : 0xFF);
    eeprom_update_byte((void *)VIA_EEPROM_MAGIC_ADDR + 2, valid ? magic2 : 0xFF);
}

__attribute__((weak)) void via_init_kb(void)
{
}

void via_init(void)
{
    via_init_kb();
    via_set_layout_options_kb(via_get_layout_options());

    if (!via_eeprom_is_valid()) {
        LOG_W("via_eeprom is not valid. Write default values to EEPROM.\r\n");
        eeconfig_init_via();
    }

    LOG_I("initialize\r\n");
}

void eeconfig_init_via(void)
{
    LOG_W("reset to default\r\n");
    /* set the magic number to false, in case this gets interrupted */
    via_eeprom_set_valid(false);
    /* This resets the layout options */
    via_set_layout_options(VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT);
    /* This resets the keymaps in EEPROM to what is in flash. */
    dynamic_keymap_reset();
    /* This resets the macros in EEPROM to nothing. */
    // dynamic_keymap_macro_reset();
    /* This resets the keyconfigs in EEPROM to what is in flash. */
    //    dynamic_keyconfig_reset();
    /* Save the magic number last, in case saving was interrupted */
    via_eeprom_set_valid(true);
}

/* This is generalized so the layout options EEPROM usage can be
 * variable, between 1 and 4 bytes.
 */
uint32_t via_get_layout_options(void)
{
    uint32_t value = 0;
    /* Start at the most significant byte */
    void *source = (void *)(VIA_EEPROM_LAYOUT_OPTIONS_ADDR);
    for (uint8_t i = 0; i < VIA_EEPROM_LAYOUT_OPTIONS_SIZE; i++) {
        value = value << 8;
        value |= eeprom_read_byte(source);
        source++;
    }
    return value;
}

__attribute__((weak)) void via_set_layout_options_kb(uint32_t value)
{
    (void)value;
}

void via_set_layout_options(uint32_t value)
{
    via_set_layout_options_kb(value);
    /* Start at the least significant byte */
    void *target = (void *)(VIA_EEPROM_LAYOUT_OPTIONS_ADDR + VIA_EEPROM_LAYOUT_OPTIONS_SIZE - 1);
    for (uint8_t i = 0; i < VIA_EEPROM_LAYOUT_OPTIONS_SIZE; i++) {
        eeprom_update_byte(target, value & 0xFF);
        value = value >> 8;
        target--;
    }
}

//float via_device_indication_song[][2] = SONG(STARTUP_SOUND);

/* Used by VIA to tell a device to flash LEDs (or do something else) when that
 * device becomes the active device being configured, on startup or switching
 * between devices. This function will be called six times, at 200ms interval,
 * with an incrementing value starting at zero. Since this function is called
 * an even number of times, it can call a toggle function and leave things in
 * the original state.
 */
__attribute__((weak)) void via_set_device_indication(uint8_t value)
{
    (void)value;
    rgb_matrix_toggle_noeeprom();
    //if (value == 0)
    //{
    //    PLAY_SONG(via_device_indication_song);
    //}
}

bool process_record_via(uint16_t keycode, keyrecord_t *record)
{
    if (record->event.pressed) {
        if (IS_KR_MACRO(keycode)) {
#ifdef WDG_ENABLE
            wdg_refresh();
            wdg_disable();
#endif
            uint8_t id = keycode - KR_MACRO;
            dynamic_keymap_macro_send(id);
#ifdef WDG_ENABLE
            ewdg_reset_init(1000);
            wdg_refresh();
#endif
            return false;
        }
    }

    return true;
}

/* via_custom_value_command() has the default handling of custom values for Core modules.
 * If a keyboard is using the default Core modules, it does not need to be overridden,
 * the VIA keyboard definition will have matching channel/IDs.
 *
 * If a keyboard has some extra custom values, then via_custom_value_command_kb() can be
 * overridden to handle the extra custom values, leaving via_custom_value_command() to
 * handle the custom values for Core modules.
 *
 * If a keyboard has custom values and code that are overlapping with Core modules,
 * then via_custom_value_command() can be overridden and call the same functions
 * as the default implementation, or do whatever else is required.
 *
 * DO NOT call raw_hid_send() in the override function.
 */

__attribute__((weak)) void via_custom_value_command_kb(uint8_t *data, uint8_t length)
{
    (void)length;
    /* data = [ command_id, channel_id, value_id, value_data ] */
    uint8_t *command_id = &(data[0]);
    /* Return the unhandled state */
    *command_id = id_unhandled;
}

/* This is the default handler for custom value commands.
 * It routes commands with channel IDs to command handlers as such:
 *
 *      id_qmk_rgb_matrix_channel   ->  via_qmk_rgb_matrix_command()
 *      id_qmk_audio_channel        ->  via_qmk_audio_command()
 */
__attribute__((weak)) void via_custom_value_command(uint8_t *data, uint8_t length)
{
    /* data = [ command_id, channel_id, value_id, value_data ] */
    uint8_t *channel_id = &(data[1]);
    (void)channel_id;

    if (*channel_id == id_qmk_rgb_matrix_channel) {
        via_qmk_rgb_matrix_command(data, length);
        return;
    }

#if defined(SIDE_LED_VDD)
#ifdef SIDE_LED_USE_RGB_MATRIX
    if (*channel_id == id_side_rgb_matrix_channel)
#else
    if (*channel_id == id_side_rgb_strip_channel)
#endif
    {
        side_rgb_matrix_command(data, length);
        return;
    }
#endif

    /* If we haven't returned before here, then let the keyboard level code */
    /* handle this, if it is overridden, otherwise by default, this will */
    /* return the unhandled state. */
    via_custom_value_command_kb(data, length);
}

__attribute__((weak)) bool via_command_kb(uint8_t *data, uint8_t length)
{
    return false;
}

void interface_raw_recv(uint8_t *data, uint8_t length)
{
    uint8_t *command_id = &(data[0]);
    uint8_t *command_data = &(data[1]);
    if (length > USB_MAX_DATA_LEN) {
        return;
    }
#ifdef OPENRGB_ENABLE
    if (is_orgb_mode) {
        /* 0xb0 0x00 = web driver requests exit from OpenRGB mode */
        if (*command_id == 0xb0 && command_data[0] == 0x00) {
            is_orgb_mode = 0;
            rgb_matrix_reload_from_eeprom();  /* restore lighting effect to pre-OpenRGB state */
            interface_raw_send(data, length); /* echo back so driver doesn't time out */
            return;
        }
        orgb_raw_hid_receive(data, length);
        return;
    }
    /* OpenRGB uses 0xb0 as a handshake byte to enter OpenRGB mode.
     * 0xb0 0x00 is a common error packet that should not trigger mode switch. */
    if (*command_id == 0xb0 && command_data[0] != 0x00) {
        is_orgb_mode = 1;
        orgb_raw_hid_receive(command_data, length - 1);
        return;
    }
#endif
    if (via_command_kb(data, length)) {
        return;
    }
#if 1
    switch (*command_id) {
        case id_get_protocol_version: {
            command_data[0] = VIA_PROTOCOL_VERSION >> 8;
            command_data[1] = VIA_PROTOCOL_VERSION & 0xFF;
            break;
        }
        case id_get_keyboard_value: {
            switch (command_data[0]) {
                case id_uptime: {
                    uint32_t value = timer_read32();
                    command_data[1] = (value >> 24) & 0xFF;
                    command_data[2] = (value >> 16) & 0xFF;
                    command_data[3] = (value >> 8) & 0xFF;
                    command_data[4] = value & 0xFF;
                    break;
                }
                case id_layout_options: {
                    uint32_t value = via_get_layout_options();
                    command_data[1] = (value >> 24) & 0xFF;
                    command_data[2] = (value >> 16) & 0xFF;
                    command_data[3] = (value >> 8) & 0xFF;
                    command_data[4] = value & 0xFF;
                    break;
                }
                case id_switch_matrix_state: {
                    uint8_t offset = command_data[1];
                    uint8_t rows = 28 / ((MATRIX_COLS + 7) / 8);
                    uint8_t i = 2;
                    for (uint8_t row = 0; row < rows && row + offset < MATRIX_ROWS; row++) {
                        matrix_row_t value = matrix_get_row(row + offset);
#if (MATRIX_COLS > 24)
                        command_data[i++] = (value >> 24) & 0xFF;
#endif
#if (MATRIX_COLS > 16)
                        command_data[i++] = (value >> 16) & 0xFF;
#endif
#if (MATRIX_COLS > 8)
                        command_data[i++] = (value >> 8) & 0xFF;
#endif
                        command_data[i++] = value & 0xFF;
                    }
                    break;
                }
                case id_firmware_version: {
                    uint32_t value = VIA_FIRMWARE_VERSION;
                    command_data[1] = (value >> 24) & 0xFF;
                    command_data[2] = (value >> 16) & 0xFF;
                    command_data[3] = (value >> 8) & 0xFF;
                    command_data[4] = value & 0xFF;
                    break;
                }
                default: {
                    /* The value ID is not known */
                    /* Return the unhandled state */
                    *command_id = id_unhandled;
                    break;
                }
            }
            break;
        }
        case id_set_keyboard_value: {
            switch (command_data[0]) {
                case id_layout_options: {
                    uint32_t value = ((uint32_t)command_data[1] << 24) | ((uint32_t)command_data[2] << 16) |
                                     ((uint32_t)command_data[3] << 8) | (uint32_t)command_data[4];
                    via_set_layout_options(value);
                    break;
                }
                case id_device_indication: {
                    uint8_t value = command_data[1];
                    via_set_device_indication(value);
                    break;
                }
                default: {
                    /* The value ID is not known */
                    /* Return the unhandled state */
                    *command_id = id_unhandled;
                    break;
                }
            }
            break;
        }
        case id_dynamic_keymap_get_keycode: {
            uint16_t keycode = dynamic_keymap_get_keycode(command_data[0], command_data[1], command_data[2]);
            command_data[3] = keycode >> 8;
            command_data[4] = keycode & 0xFF;
            break;
        }
        case id_dynamic_keymap_set_keycode: {
            dynamic_keymap_set_keycode(command_data[0], command_data[1], command_data[2],
                                       (command_data[3] << 8) | command_data[4]);
            break;
        }
        case id_dynamic_keymap_reset: {
            dynamic_keymap_reset();
            break;
        }
        case id_custom_set_value:
        case id_custom_get_value:
        case id_custom_save: {
            via_custom_value_command(data, length);
            break;
        }
#ifdef VIA_EEPROM_ALLOW_RESET
        case id_eeprom_reset: {
            via_eeprom_set_valid(false);
            eeconfig_init_via();
            break;
        }
#endif
        case id_dynamic_keymap_macro_get_count: {
            command_data[0] = dynamic_keymap_macro_get_count();
            break;
        }
        case id_dynamic_keymap_macro_get_buffer_size: {
            uint16_t size = dynamic_keymap_macro_get_buffer_size();
            command_data[0] = size >> 8;
            command_data[1] = size & 0xFF;
            break;
        }
        case id_dynamic_keymap_macro_get_buffer: {
            uint16_t offset = (command_data[0] << 8) | command_data[1];
            uint16_t size = command_data[2]; // size <= 28
            dynamic_keymap_macro_get_buffer(offset, size, &command_data[3]);
            break;
        }
        case id_dynamic_keymap_macro_set_buffer: {
            uint16_t offset = (command_data[0] << 8) | command_data[1];
            uint16_t size = command_data[2]; // size <= 28
            dynamic_keymap_macro_set_buffer(offset, size, &command_data[3]);
            break;
        }
        case id_dynamic_keymap_macro_reset: {
#ifdef WDG_ENABLE
            wdg_refresh();
            wdg_disable();
#endif
            dynamic_keymap_macro_reset();
#ifdef WDG_ENABLE
            ewdg_reset_init(1000);
            wdg_refresh();
#endif
            break;
        }
        case id_dynamic_keymap_get_layer_count: {
            command_data[0] = dynamic_keymap_get_layer_count();
            break;
        }
        case id_dynamic_keymap_get_buffer: {
            uint16_t offset = (command_data[0] << 8) | command_data[1];
            uint16_t size = command_data[2]; // size <= 28
            dynamic_keymap_get_buffer(offset, size, &command_data[3]);
            break;
        }
        case id_dynamic_keymap_set_buffer: {
            uint16_t offset = (command_data[0] << 8) | command_data[1];
            uint16_t size = command_data[2]; // size <= 28
            dynamic_keymap_set_buffer(offset, size, &command_data[3]);
            break;
        }
        case id_dynamic_keymap_get_encoder: {
            uint16_t keycode = dynamic_keymap_get_encoder(command_data[0], command_data[1], command_data[2] != 0);
            command_data[3] = keycode >> 8;
            command_data[4] = keycode & 0xFF;
            break;
        }
        case id_dynamic_keymap_set_encoder: {
            dynamic_keymap_set_encoder(command_data[0], command_data[1], command_data[2] != 0,
                                       (command_data[3] << 8) | command_data[4]);
            break;
        }
        default: {
            // The command ID is not known
            // Return the unhandled state
            *command_id = id_unhandled;
            break;
        }
    }

    // Return the same buffer, optionally with values changed
    // (i.e. returning state to the host, or the unhandled state).
    interface_raw_send(data, length);
#endif
}

#if defined(BACKLIGHT_ENABLE)

void via_qmk_backlight_command(uint8_t *data, uint8_t length)
{
    // data = [ command_id, channel_id, value_id, value_data ]
    uint8_t *command_id = &(data[0]);
    uint8_t *value_id_and_data = &(data[2]);

    switch (*command_id) {
        case id_custom_set_value: {
            via_qmk_backlight_set_value(value_id_and_data);
            break;
        }
        case id_custom_get_value: {
            via_qmk_backlight_get_value(value_id_and_data);
            break;
        }
        case id_custom_save: {
            via_qmk_backlight_save();
            break;
        }
        default: {
            *command_id = id_unhandled;
            break;
        }
    }
}

#if BACKLIGHT_LEVELS == 0
#error BACKLIGHT_LEVELS == 0
#endif

void via_qmk_backlight_get_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    switch (*value_id) {
        case id_qmk_backlight_brightness: {
            // level / BACKLIGHT_LEVELS * 255
            value_data[0] = ((uint16_t)get_backlight_level() * UINT8_MAX) / BACKLIGHT_LEVELS;
            break;
        }
        case id_qmk_backlight_effect: {
#ifdef BACKLIGHT_BREATHING
            value_data[0] = is_backlight_breathing() ? 1 : 0;
#else
            value_data[0] = 0;
#endif
            break;
        }
    }
}

void via_qmk_backlight_set_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    switch (*value_id) {
        case id_qmk_backlight_brightness: {
            // level / 255 * BACKLIGHT_LEVELS
            backlight_level_noeeprom(((uint16_t)value_data[0] * BACKLIGHT_LEVELS) / UINT8_MAX);
            break;
        }
        case id_qmk_backlight_effect: {
#ifdef BACKLIGHT_BREATHING
            if (value_data[0] == 0) {
                backlight_disable_breathing();
            } else {
                backlight_enable_breathing();
            }
#endif
            break;
        }
    }
}

void via_qmk_backlight_save(void)
{
    eeconfig_update_backlight_current();
}

#endif // BACKLIGHT_ENABLE

#if defined(RGBLIGHT_ENABLE)
#ifndef RGBLIGHT_LIMIT_VAL
#define RGBLIGHT_LIMIT_VAL 255
#endif

void via_qmk_rgblight_command(uint8_t *data, uint8_t length)
{
    // data = [ command_id, channel_id, value_id, value_data ]
    uint8_t *command_id = &(data[0]);
    uint8_t *value_id_and_data = &(data[2]);

    switch (*command_id) {
        case id_custom_set_value: {
            via_qmk_rgblight_set_value(value_id_and_data);
            break;
        }
        case id_custom_get_value: {
            via_qmk_rgblight_get_value(value_id_and_data);
            break;
        }
        case id_custom_save: {
            via_qmk_rgblight_save();
            break;
        }
        default: {
            *command_id = id_unhandled;
            break;
        }
    }
}

void via_qmk_rgblight_get_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    switch (*value_id) {
        case id_qmk_rgblight_brightness: {
            value_data[0] = ((uint16_t)rgblight_get_val() * UINT8_MAX) / RGBLIGHT_LIMIT_VAL;
            break;
        }
        case id_qmk_rgblight_effect: {
            value_data[0] = rgblight_is_enabled() ? rgblight_get_mode() : 0;
            break;
        }
        case id_qmk_rgblight_effect_speed: {
            value_data[0] = rgblight_get_speed();
            break;
        }
        case id_qmk_rgblight_color: {
            value_data[0] = rgblight_get_hue();
            value_data[1] = rgblight_get_sat();
            break;
        }
    }
}

void via_qmk_rgblight_set_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    switch (*value_id) {
        case id_qmk_rgblight_brightness: {
            rgblight_sethsv_noeeprom(rgblight_get_hue(), rgblight_get_sat(),
                                     ((uint16_t)value_data[0] * RGBLIGHT_LIMIT_VAL) / UINT8_MAX);
            break;
        }
        case id_qmk_rgblight_effect: {
            if (value_data[0] == 0) {
                rgblight_disable_noeeprom();
            } else {
                rgblight_enable_noeeprom();
                rgblight_mode_noeeprom(value_data[0]);
            }
            break;
        }
        case id_qmk_rgblight_effect_speed: {
            rgblight_set_speed_noeeprom(value_data[0]);
            break;
        }
        case id_qmk_rgblight_color: {
            rgblight_sethsv_noeeprom(value_data[0], value_data[1], rgblight_get_val());
            break;
        }
    }
}

void via_qmk_rgblight_save(void)
{
    eeconfig_update_rgblight_current();
}

#endif // QMK_RGBLIGHT_ENABLE

#if !defined(RGB_MATRIX_MAXIMUM_BRIGHTNESS) || RGB_MATRIX_MAXIMUM_BRIGHTNESS > UINT8_MAX
#undef RGB_MATRIX_MAXIMUM_BRIGHTNESS
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS UINT8_MAX
#endif
static uint8_t rgb_matrix_value_id_mask;
void via_qmk_rgb_matrix_command(uint8_t *data, uint8_t length)
{
    (void)length;
    // data = [ command_id, channel_id, value_id, value_data ]
    uint8_t *command_id = &(data[0]);
    uint8_t *value_id_and_data = &(data[2]);

    switch (*command_id) {
        case id_custom_set_value: {
            via_qmk_rgb_matrix_set_value(value_id_and_data);
            break;
        }
        case id_custom_get_value: {
            via_qmk_rgb_matrix_get_value(value_id_and_data);
            break;
        }
        case id_custom_save: {
            via_qmk_rgb_matrix_save();
            break;
        }
        default: {
            *command_id = id_unhandled;
            break;
        }
    }
}

void via_qmk_rgb_matrix_get_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    switch (*value_id) {
        case id_qmk_rgb_matrix_brightness: {
            value_data[0] = ((uint16_t)rgb_matrix_get_val() * UINT8_MAX) / RGB_MATRIX_MAXIMUM_BRIGHTNESS;
            break;
        }
        case id_qmk_rgb_matrix_effect: {
            value_data[0] = rgb_matrix_is_enabled() ? rgb_matrix_get_mode() : 0;
            break;
        }
        case id_qmk_rgb_matrix_effect_speed: {
            value_data[0] = rgb_matrix_get_speed();
            break;
        }
        case id_qmk_rgb_matrix_color: {
            value_data[0] = rgb_matrix_get_hue();
            value_data[1] = rgb_matrix_get_sat();
            break;
        }
    }
}

/* The keyboard task owns the notification cache. The mixed effect renders on
 * another thread and temporarily changes HSV/speed for every region. Capture
 * user writes in custom modes and sample the other modes after rendering. */
static uint8_t rgb_desired[id_qmk_rgb_matrix_color + 1][2];
static uint8_t rgb_reported[id_qmk_rgb_matrix_color + 1][2];

void via_rgb_capture(uint8_t field)
{
    if (field < id_qmk_rgb_matrix_brightness || field > id_qmk_rgb_matrix_color) {
        return;
    }
    uint8_t value[3] = {field};
    via_qmk_rgb_matrix_get_value(value);
    memcpy(rgb_desired[field], &value[1], 2);
}

void via_rgb_notify_task(void)
{
    static uint32_t last_check;
    static bool initialized;
    if (initialized && timer_elapsed32(last_check) < 10) {
        return;
    }
    last_check = timer_read32();
    bool custom = false;
#ifdef KEYCHRON_RGB_ENABLE
    uint8_t mode = rgb_matrix_get_mode();
    custom = mode == RGB_MATRIX_CUSTOM_MIXED_RGB || mode == RGB_MATRIX_CUSTOM_PER_KEY_RGB;
#endif
    const uint8_t fields[] = {id_qmk_rgb_matrix_effect, id_qmk_rgb_matrix_color,
                              id_qmk_rgb_matrix_brightness, id_qmk_rgb_matrix_effect_speed};
    for (size_t i = 0; i < sizeof(fields); ++i) {
        uint8_t field = fields[i];
        if (!initialized || field == id_qmk_rgb_matrix_effect || (!custom && rgb_matrix_is_enabled())) {
            via_rgb_capture(field);
        }
        if (!initialized) {
            memcpy(rgb_reported[field], rgb_desired[field], 2);
        } else if (memcmp(rgb_reported[field], rgb_desired[field], 2) != 0) {
            uint8_t packet[HID_RAW_USAGE_IN_SIZE] = {id_custom_get_value, id_qmk_rgb_matrix_channel, field};
            memcpy(packet + 3, rgb_desired[field], 2);
            if (!interface_raw_try_notify(packet)) {
                return;
            }
            memcpy(rgb_reported[field], rgb_desired[field], 2);
        }
    }
    initialized = true;
}

void via_qmk_rgb_matrix_set_value(uint8_t *data)
{
    // data = [ value_id, value_data ]
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);
    if (*value_id < id_qmk_rgb_matrix_brightness || *value_id > id_qmk_rgb_matrix_color) {
        return;
    }
    rgb_matrix_value_id_mask |= 0x01U << *value_id;
    switch (*value_id) {
        case id_qmk_rgb_matrix_brightness: {
            rgb_matrix_sethsv_noeeprom(rgb_matrix_get_hue(), rgb_matrix_get_sat(),
                                       scale8(value_data[0], RGB_MATRIX_MAXIMUM_BRIGHTNESS));
            break;
        }
        case id_qmk_rgb_matrix_effect: {
            if (value_data[0] == 0) {
                rgb_matrix_disable_noeeprom();
            } else {
                rgb_matrix_enable_noeeprom();
                rgb_matrix_mode_noeeprom(value_data[0]);
            }
            break;
        }
        case id_qmk_rgb_matrix_effect_speed: {
            rgb_matrix_set_speed_noeeprom(value_data[0]);
            break;
        }
        case id_qmk_rgb_matrix_color: {
            rgb_matrix_sethsv_noeeprom(value_data[0], value_data[1], rgb_matrix_get_val());
            break;
        }
    }
    via_rgb_capture(*value_id);
    // The VIA reply acknowledges this field. Keep unrelated local changes pending.
    memcpy(rgb_reported[*value_id], rgb_desired[*value_id], sizeof(rgb_reported[*value_id]));
}

void via_qmk_rgb_matrix_save(void)
{
    if (rgb_matrix_value_id_mask & (0x01U << id_qmk_rgb_matrix_brightness)) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, hsv.v);
        eeprom_write_byte(addr, rgb_matrix_config.hsv.v);
    }

    if (rgb_matrix_value_id_mask & (0x01U << id_qmk_rgb_matrix_effect)) {
        uint8_t mode = (rgb_matrix_config.mode << 2) | rgb_matrix_config.enable;
        eeprom_write_byte((uint8_t *)EECONFIG_RGB_MATRIX, mode);
    }

    if (rgb_matrix_value_id_mask & (0x01U << id_qmk_rgb_matrix_color)) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, hsv.h);
        eeprom_write_byte(addr, rgb_matrix_config.hsv.h);
        addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, hsv.s);
        eeprom_write_byte(addr, rgb_matrix_config.hsv.s);
    }

    if (rgb_matrix_value_id_mask & (0x01U << id_qmk_rgb_matrix_effect_speed)) {
        uint8_t *addr = (uint8_t *)EECONFIG_RGB_MATRIX + field_offset(rgb_config_t, speed);
        eeprom_write_byte(addr, rgb_matrix_config.speed);
    }

    rgb_matrix_value_id_mask = 0;
}

//extern audio_config_t audio_config;

//void via_qmk_audio_command(uint8_t *data, uint8_t length)
//{
//    (void)length;
//    // data = [ command_id, channel_id, value_id, value_data ]
//    uint8_t *command_id = &(data[0]);
//    uint8_t *value_id_and_data = &(data[2]);

//    switch (*command_id)
//    {
//    case id_custom_set_value:
//    {
//        via_qmk_audio_set_value(value_id_and_data);
//        break;
//    }
//    case id_custom_get_value:
//    {
//        via_qmk_audio_get_value(value_id_and_data);
//        break;
//    }
//    case id_custom_save:
//    {
//        via_qmk_audio_save();
//        break;
//    }
//    default:
//    {
//        *command_id = id_unhandled;
//        break;
//    }
//    }
//}

//void via_qmk_audio_get_value(uint8_t *data)
//{
//    // data = [ value_id, value_data ]
//    uint8_t *value_id = &(data[0]);
//    uint8_t *value_data = &(data[1]);
//    switch (*value_id)
//    {
//    case id_qmk_audio_enable:
//    {
//        value_data[0] = audio_config.enable ? 1 : 0;
//        break;
//    }
//    case id_qmk_audio_clicky_enable:
//    {
//        value_data[0] = audio_config.clicky_enable ? 1 : 0;
//        break;
//    }
//    }
//}

//void via_qmk_audio_set_value(uint8_t *data)
//{
//    // data = [ value_id, value_data ]
//    uint8_t *value_id = &(data[0]);
//    uint8_t *value_data = &(data[1]);
//    switch (*value_id)
//    {
//    case id_qmk_audio_enable:
//    {
//        audio_config.enable = value_data[0] ? 1 : 0;
//        break;
//    }
//    case id_qmk_audio_clicky_enable:
//    {
//        audio_config.clicky_enable = value_data[0] ? 1 : 0;
//        break;
//    }
//    }
//}

//void via_qmk_audio_save(void)
//{
//    eeconfig_update_audio(audio_config.raw);
//}
