/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __INTERFACE_H__
#define __INTERFACE_H__

#include <stdint.h>
#include <stdbool.h>
#include "keycode.h"
#include "joystick.h"
#include "config.h"
#include "led.h"

#define USB_BUSID 0
#ifdef HID_RAW_USAGE_OUT_SIZE
#define USB_MAX_DATA_LEN    HID_RAW_USAGE_OUT_SIZE
#else
#define USB_MAX_DATA_LEN    32
#endif

enum hid_report_ids {
    REPORT_ID_KEYBOARD = 1,
    REPORT_ID_MOUSE = 2,
    REPORT_ID_SYSTEM = 3,
    REPORT_ID_CONSUMER = 4,
    REPORT_ID_PROGRAMMABLE_BUTTON = 5,
    REPORT_ID_NKRO = 6,
    REPORT_ID_JOYSTICK = 7,
    REPORT_ID_DIGITIZER = 8,
    REPORT_ID_DIAL = 9,
};

enum mouse_button {
    MOUSE_BTN1 = 0x01,
    MOUSE_BTN2 = 0x02,
    MOUSE_BTN3 = 0x04,
    MOUSE_BTN4 = 0x08,
    MOUSE_BTN5 = 0x10,
    MOUSE_BTN6 = 0x20,
    MOUSE_BTN7 = 0x40,
    MOUSE_BTN8 = 0x80,
};

enum consumer_usages {
    // 15.5 Display Controls
    SNAPSHOT = 0x065,
    BRIGHTNESS_UP = 0x06F,
    BRIGHTNESS_DOWN = 0x070,
    // 15.7 Transport Controls
    TRANSPORT_RECORD = 0x0B2,
    TRANSPORT_FAST_FORWARD = 0x0B3,
    TRANSPORT_REWIND = 0x0B4,
    TRANSPORT_NEXT_TRACK = 0x0B5,
    TRANSPORT_PREV_TRACK = 0x0B6,
    TRANSPORT_STOP = 0x0B7,
    TRANSPORT_EJECT = 0x0B8,
    TRANSPORT_RANDOM_PLAY = 0x0B9,
    TRANSPORT_STOP_EJECT = 0x0CC,
    TRANSPORT_PLAY_PAUSE = 0x0CD,
    // 15.9.1 Audio Controls - Volume
    AUDIO_MUTE = 0x0E2,
    AUDIO_VOL_UP = 0x0E9,
    AUDIO_VOL_DOWN = 0x0EA,
    // 15.15 Application Launch Buttons
    AL_CC_CONFIG = 0x183,
    AL_EMAIL = 0x18A,
    AL_CALCULATOR = 0x192,
    AL_LOCAL_BROWSER = 0x194,
    AL_LOCK = 0x19E,
    AL_CONTROL_PANEL = 0x19F,
    AL_ASSISTANT = 0x1CB,
    AL_KEYBOARD_LAYOUT = 0x1AE,
    // 15.16 Generic GUI Application Controls
    AC_NEW = 0x201,
    AC_OPEN = 0x202,
    AC_CLOSE = 0x203,
    AC_EXIT = 0x204,
    AC_MAXIMIZE = 0x205,
    AC_MINIMIZE = 0x206,
    AC_SAVE = 0x207,
    AC_PRINT = 0x208,
    AC_PROPERTIES = 0x209,
    AC_UNDO = 0x21A,
    AC_COPY = 0x21B,
    AC_CUT = 0x21C,
    AC_PASTE = 0x21D,
    AC_SELECT_ALL = 0x21E,
    AC_FIND = 0x21F,
    AC_SEARCH = 0x221,
    AC_HOME = 0x223,
    AC_BACK = 0x224,
    AC_FORWARD = 0x225,
    AC_STOP = 0x226,
    AC_REFRESH = 0x227,
    AC_BOOKMARKS = 0x22A,
    AC_MISSION_CONTROL = 0x29F,
    AC_LAUNCHPAD = 0x2A0
};

