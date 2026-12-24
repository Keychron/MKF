/* Copyright 2021 @ Keychron (https://www.keychron.com)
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

#include "via.h"
#include "keychron_task.h"
#include "SideLed_common.h"
#include "keychron_common.h"
#include "keychron_raw_hid.h"
#include "usbd_core.h"

#ifdef ANANLOG_MATRIX
#include "analog_matrix.h"
#endif
#include "config.h"
#include "timer.h"
#include "action_layer.h"
#include "keycode.h"
#include "matrix.h"
#include "keycode_config.h"
#include "rgb_matrix.h"
#include "analog_matrix.h"
#include "raw_config.h"
#ifdef WDG_ENABLE
#include "wdg_driver.h"
#endif
#ifndef RAW_EPSIZE
#define RAW_EPSIZE HID_RAW_USAGE_OUT_SIZE
#endif

/* Keep factory test protocol backward-compatible with legacy 32-byte tools.
 * OpenRGB and other raw HID channels can still use 64-byte endpoints. */
#ifndef FACTORY_TEST_EPSIZE
#define FACTORY_TEST_EPSIZE 32
#endif

#ifndef BL_CYCLE_KEY
#define BL_CYCLE_KEY KC_RIGHT
#endif

#ifndef BL_TRIG_KEY
#define BL_TRIG_KEY KC_END
#endif


#ifdef ANANLOG_MATRIX
#ifndef J_KEY_ROW
#define J_KEY_ROW   3
#endif

#ifndef J_KEY_COL
#define J_KEY_COL   7
#endif

#ifndef Z_KEY_ROW
#define Z_KEY_ROW   4
#endif

#ifndef Z_KEY_COL
#define Z_KEY_COL   2
#endif
#endif
#define KEY_MASK(r, c)  (virtual_matrix[r] & (1 << c))

enum {
    BACKLIGHT_TEST_OFF = 0,
    BACKLIGHT_TEST_WHITE,
    BACKLIGHT_TEST_RED,
    BACKLIGHT_TEST_GREEN,
    BACKLIGHT_TEST_BLUE,
    BACKLIGHT_TEST_MAX,
};

enum {
#ifdef KEY_PRESS_FN
    KEY_PRESS_FN = 0x01 << 0,
#endif
    KEY_PRESS_J = 0x01 << 1,
    KEY_PRESS_Z = 0x01 << 2,
    KEY_PRESS_BL_KEY1 = 0x01 << 3,
    KEY_PRESS_BL_KEY2 = 0x01 << 4,
    KEY_PRESS_FACTORY_RESET = KEY_PRESS_FN | KEY_PRESS_J | KEY_PRESS_Z,
    KEY_PRESS_BACKLIGTH_TEST = KEY_PRESS_FN | KEY_PRESS_BL_KEY1 | KEY_PRESS_BL_KEY2,
};

enum {
    FACTORY_TEST_CMD_BACKLIGHT = 0x01,
    FACTORY_TEST_CMD_OS_SWITCH,
    FACTORY_TEST_CMD_JUMP_TO_BL,
    FACTORY_TEST_CMD_INT_PIN,
    FACTORY_TEST_CMD_GET_TRANSPORT,
    FACTORY_TEST_CMD_CHARGING_ADC,
    FACTORY_TEST_CMD_RADIO_CARRIER,
    FACTORY_TEST_CMD_GET_BUILD_TIME,
    FACTORY_TEST_CMD_GET_DEVICE_ID
};

enum {
    OS_SWITCH = 0x01,
};

extern void rgb_thread_run_allowed_set(bool allowed);
extern keymap_config_t keymap_config;

static uint32_t factory_reset_timer = 0;
static uint8_t factory_reset_state = 0;
static uint8_t backlight_test_mode = BACKLIGHT_TEST_OFF;

static uint32_t factory_reset_ind_timer = 0;
static uint8_t factory_reset_ind_state = 0;
static bool report_os_sw_state = false;
static bool keys_released = true;

static bool rgb_flash_flg = false;
static bool factory_mode_active = false;
bool rgb_flash_flg_get(void)
{
    return rgb_flash_flg;
}

uint8_t factory_test_backlight_mode_get(void)
{
    return backlight_test_mode;
}

void rgb_flash_flg_set(bool val)
{
    rgb_flash_flg = val;
}
bool factory_mode_get(void)
{
    return factory_mode_active;
}

