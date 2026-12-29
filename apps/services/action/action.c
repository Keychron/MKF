/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "action"

#include "main.h"
#include "log.h"
#include "timer.h"
#include "action.h"
#include "bitwise.h"
#include "interface.h"
#include "dynamic_keymap.h"
#include "action_layer.h"
#include "process_rgb.h"
#include "process_space_cadet.h"
#include "via.h"
#include "action_code.h"
#include "keycode_config.h"
#include "process_space_cadet.h"
#include "process_tri_layer.h"
#include "user_hooks.h"
#include "process_grave_esc.h"
#include "hpm_romapi.h"
#include "rgb_matrix.h"

extern void usb_report_keyboard_send(report_keyboard_t *report);
static uint8_t real_mods = 0;
static uint8_t weak_mods = 0;
#ifdef APDAPTIVE_NKRO_ENABLE
uint8_t kb_report_changed;
uint8_t kb_keys_count = 0;
uint8_t nkro_bit_count = 0;
report_nkro_t *nkro_report = &(report_nkro_t){.report_id = REPORT_ID_NKRO};
#endif
report_keyboard_t *keyboard_report = &(report_keyboard_t){.report_id = REPORT_ID_KEYBOARD};
report_extra_t *system_report = &(report_extra_t){};
report_extra_t *consumer_report = &(report_extra_t){};

__attribute__((weak)) bool pre_process_record_kb(uint16_t keycode, keyrecord_t *record)
{
    return true;
}
__attribute__((weak)) bool pre_process_record_user(uint16_t keycode, keyrecord_t *record)
{
    return true;
}

uint8_t tap_count;
uint16_t tap_timer;

static struct {
    int8_t x;
    int8_t y;
    int8_t h;
    int8_t v;
    uint8_t buttons;
} g_mouse_hold = {0};

#define MOUSE_MOVE_INTERVAL_MS   16   /* About 62 Hz, similar to the QMK mouse key default. */
#define MOUSE_MOVE_DELTA         4          /* Pointer displacement per report. */
#define MOUSE_WHEEL_INTERVAL_MS  100 /* ~10 Hz */
#define MOUSE_WHEEL_DELTA        1         /* Wheel increment per report. */

#define TAPPING_TERM 200
#define TAPPING_TOGGLE 5

static uint8_t s_mouse_last_buttons = 0;
static uint32_t s_mouse_move_ts = 0;
static uint32_t s_mouse_wheel_ts = 0;

static void action_mouse_send_now(void)
{
    report_mouse_t mouse_report = (report_mouse_t){0};
    mouse_report.report_id = 0;
    mouse_report.x = g_mouse_hold.x;
    mouse_report.y = g_mouse_hold.y;
    mouse_report.h = g_mouse_hold.h;
    mouse_report.v = g_mouse_hold.v;
    mouse_report.buttons = g_mouse_hold.buttons;
    interface_mouse_send(&mouse_report);
    s_mouse_last_buttons = g_mouse_hold.buttons;
    uint32_t now = timer_read32();
    s_mouse_move_ts = now;
    s_mouse_wheel_ts = now;
}

void action_mouse_task(void)
{
    bool has_move = (g_mouse_hold.x || g_mouse_hold.y);
    bool has_wheel = (g_mouse_hold.h || g_mouse_hold.v);
    bool btn_change = (g_mouse_hold.buttons != s_mouse_last_buttons);

    if (!has_move && !has_wheel && !btn_change) {
        return;
    }

    /* Send button changes immediately. */
    if (btn_change) {
        action_mouse_send_now();
        s_mouse_move_ts = timer_read32();
        s_mouse_wheel_ts = s_mouse_move_ts;
        return;
    }

    uint32_t now = timer_read32();
    bool do_send = false;

    if (has_move && timer_elapsed32(s_mouse_move_ts) >= MOUSE_MOVE_INTERVAL_MS) {
        s_mouse_move_ts = now;
        do_send = true;
    }
    if (has_wheel && timer_elapsed32(s_mouse_wheel_ts) >= MOUSE_WHEEL_INTERVAL_MS) {
        s_mouse_wheel_ts = now;
        do_send = true;
    }

    if (do_send) {
        action_mouse_send_now();
    }
}

