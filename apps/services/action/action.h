/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ACTION_H__
#define __ACTION_H__

#include <stdint.h>
#include "config.h"
#include "interface.h"
#include "keycode.h"
#include "keyboard.h"

#ifdef APDAPTIVE_NKRO_ENABLE

extern uint8_t kb_report_changed;
extern uint8_t kb_keys_count;
extern uint8_t nkro_bit_count;
#endif

#ifndef TAP_CODE_DELAY
#define TAP_CODE_DELAY 0
#endif
#ifndef TAP_HOLD_CAPS_DELAY
#define TAP_HOLD_CAPS_DELAY 80
#endif

extern report_keyboard_t *keyboard_report;
#ifdef APDAPTIVE_NKRO_ENABLE
extern report_nkro_t *nkro_report;
#endif
extern void register_code(uint8_t code);
extern void unregister_code(uint8_t code);
extern void tap_code_delay(uint8_t code, uint16_t delay);
extern void tap_code(uint8_t code);

bool pre_process_record_kb(uint16_t keycode, keyrecord_t *record);
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record);

extern void action_send_keyboard_report(void);
extern void action_send_system_report(uint16_t usage);
extern void action_send_consumer_report(uint16_t usage);

extern void action_add_key(uint8_t key);
extern void action_del_key(uint8_t key);
extern void action_clr_keys(void);

extern uint8_t action_get_mods(void);
extern void action_add_mods(uint8_t mods);
extern void action_del_mods(uint8_t mods);
extern void action_set_mods(uint8_t mods);
extern void action_clr_mods(void);

extern uint8_t action_get_weak_mods(void);
extern void action_add_weak_mods(uint8_t mods);
extern void action_del_weak_mods(uint8_t mods);
extern void action_set_weak_mods(uint8_t mods);
extern void action_clr_weak_mods(void);

extern uint8_t action_has_anymod(void);
extern void action_exec(keyevent_t event);
extern void action_clr_all_keys(void);

extern void action_mouse_task(void);

typedef enum {
    ONESHOT_PRESSED = 0b01,
    ONESHOT_OTHER_KEY_PRESSED = 0b10,
    ONESHOT_START = 0b11,
    ONESHOT_TOGGLED = 0b100
} oneshot_fullfillment_t;
extern void set_oneshot_layer(uint8_t layer, uint8_t state);
extern void reset_oneshot_layer(void);
extern void clear_oneshot_layer_state(oneshot_fullfillment_t state);
extern bool is_oneshot_layer_active(void);

#endif