void factory_mode_set(bool val)
{
    factory_mode_active = val;
}
void factory_timer_start(void)
{
    factory_reset_timer = timer_read32();
}
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
void factory_reset_notify(void)
{
    uint8_t buf[RAW_EPSIZE] = {0};

    buf[0] = KC_MISC_CMD_GROUP;
    buf[1] = FACTORY_RESET;

    interface_raw_send(buf, RAW_EPSIZE);
}
#endif
static inline void factory_timer_check(void)
{
    if (timer_elapsed32(factory_reset_timer) > 3000) {
        factory_reset_timer = 0;

        if ((factory_reset_state == KEY_PRESS_FACTORY_RESET) && (COUNT_PRESSED_KEYS() < 4)) {
#ifdef WDG_ENABLE
            /* Extend watchdog timeout to 1500ms during factory reset (eeconfig_init/flash erase may take long) */
            ewdg_reset_init(2000);
            wdg_refresh();
#endif
            factory_reset_ind_timer = timer_read32();
            factory_reset_ind_state++;
            keys_released = false;
            rgb_flash_flg_set(true);
            factory_mode_set(true);
            layer_clear();
            action_clr_all_keys();
            extern uint8_t prof_combo;
            prof_combo = 0; // Clear the profile combo flag.
            extern uint8_t rate_combo;
            rate_combo = 0;
//            clear_keyboard(); // Avoid key being pressed after NKRO state changed
#ifdef KC_OSSW_ENABLE
            layer_state_t default_layer_tmp = DEFAULT_BASE_LAYER_STATE;
#else
            layer_state_t default_layer_tmp = default_layer_state;
#endif
#ifdef HSUSB_8K_ENABLE
            extern void report_rate_reset(void);
            report_rate_reset();
#endif

#ifdef ANANLOG_MATRIX
            eeconfig_disable();

            extern void clear_matrix_row(void);
            clear_matrix_row();
#ifdef XINPUT_ENABLE
            extern void xinput_factory_reset(void);
            xinput_factory_reset();
#endif

#ifdef JOYSTICK_ENABLE
            extern void joystick_factory_reset(void);
            joystick_factory_reset();
#endif
            analog_matrix_factory_reset();
#endif
            if (!eeconfig_is_enabled())
                eeconfig_init();

            keymap_config.raw = eeconfig_read_keymap();
            default_layer_set(default_layer_tmp);
#ifdef LED_MATRIX_ENABLE
            if (!led_matrix_is_enabled())
                led_matrix_enable();
            led_matrix_init();
#endif
#ifdef RGB_MATRIX_ENABLE
            if (!rgb_matrix_is_enabled())
                rgb_matrix_enable();
            rgb_matrix_init();
#endif
#ifdef SIDE_LED_VDD
            extern void eeconfig_update_side_rgb_matrix_default(void);
            eeconfig_update_side_rgb_matrix_default();
//    side_rgb_matrix_config_temp_get();
#endif
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
            factory_reset_notify();
#endif
#ifdef WDG_ENABLE
            /* Restore watchdog timeout to 1000ms after factory reset completes */
            ewdg_reset_init(1000);
            wdg_refresh();
#endif
        } else if ((factory_reset_state == KEY_PRESS_BACKLIGTH_TEST) && (COUNT_PRESSED_KEYS() < 4)) {
#ifdef LED_MATRIX_ENABLE
            if (!led_matrix_is_enabled())
                led_matrix_enable();
#endif
#ifdef RGB_MATRIX_ENABLE
            if (!rgb_matrix_is_enabled())
                rgb_matrix_enable();
#endif
            backlight_test_mode = BACKLIGHT_TEST_WHITE;
            rgb_flash_flg_set(true);
            factory_mode_set(true);
        }
        factory_reset_state = 0;
    }
}

static inline void factory_reset_ind_timer_check(void)
{
    if (factory_reset_ind_timer && timer_elapsed32(factory_reset_ind_timer) > 250) {
        if (factory_reset_ind_state++ > 6) {
            factory_reset_ind_timer = factory_reset_ind_state = 0;
            rgb_flash_flg_set(false);
            factory_mode_set(false);
        } else {
            factory_reset_ind_timer = timer_read32();
        }
    }
}