enum desktop_usages {
    // 4.5.1 System Controls - Power Controls
    SYSTEM_POWER_DOWN = 0x81,
    SYSTEM_SLEEP = 0x82,
    SYSTEM_WAKE_UP = 0x83,
    SYSTEM_RESTART = 0x8F,
    // 4.10 System Display Controls
    SYSTEM_DISPLAY_TOGGLE_INT_EXT = 0xB5
};
#define KEYBOARD_REPORT_KEYS 6
#define NKRO_REPORT_BITS 30
/*
 * USB keyboard reports start with a report ID and a modifier byte.
 * The standard report uses 9 bytes.
 * byte |0       |1       |2       |3 through 8
 * -----+--------+--------+--------+-----------------
 * desc |ID      |mods    |reserved|six keycodes
 *
 * The NKRO report uses 32 bytes.
 *
 * byte |0       |1       |2 through 31
 * -----+--------+--------+--------------------
 * desc |ID      |mods    |30-byte key bitmap
 *
 * The modifier byte stores eight flags.
 *
 *  bit |0       |1       |2       |3       |4       |5       |6       |7
 * -----+--------+--------+--------+--------+--------+--------+--------+--------
 * desc |Lcontrol|Lshift  |Lalt    |Lgui    |Rcontrol|Rshift  |Ralt    |Rgui
 *
 */

#if JOYSTICK_AXIS_RESOLUTION > 8
typedef int16_t joystick_axis_t;
#else
typedef int8_t joystick_axis_t;
#endif

#ifdef APDAPTIVE_NKRO_ENABLE
/* Keyboard report type */
#define KB_RPT_MASK(n) (1 << (n))
enum kb_reports { KB_RPT_STD = KB_RPT_MASK(0), KB_RPT_NKRO = KB_RPT_MASK(1) };
#endif

#ifdef APDAPTIVE_NKRO_ENABLE
typedef union {
    uint8_t raw[32];
    struct {
        uint8_t report_id;
        uint8_t mods;
        uint8_t reserved;
        uint8_t keys[KEYBOARD_REPORT_KEYS];
    };
} __attribute__((packed)) report_keyboard_t;
typedef union {
    uint8_t raw[32];
    struct {
        uint8_t report_id;
        uint8_t mods;
        uint8_t bits[NKRO_REPORT_BITS];
    };
} __attribute__((packed)) report_nkro_t;

#else
typedef union {
    uint8_t raw[32];
    struct {
        uint8_t report_id;
        uint8_t mods;
        uint8_t reserved;
        uint8_t keys[6];
    };
    struct nkro_report {
        uint8_t report_id;
        uint8_t mods;
        uint8_t bits[30];
    } nkro;
} __attribute__((packed)) report_keyboard_t;
#endif

typedef struct {
    uint8_t report_id;
    uint8_t buttons;
    int8_t x;
    int8_t y;
    int8_t v;
    int8_t h;
} __attribute__((packed)) report_mouse_t;

typedef struct {
    uint8_t report_id;
    uint16_t usage;
} __attribute__((packed)) report_extra_t;

typedef struct {
    uint8_t report_id;

    joystick_axis_t axes[JOYSTICK_AXIS_COUNT];

#if JOYSTICK_BUTTON_COUNT > 0
    uint8_t buttons[(JOYSTICK_BUTTON_COUNT - 1) / 8 + 1];
#endif
} __attribute__((packed)) report_joystick_t;

typedef struct {
    uint8_t report_type;
    uint8_t len;
    uint16_t buttons;
    uint8_t left_trigger;
    uint8_t right_trigger;
    uint16_t x;
    uint16_t y;
    uint16_t rx;
    uint16_t ry;
    uint8_t reserved[6];
} __attribute__((packed)) report_xinput_t;

static inline uint16_t KEYCODE2SYSTEM(uint8_t key)
{
    switch (key) {
        case KC_SYSTEM_POWER:
            return SYSTEM_POWER_DOWN;
        case KC_SYSTEM_SLEEP:
            return SYSTEM_SLEEP;
        case KC_SYSTEM_WAKE:
            return SYSTEM_WAKE_UP;
        default:
            return 0;
    }
}