void action_add_key(uint8_t key)
{
    report_add_key(keyboard_report, key);
}

void action_del_key(uint8_t key)
{
    report_del_key(keyboard_report, key);
}

void action_clr_keys(void)
{
    report_clr_key(keyboard_report);
}

void action_send_system_report(uint16_t usage)
{
    system_report->usage = usage;
    interface_system_send(system_report);
}

void action_send_consumer_report(uint16_t usage)
{
    consumer_report->usage = usage;
    interface_consumer_send(consumer_report);
}

uint8_t action_get_mods(void)
{
    return real_mods;
}

#ifdef APDAPTIVE_NKRO_ENABLE
void send_6kro_report(void)
{
    keyboard_report->mods = mod_report_config(real_mods | weak_mods);
#ifdef PROTOCOL_VUSB
    usb_report_keyboard_send(keyboard_report);
#else
    static report_keyboard_t last_report;

    /* Only send the report if there are changes to propagate to the host. */
    if (memcmp(keyboard_report, &last_report, sizeof(report_keyboard_t)) != 0) {
        memcpy(&last_report, keyboard_report, sizeof(report_keyboard_t));
        usb_report_keyboard_send(keyboard_report);
    }
#ifdef APDAPTIVE_NKRO_ENABLE
    kb_report_changed &= ~KB_RPT_STD;
#endif
#endif
}

#ifdef NKRO_ENABLE

void send_nkro_report(void)
{
#ifndef APDAPTIVE_NKRO_ENABLE
    nkro_report->mods = mod_report_config(real_mods | weak_mods);
#endif
    static report_nkro_t last_report;

    /* Only send the report if there are changes to propagate to the host. */
    if (memcmp(nkro_report, &last_report, sizeof(report_nkro_t)) != 0) {
        memcpy(&last_report, nkro_report, sizeof(report_nkro_t));
        usb_report_keyboard_send((report_keyboard_t *)nkro_report);
    }
#ifdef APDAPTIVE_NKRO_ENABLE
    kb_report_changed &= ~KB_RPT_NKRO;
#endif
}
#endif

/** \brief Send keyboard report
 *
 * FIXME: needs doc
 */
void action_send_keyboard_report(void)
{
#ifdef NKRO_ENABLE
#ifdef APDAPTIVE_NKRO_ENABLE
    if (kb_report_changed & KB_RPT_STD)
        send_6kro_report();
    if (interface_get_protocol() && (kb_report_changed & KB_RPT_NKRO)) {
        send_nkro_report();
    }
#else
    if (interface_get_protocol() && keymap_config.nkro) {
        send_nkro_report();
    } else {
        send_6kro_report();
    }
#endif
#else
    send_6kro_report();
#endif
}
#else
void action_send_keyboard_report(void)
{
    static report_keyboard_t last_report;

    keyboard_report->mods = mod_report_config(real_mods | weak_mods);

    /* Only send the report if there are changes to propagate to the host. */
    if (memcmp(keyboard_report, &last_report, sizeof(report_keyboard_t)) != 0) {
        memcpy(&last_report, keyboard_report, sizeof(report_keyboard_t));
        interface_keyboard_send(keyboard_report);
    }
}
#endif
void action_add_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if ((real_mods & mods) != mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    real_mods |= mods;
}

void action_del_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (real_mods & mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    real_mods &= ~mods;
}

void action_set_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (real_mods != mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    real_mods = mods;
}

void action_clr_mods(void)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (real_mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    real_mods = 0;
}

uint8_t action_get_weak_mods(void)
{
    return weak_mods;
}

void action_add_weak_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if ((weak_mods & mods) != mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    weak_mods |= mods;
}

void action_del_weak_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (weak_mods & mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    weak_mods &= ~mods;
}

void action_set_weak_mods(uint8_t mods)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (weak_mods != mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    weak_mods = mods;
}