bool process_record_factory_test(uint16_t keycode, keyrecord_t *record)
{
    switch (keycode) {
#if defined(FN_KEY_1) || defined(FN_KEY_2)
#if defined(FN_KEY_1)
        case FN_KEY_1: /* fall through */
#endif
#if defined(FN_KEY_2)
        case FN_KEY_2:
#endif
#if defined(FN_KEY_3)
        case FN_KEY_3:
#endif
            if (record->event.pressed) {
                factory_reset_state |= KEY_PRESS_FN;
            } else {
                factory_reset_state &= ~KEY_PRESS_FN;
                factory_reset_timer = 0;
            }
            break;
#endif
        case KC_J:
            if (record->event.pressed) {
                factory_reset_state |= KEY_PRESS_J;
                if (factory_reset_state == 0x07)
                    factory_timer_start();
                // if (factory_reset_state & KEY_PRESS_FN) return false;
            } else {
                factory_reset_state &= ~KEY_PRESS_J;
                factory_reset_timer = 0;
            }
            break;
        case KC_Z:
#if defined(FN_Z_KEY)
        case FN_Z_KEY:
#endif
            if (record->event.pressed) {
                factory_reset_state |= KEY_PRESS_Z;
                if (factory_reset_state == 0x07)
                    factory_timer_start();
                // if ((factory_reset_state & KEY_PRESS_FN) && keycode == KC_Z) return false;
            } else {
                factory_reset_state &= ~KEY_PRESS_Z;
                factory_reset_timer = 0;
                /* Avoid changing backlight effect on key released if FN_Z_KEY is mode*/

                if (!keys_released && keycode >= SK_BACKLIGHT_ON && keycode <= RGB_MODE_TWINKLE) {
                    keys_released = true;
                    return false;
                }
            }
            break;
#if defined(BL_CYCLE_KEY) || defined(BL_CYCLE_KEY_2)
#if defined(BL_CYCLE_KEY)
        case BL_CYCLE_KEY:
#endif
#if defined(FN_BL_CYCLE_KEY)
        case FN_BL_CYCLE_KEY:
#endif
            if (record->event.pressed) {
                if (backlight_test_mode) {
                    if (++backlight_test_mode >= BACKLIGHT_TEST_MAX) {
                        backlight_test_mode = BACKLIGHT_TEST_WHITE;
                    }
                } else {
                    factory_reset_state |= KEY_PRESS_BL_KEY1;
                    if (factory_reset_state == 0x19) {
                        factory_timer_start();
                    }
                }
            } else {
                factory_reset_state &= ~KEY_PRESS_BL_KEY1;
                factory_reset_timer = 0;
            }
            break;
#endif
#if defined(BL_TRIG_KEY) || defined(BL_TRIG_KEY_2)
#if defined(BL_TRIG_KEY)
        case BL_TRIG_KEY:
#endif
#if defined(FN_BL_TRIG_KEY)
        case FN_BL_TRIG_KEY:
#endif
            if (record->event.pressed) {
                if (backlight_test_mode) {
#ifdef FACTORY_TEST_EXIT_REQUIRES_FN
                    bool fn_layer_active = layer_state_is(WIN_FN);
#ifndef KB_WIN_ONLY
                    fn_layer_active |= layer_state_is(MAC_FN);
#endif
                    if (!fn_layer_active) {
                        break;
                    }
#endif
                    backlight_test_mode = BACKLIGHT_TEST_OFF;
                    rgb_flash_flg_set(false);
                    rgb_matrix_enable_noeeprom();
                } else {
                    factory_reset_state |= KEY_PRESS_BL_KEY2;
                    if (factory_reset_state == 0x19) {
                        factory_timer_start();
                    }
                }
            } else {
                factory_reset_state &= ~KEY_PRESS_BL_KEY2;
                factory_reset_timer = 0;
            }
            break;
#endif
    }

    return true;
}

#ifdef ANANLOG_MATRIX
void factory_reset_check(void)
{
    extern matrix_row_t virtual_matrix[MATRIX_ROWS];

    if (factory_reset_state & KEY_PRESS_FN) {
        if ((factory_reset_state & KEY_PRESS_J) == 0 && KEY_MASK(J_KEY_ROW, J_KEY_COL)) {
            factory_reset_state |= KEY_PRESS_J;
        } else if ((factory_reset_state & KEY_PRESS_J) && KEY_MASK(J_KEY_ROW, J_KEY_COL) == 0) {
            factory_reset_state &= ~KEY_PRESS_J;
            factory_reset_timer = 0;
        }

        if ((factory_reset_state & KEY_PRESS_Z) == 0 && KEY_MASK(Z_KEY_ROW, Z_KEY_COL)) {
            factory_reset_state |= KEY_PRESS_Z;
        } else if ((factory_reset_state & KEY_PRESS_Z) && KEY_MASK(Z_KEY_ROW, Z_KEY_COL) == 0) {
            factory_reset_state &= ~KEY_PRESS_Z;
            factory_reset_timer = 0;
        }

        if (factory_reset_state == KEY_PRESS_FACTORY_RESET && factory_reset_timer == 0)
            factory_timer_start();
    }
}
#endif

#ifdef LED_MATRIX_ENABLE
bool factory_test_indicator(void)
{
    if (factory_reset_ind_state) {
        led_matrix_set_value_all(factory_reset_ind_state % 2 ? 0 : 255);
        return false;
    }

    return true;
}
#endif