static inline uint16_t KEYCODE2CONSUMER(uint16_t key)
{
    switch (key) {
        case KC_AUDIO_MUTE:
            return AUDIO_MUTE;
        case KC_AUDIO_VOL_UP:
            return AUDIO_VOL_UP;
        case KC_AUDIO_VOL_DOWN:
            return AUDIO_VOL_DOWN;
        case KC_MEDIA_NEXT_TRACK:
            return TRANSPORT_NEXT_TRACK;
        case KC_MEDIA_PREV_TRACK:
            return TRANSPORT_PREV_TRACK;
        case KC_MEDIA_FAST_FORWARD:
            return TRANSPORT_FAST_FORWARD;
        case KC_MEDIA_REWIND:
            return TRANSPORT_REWIND;
        case KC_MEDIA_STOP:
            return TRANSPORT_STOP;
        case KC_MEDIA_EJECT:
            return TRANSPORT_STOP_EJECT;
        case KC_MEDIA_PLAY_PAUSE:
            return TRANSPORT_PLAY_PAUSE;
        case KC_MEDIA_SELECT:
            return AL_CC_CONFIG;
        case KC_MAIL:
            return AL_EMAIL;
        case KC_CALCULATOR:
            return AL_CALCULATOR;
        case KC_MY_COMPUTER:
            return AL_LOCAL_BROWSER;
        case KC_CONTROL_PANEL:
            return AL_CONTROL_PANEL;
        case KC_ASSISTANT:
            return AL_ASSISTANT;
        case KC_WWW_SEARCH:
            return AC_SEARCH;
        case KC_WWW_HOME:
            return AC_HOME;
        case KC_WWW_BACK:
            return AC_BACK;
        case KC_WWW_FORWARD:
            return AC_FORWARD;
        case KC_WWW_STOP:
            return AC_STOP;
        case KC_WWW_REFRESH:
            return AC_REFRESH;
        case KC_BRIGHTNESS_UP:
            return BRIGHTNESS_UP;
        case KC_BRIGHTNESS_DOWN:
            return BRIGHTNESS_DOWN;
        case KC_WWW_FAVORITES:
            return AC_BOOKMARKS;
        case KC_MISSION_CONTROL:
            return AC_MISSION_CONTROL;
        case KC_LAUNCHPAD:
            return AC_LAUNCHPAD;
        case SK_CONSUMER_RESERVED_0 ... SK_CONSUMER_RESERVED_51:
            return 0x1CC + (key - SK_CONSUMER_RESERVED_0);
        default:
            return 0;
    }
}

extern int interface_usb_init(void);

extern bool interface_get_protocol(void);

extern uint8_t interface_keyboard_led(void);

extern void interface_keyboard_send(report_keyboard_t *report);
extern void interface_mouse_send(report_mouse_t *report);
extern void interface_system_send(report_extra_t *report);
extern void interface_consumer_send(report_extra_t *report);
extern void interface_joystick_send(joystick_t *joystick);
extern void interface_xinput_send(report_xinput_t *xinput);

extern void interface_raw_recv(uint8_t *report, uint8_t size);
extern void interface_raw_send(uint8_t *report, uint8_t size);
bool interface_raw_try_notify(const uint8_t *report);
extern void interface_raw_task(void);

extern bool report_has_anykey(report_keyboard_t *report);
extern uint8_t report_get_first_key(report_keyboard_t *report);
extern bool report_is_key_pressed(report_keyboard_t *report, uint8_t key);

extern void report_add_key_byte(report_keyboard_t *report, uint8_t code);
extern void report_del_key_byte(report_keyboard_t *report, uint8_t code);
#ifdef APDAPTIVE_NKRO_ENABLE
extern void report_add_key_bit(report_nkro_t *nkro_report, uint8_t code);
extern bool report_del_key_bit(report_nkro_t *nkro_report, uint8_t code);
#else
extern void report_add_key_bit(report_keyboard_t *report, uint8_t code);
extern void report_del_key_bit(report_keyboard_t *report, uint8_t code);
#endif
extern void report_add_key(report_keyboard_t *report, uint8_t key);
extern void report_del_key(report_keyboard_t *report, uint8_t key);
extern void report_clr_key(report_keyboard_t *report);

extern bool report_mouse_has_changed(report_mouse_t *new_report, report_mouse_t *old_report);

extern void interface_keyboard_test(void);
extern led_t interfaces_keyboard_led_state(void);
#endif