void action_clr_weak_mods(void)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    if (weak_mods)
        kb_report_changed |= KB_RPT_STD;
#endif
    weak_mods = 0;
}

uint8_t action_has_anymod(void)
{

    return bitpop(real_mods);
}

void register_code(uint8_t code)
{
    if (code == KC_NO) {
        return;
    } else if (IS_MOUSEKEY(code)) {
        /* Store held movement and button state. Send button and wheel reports immediately
         * because a delayed send-string macro can block the periodic mouse task. */
        switch (code) {
            case KC_MS_UP:
                g_mouse_hold.y = -MOUSE_MOVE_DELTA;
                break;
            case KC_MS_DOWN:
                g_mouse_hold.y = MOUSE_MOVE_DELTA;
                break;
            case KC_MS_LEFT:
                g_mouse_hold.x = -MOUSE_MOVE_DELTA;
                break;
            case KC_MS_RIGHT:
                g_mouse_hold.x = MOUSE_MOVE_DELTA;
                break;
            case KC_MS_WH_UP:
                g_mouse_hold.v = MOUSE_WHEEL_DELTA;
                break;
            case KC_MS_WH_DOWN:
                g_mouse_hold.v = -MOUSE_WHEEL_DELTA;
                break;
            case KC_MS_WH_LEFT:
                g_mouse_hold.h = -MOUSE_WHEEL_DELTA;
                break;
            case KC_MS_WH_RIGHT:
                g_mouse_hold.h = MOUSE_WHEEL_DELTA;
                break;
            case KC_MS_BTN1:
                g_mouse_hold.buttons |= 0x01;
                break;
            case KC_MS_BTN2:
                g_mouse_hold.buttons |= 0x02;
                break;
            case KC_MS_BTN3:
                g_mouse_hold.buttons |= 0x04;
                break;
            case KC_MS_BTN4:
                g_mouse_hold.buttons |= 0x08;
                break;
            case KC_MS_BTN5:
                g_mouse_hold.buttons |= 0x10;
                break;
            default:
                break;
        }
        action_mouse_send_now();
    } else if (IS_BASIC_KEYCODE(code)) {
        // Force a new key press if the key is already pressed
        // without this, keys with the same keycode, but different
        // modifiers will be reported incorrectly, see issue #1708
        if (report_is_key_pressed(keyboard_report, code)) {
            action_del_key(code);
            action_send_keyboard_report();
        }
        action_add_key(code);
        action_send_keyboard_report();
    } else if (IS_MODIFIER_KEYCODE(code)) {
        action_add_mods(MOD_BIT(code));
        action_send_keyboard_report();
    } else if (IS_SYSTEM_KEYCODE(code)) {
        action_send_system_report(KEYCODE2SYSTEM(code));
    } else if (IS_CONSUMER_KEYCODE(code) || IS_CONSUMER_RESERVED_KEYCODE(code)) {
        action_send_consumer_report(KEYCODE2CONSUMER(code));
    }
}

void unregister_code(uint8_t code)
{
    if (code == KC_NO) {
        return;
    } else if (IS_MOUSEKEY(code)) {
        /* Clear the held state and send the release report immediately. */
        switch (code) {
            case KC_MS_UP:
            case KC_MS_DOWN:
                g_mouse_hold.y = 0;
                break;
            case KC_MS_LEFT:
            case KC_MS_RIGHT:
                g_mouse_hold.x = 0;
                break;
            case KC_MS_WH_UP:
            case KC_MS_WH_DOWN:
                g_mouse_hold.v = 0;
                break;
            case KC_MS_WH_LEFT:
            case KC_MS_WH_RIGHT:
                g_mouse_hold.h = 0;
                break;
            case KC_MS_BTN1:
                g_mouse_hold.buttons &= ~0x01;
                break;
            case KC_MS_BTN2:
                g_mouse_hold.buttons &= ~0x02;
                break;
            case KC_MS_BTN3:
                g_mouse_hold.buttons &= ~0x04;
                break;
            case KC_MS_BTN4:
                g_mouse_hold.buttons &= ~0x08;
                break;
            case KC_MS_BTN5:
                g_mouse_hold.buttons &= ~0x10;
                break;
            default:
                break;
        }
        action_mouse_send_now();
    } else if (IS_BASIC_KEYCODE(code)) {
        action_del_key(code);
        action_send_keyboard_report();
    } else if (IS_MODIFIER_KEYCODE(code)) {
        action_del_mods(MOD_BIT(code));
        action_send_keyboard_report();
    } else if (IS_SYSTEM_KEYCODE(code)) {
        action_send_system_report(0);
    } else if (IS_CONSUMER_KEYCODE(code) || IS_CONSUMER_RESERVED_KEYCODE(code)) {
        action_send_consumer_report(0);
    }
}