#ifdef RGB_MATRIX_ENABLE
bool factory_test_indicator(void)
{
    if (factory_reset_ind_state) {
        backlight_test_mode = BACKLIGHT_TEST_OFF;
        rgb_matrix_set_color_all(factory_reset_ind_state % 2 ? 0 : 255, 0, 0);
        return false;
    } else if (backlight_test_mode) {
        switch (backlight_test_mode) {
            case BACKLIGHT_TEST_WHITE:
                rgb_matrix_set_color_all(255, 255, 255);
                break;
            case BACKLIGHT_TEST_RED:
                rgb_matrix_set_color_all(255, 0, 0);
                break;
            case BACKLIGHT_TEST_GREEN:
                rgb_matrix_set_color_all(0, 255, 0);
                break;
            case BACKLIGHT_TEST_BLUE:
                rgb_matrix_set_color_all(0, 0, 255);
                break;
        }
        return false;
    }

    return true;
}
#endif

bool factory_reset_indicating(void)
{
    return factory_reset_ind_timer;
}

bool factory_test_task(void)
{
    if (factory_reset_timer)
        factory_timer_check();
    if (factory_reset_ind_timer)
        factory_reset_ind_timer_check();
#ifdef ANANLOG_MATRIX
    factory_reset_check();
#endif
    return true;
}

void factory_test_send(uint8_t *payload, uint8_t length)
{
#ifdef FACTORY_TEST_SEND_ENABLE
    uint16_t checksum = 0;
    uint8_t data[FACTORY_TEST_EPSIZE] = {0};

    uint8_t i = 0;
    data[i++] = 0xAB;

    /* Reserve 2 bytes for checksum at tail. */
    if (length > (FACTORY_TEST_EPSIZE - 3)) {
        length = FACTORY_TEST_EPSIZE - 3;
    }
    memcpy(&data[i], payload, length);
    i += length;

    for (uint8_t i = 1; i < FACTORY_TEST_EPSIZE - 3; i++)
        checksum += data[i];
    data[FACTORY_TEST_EPSIZE - 2] = checksum & 0xFF;
    data[FACTORY_TEST_EPSIZE - 1] = (checksum >> 8) & 0xFF;

    interface_raw_send(data, FACTORY_TEST_EPSIZE);
#endif
}

#include "hardware_id.h"

void factory_test_rx(uint8_t *data, uint8_t length)
{
    (void)length;
    if (length < FACTORY_TEST_EPSIZE) {
        return;
    }
    if (data[0] == 0xAB) {
        uint16_t checksum = 0;

        for (uint8_t i = 1; i < FACTORY_TEST_EPSIZE - 3; i++) {
            checksum += data[i];
        }
        /* Verify checksum */
        if ((checksum & 0xFF) != data[FACTORY_TEST_EPSIZE - 2] || checksum >> 8 != data[FACTORY_TEST_EPSIZE - 1])
            return;
        uint8_t payload[32];
        uint8_t len = 0;

        switch (data[1]) {
            case FACTORY_TEST_CMD_BACKLIGHT:
                backlight_test_mode = data[2];
                factory_reset_timer = 0;
                break;
            case FACTORY_TEST_CMD_OS_SWITCH:
                report_os_sw_state = data[2];
                if (report_os_sw_state) {
                    // dip_switch_read(true);
                }
                break;
            case FACTORY_TEST_CMD_JUMP_TO_BL:
                // if (memcmp(&data[2], "JumpToBootloader", strlen("JumpToBootloader")) == 0) bootloader_jump();
                break;
            case FACTORY_TEST_CMD_GET_BUILD_TIME: {
                payload[len++] = FACTORY_TEST_CMD_GET_BUILD_TIME;
                payload[len++] = 'v';
                if ((DEVICE_VER & 0xF000) != 0)
                    itoa((DEVICE_VER >> 12), (char *)&payload[len++], 16);
                itoa((DEVICE_VER >> 8) & 0xF, (char *)&payload[len++], 16);
                payload[len++] = '.';
                itoa((DEVICE_VER >> 4) & 0xF, (char *)&payload[len++], 16);
                payload[len++] = '.';
                itoa((DEVICE_VER >> 4) & 0xF, (char *)&payload[len++], 16);
                payload[len++] = ' ';
                memcpy(&payload[len], QMK_BUILDDATE, strlen(QMK_BUILDDATE) + 1);
                len += strlen(QMK_BUILDDATE) + 1;
                factory_test_send(payload, len);
            } break;
            case FACTORY_TEST_CMD_GET_DEVICE_ID: {
                hardware_id_t id = get_hardware_id();
                payload[len++] = FACTORY_TEST_CMD_GET_DEVICE_ID;
                payload[len++] = id.length;
                memcpy(&payload[len], id.data, id.length);
                len += id.length;
                factory_test_send(payload, len);
                break;
            }
        }
    }
}

bool dip_switch_update_user(uint8_t index, bool active)
{
    if (report_os_sw_state) {
#ifdef INVERT_OS_SWITCH_STATE
        active = !active;
#endif
        uint8_t payload[3] = {FACTORY_TEST_CMD_OS_SWITCH, OS_SWITCH, active};
        factory_test_send(payload, 3);
    }

    return true;
}
