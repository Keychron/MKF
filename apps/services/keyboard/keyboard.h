/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t col;
    uint8_t row;
} keypos_t;

typedef enum keyevent_type_t {
    TICK_EVENT = 0,
    KEY_EVENT = 1,
    ENCODER_CW_EVENT = 2,
    ENCODER_CCW_EVENT = 3,
    COMBO_EVENT = 4
} keyevent_type_t;

typedef struct {
    keypos_t key;
    uint16_t time;
    uint8_t type;
    bool pressed;
} keyevent_t;

typedef struct {
    keyevent_t event;
    uint16_t keycode;
} keyrecord_t;

typedef union {
    uint16_t code;
    struct action_kind {
        uint16_t param : 12;
        uint8_t id : 4;
    } kind;
    struct action_key {
        uint8_t code : 8;
        uint8_t mods : 4;
        uint8_t kind : 4;
    } key;
    struct action_layer_bitop {
        uint8_t bits : 4;
        uint8_t xbit : 1;
        uint8_t part : 3;
        uint8_t on : 2;
        uint8_t op : 2;
        uint8_t kind : 4;
    } layer_bitop;
    struct action_layer_mods {
        uint8_t mods : 8;
        uint8_t layer : 4;
        uint8_t kind : 4;
    } layer_mods;
    struct action_layer_tap {
        uint8_t code : 8;
        uint8_t val : 5;
        uint8_t kind : 3;
    } layer_tap;
    struct action_usage {
        uint16_t code : 10;
        uint8_t page : 2;
        uint8_t kind : 4;
    } usage;
    struct action_swap {
        uint8_t code : 8;
        uint8_t opt : 4;
        uint8_t kind : 4;
    } swap;
} action_t;

#define KEYEQ(keya, keyb) ((keya).row == (keyb).row && (keya).col == (keyb).col)

/* special keypos_t entries */
#define KEYLOC_ENCODER_CW 253
#define KEYLOC_ENCODER_CCW 252

static inline bool IS_NOEVENT(const keyevent_t event)
{
    return event.type == TICK_EVENT;
}
static inline bool IS_EVENT(const keyevent_t event)
{
    return event.type != TICK_EVENT;
}
static inline bool IS_KEYEVENT(const keyevent_t event)
{
    return event.type == KEY_EVENT;
}
static inline bool IS_COMBOEVENT(const keyevent_t event)
{
    return event.type == COMBO_EVENT;
}
static inline bool IS_ENCODEREVENT(const keyevent_t event)
{
    return event.type == ENCODER_CW_EVENT || event.type == ENCODER_CCW_EVENT;
}

#define MAKE_KEYPOS(row_num, col_num) ((keypos_t){.row = (row_num), .col = (col_num)})
#define MAKE_EVENT(row_num, col_num, press, event_type) ((keyevent_t){.key = MAKE_KEYPOS((row_num), (col_num)), .pressed = (press), .time = timer_read(), .type = (event_type)})

#define MAKE_KEYEVENT(row_num, col_num, press) MAKE_EVENT((row_num), (col_num), (press), KEY_EVENT)
#define MAKE_COMBOEVENT(press) MAKE_EVENT(0, 0, (press), COMBO_EVENT)
#define MAKE_TICK_EVENT MAKE_EVENT(0, 0, false, TICK_EVENT)
#define MAKE_ENCODER_CW_EVENT(enc_id, press) MAKE_EVENT(KEYLOC_ENCODER_CW, (enc_id), (press), ENCODER_CW_EVENT)
#define MAKE_ENCODER_CCW_EVENT(enc_id, press) MAKE_EVENT(KEYLOC_ENCODER_CCW, (enc_id), (press), ENCODER_CCW_EVENT)

extern uint32_t last_input_activity_time(void);
extern uint32_t last_input_activity_elapsed(void);
extern uint32_t last_matrix_activity_time(void);
extern uint32_t last_matrix_activity_elapsed(void);
extern void last_matrix_activity_trigger(void);
extern uint32_t last_encoder_activity_time(void);
extern uint32_t last_encoder_activity_elapsed(void);
extern void last_encoder_activity_trigger(void);
extern uint32_t last_pointing_device_activity_time(void);
extern uint32_t last_pointing_device_activity_elapsed(void);
extern void last_pointing_device_activity_trigger(void);
extern void set_activity_timestamps(uint32_t matrix_timestamp, uint32_t encoder_timestamp,
                                    uint32_t pointing_device_timestamp);

extern void soft_reset_keyboard(void);
extern void reset_keyboard(void);

#endif