void tap_code_delay(uint8_t code, uint16_t delay)
{
    register_code(code);
    for (uint16_t i = delay; i > 0; i--) {
        wait_ms(1);
    }
    unregister_code(code);
}

void tap_code(uint8_t code)
{
    tap_code_delay(code, code == KC_CAPS_LOCK ? TAP_HOLD_CAPS_DELAY : TAP_CODE_DELAY);
}

#include "factory_test.h"

static bool process_bootloader(uint16_t keycode, keyrecord_t *record)
{
    if (keycode != SK_BOOTLOADER) {
        return true;
    }
    if (record->event.pressed) {
        action_clr_all_keys();
        /* Let the host receive the key release before USB disconnects. */
        wait_ms(100);
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
        rgb_matrix_driver_shutdown();
#endif
        /* The application is linked at the XPI0 start, so use the ROM ISP bootloader. */
        api_boot_arg_t boot_arg = {
            .index = 0, .peripheral = API_BOOT_PERIPH_AUTO, .src = API_BOOT_SRC_ISP, .tag = API_BOOT_TAG};
        ROM_API_TABLE_ROOT->run_bootloader(&boot_arg);
    }
    return false;
}

extern bool process_joystick(uint16_t keycode, keyrecord_t *record);
void action_exec(keyevent_t event)
{
    if (event.pressed) {
        action_clr_weak_mods();
    }

    keyrecord_t record = {.event = event};

    if (IS_KEYEVENT(event) ||
        (IS_ENCODEREVENT(event) && (event.key.row == KEYLOC_ENCODER_CW || event.key.row == KEYLOC_ENCODER_CCW))) {

        uint16_t code = store_or_get_keycode(event.pressed, event.key);
        action_t action;
        bool do_action = false;

        /* Repeat, latch and macro interruption also apply to mouse buttons. */
        if (!pre_process_record_kb(code, &record) || !process_record_user(code, &record)) {
            if (is_oneshot_layer_active() && event.pressed) {
                clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
            }
            return;
        }

        // register_code() and unregister_code() handle mouse keys.
        if (IS_MOUSEKEY(code)) {
            if (event.pressed) {
                register_code(code);
            } else {
                unregister_code(code);
            }
            return;
        }

        if (!(process_rgb(code, &record) && process_bootloader(code, &record) &&
              process_space_cadet(code, &record) && process_grave_esc(code, &record) &&
              process_tri_layer(code, &record) &&
              process_record_via(code, &record) && process_record_kb(code, &record) &&
#ifdef JOYSTICK_ENABLE
              process_joystick(code, &record) &&
#endif
              true)) {
            if (is_oneshot_layer_active() && record.event.pressed) {
                clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
            }
            return;
        }

        //if(!process_record_kb(code,&record))
        //{
        //   return;
        //}
        if (IS_KR_BASIC(code)) {
            if (event.pressed) {
                register_code(code);
            } else {
                unregister_code(code);
            }

        } else if (IS_CONSUMER_RESERVED_KEYCODE(code)) {
            if (event.pressed) {
                action_send_consumer_report(KEYCODE2CONSUMER(code));
            } else {
                action_send_consumer_report(0);
            }
        } else if (IS_KR_MODS(code)) {
            action.code = code;
            do_action = true;
        } else if (IS_KR_MOD_TAP(code)) {
            uint8_t mods = SK_MOD_TAP_GET_MODS(code);
            uint8_t key = SK_MOD_TAP_GET_TAP_KEYCODE(code);
            action.code = ACTION_MODS_TAP_KEY(mods, key);
            do_action = true;
        } else if (IS_KR_TO(code)) {
            uint8_t layer = SK_TO_GET_LAYER(code);
            action.code = ACTION_LAYER_GOTO(layer);
            do_action = true;
        } else if (IS_KR_MOMENTARY(code)) {
            uint8_t layer = SK_MOMENTARY_GET_LAYER(code);
            action.code = ACTION_LAYER_MOMENTARY(layer);
            do_action = true;
        } else if (IS_KR_DEF_LAYER(code)) {
            uint8_t layer = SK_DEF_LAYER_GET_LAYER(code);
            action.code = ACTION_DEFAULT_LAYER_SET(layer);
            do_action = true;
        } else if (IS_KR_TOGGLE_LAYER(code)) {
            uint8_t layer = SK_TOGGLE_LAYER_GET_LAYER(code);
            action.code = ACTION_LAYER_TOGGLE(layer);
            do_action = true;
        } else if (IS_KR_LAYER_TAP_TOGGLE(code)) {
            uint8_t layer = SK_LAYER_TAP_TOGGLE_GET_LAYER(code);
            action.code = ACTION_LAYER_TAP_TOGGLE(layer);
            do_action = true;
        } else if (IS_KR_ONE_SHOT_LAYER(code)) {
            uint8_t layer = SK_ONE_SHOT_LAYER_GET_LAYER(code);
            action.code = ACTION_LAYER_ONESHOT(layer);
            do_action = true;
        } else if (IS_KR_LAYER_TAP(code)) {
            uint8_t layer = SK_LAYER_TAP_GET_LAYER(code);
            uint8_t key = SK_LAYER_TAP_GET_TAP_KEYCODE(code);
            action.code = ACTION_LAYER_TAP(layer, key);
            do_action = true;
        }

        if (is_oneshot_layer_active() && event.pressed &&
            (action.kind.id == ACT_USAGE || !(IS_MODIFIER_KEYCODE(action.key.code) ||
                                              ((action.kind.id == ACT_LMODS_TAP || action.kind.id == ACT_RMODS_TAP) &&
                                               (action.layer_tap.code <= MODS_TAP_TOGGLE || tap_count == 0))))) {
            clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
        }

        if (do_action) {
            switch (action.kind.id) {
                case ACT_LMODS:
                case ACT_RMODS: {
                    uint8_t mods = (action.kind.id == ACT_LMODS) ? action.key.mods : action.key.mods << 4;
                    if (event.pressed) {
                        if (mods) {
                            if (IS_MODIFIER_KEYCODE(action.key.code) || action.key.code == KC_NO) {
                                action_add_mods(mods);
                            } else {
                                action_add_weak_mods(mods);
                            }
                            action_send_keyboard_report();
                        }
                        register_code(action.key.code);
                    } else {
                        unregister_code(action.key.code);
                        if (mods) {
                            if (IS_MODIFIER_KEYCODE(action.key.code) || action.key.code == KC_NO) {
                                action_del_mods(mods);
                            } else {
                                action_del_weak_mods(mods);
                            }
                            action_send_keyboard_report();
                        }
                    }
                } break;
                case ACT_LMODS_TAP:
                case ACT_RMODS_TAP: {
                    uint8_t mods = (action.kind.id == ACT_LMODS_TAP) ? action.key.mods : action.key.mods << 4;
                    if (event.pressed) {
                        tap_timer = timer_read();
                        action_add_mods(mods);
                        action_send_keyboard_report();
                    } else {
                        action_del_mods(mods);
                        action_send_keyboard_report();

                        if (timer_elapsed(tap_timer) < TAPPING_TERM && action.key.code > MODS_TAP_TOGGLE) {
                            tap_code(action.key.code);
                        }
                    }
                } break;
                case ACT_LAYER:
                    if (action.layer_bitop.on == 0) {
                        /* Default Layer Bitwise Operation */
                        if (!event.pressed) {
                            uint8_t shift = action.layer_bitop.part * 4;
                            layer_state_t bits = ((layer_state_t)action.layer_bitop.bits) << shift;
                            layer_state_t mask = (action.layer_bitop.xbit) ? ~(((layer_state_t)0xf) << shift) : 0;
                            switch (action.layer_bitop.op) {
                                case OP_BIT_AND:
                                    default_layer_and(bits | mask);
                                    break;
                                case OP_BIT_OR:
                                    default_layer_or(bits | mask);
                                    break;
                                case OP_BIT_XOR:
                                    default_layer_xor(bits | mask);
                                    break;
                                case OP_BIT_SET:
                                    default_layer_set(bits | mask);
                                    break;
                            }
                        }
                    } else {
                        /* Layer Bitwise Operation */
                        if (event.pressed ? (action.layer_bitop.on & ON_PRESS) : (action.layer_bitop.on & ON_RELEASE)) {
                            uint8_t shift = action.layer_bitop.part * 4;
                            layer_state_t bits = ((layer_state_t)action.layer_bitop.bits) << shift;
                            layer_state_t mask = (action.layer_bitop.xbit) ? ~(((layer_state_t)0xf) << shift) : 0;
                            switch (action.layer_bitop.op) {
                                case OP_BIT_AND:
                                    layer_and(bits | mask);
                                    break;
                                case OP_BIT_OR:
                                    layer_or(bits | mask);
                                    break;
                                case OP_BIT_XOR:
                                    layer_xor(bits | mask);
                                    break;
                                case OP_BIT_SET:
                                    layer_state_set(bits | mask);
                                    break;
                            }
                        }
                    }
                    break;
                case ACT_LAYER_TAP:
                case ACT_LAYER_TAP_EXT:
                    switch (action.layer_tap.code) {
                        case OP_ON_OFF:
                            event.pressed ? layer_on(action.layer_tap.val) : layer_off(action.layer_tap.val);
                            break;
                        case OP_OFF_ON:
                            event.pressed ? layer_off(action.layer_tap.val) : layer_on(action.layer_tap.val);
                            break;
                        case OP_SET_CLEAR:
                            event.pressed ? layer_move(action.layer_tap.val) : layer_clear();
                            break;

                        case OP_TAP_TOGGLE:
                            if (event.pressed) {
                                if (timer_elapsed(tap_timer) > TAPPING_TERM * 2) {
                                    tap_count = 0;
                                }
                                tap_timer = timer_read();
                                tap_count++;
                                if (tap_count <= TAPPING_TOGGLE) {
                                    layer_invert(action.layer_tap.val);
                                }
                            } else {
                                if (tap_count < TAPPING_TOGGLE) {
                                    layer_invert(action.layer_tap.val);
                                }
                            }
                            break;

                        case OP_ONESHOT:
                            if (event.pressed) {
                                if (timer_elapsed(tap_timer) > TAPPING_TERM * 2) {
                                    tap_count = 0;
                                }
                                tap_timer = timer_read();
                                tap_count++;
                                set_oneshot_layer(action.layer_tap.val, ONESHOT_START);
                            } else {
                                clear_oneshot_layer_state(ONESHOT_PRESSED);
                                if (tap_count > 1) {
                                    clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
                                }
                            }
                            break;

                        default:
                            if (event.pressed) {
                                tap_timer = timer_read();
                                layer_on(action.layer_tap.val);
                            } else {
                                if (timer_elapsed(tap_timer) < TAPPING_TERM) {
                                    tap_code(action.layer_tap.code);
                                }
                                layer_off(action.layer_tap.val);
                            }
                            break;
                    }
                    break;
            }
        }
        post_process_record_user(code, &record);
    }
}

void action_clr_all_keys(void)
{
    action_clr_keys();
    action_clr_mods();
    action_send_keyboard_report();
}
