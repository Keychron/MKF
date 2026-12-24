/*
 * Copyright (c) 2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "interface"

#include "main.h"
#include "log.h"
#include "interface.h"
#include "keycode_config.h"
#include "config.h"
#include "action.h"

#ifdef APDAPTIVE_NKRO_ENABLE
extern uint8_t usb_report_keyboard_led(void);
extern void usb_report_mouse_send(report_mouse_t *report);
extern void usb_report_system_send(report_extra_t *report);
extern void usb_report_consumer_send(report_extra_t *report);
extern void usb_report_joystick_send(report_joystick_t *report);
extern void usb_report_xinput_send(report_xinput_t *report);
extern void usb_report_raw_send(uint8_t *report, uint8_t size);
extern bool usb_report_get_protocol(void);

extern keymap_config_t keymap_config;

bool interface_get_protocol(void)
{
    return usb_report_get_protocol();
}

bool interface_get_nkro(void)
{
    return keymap_config.nkro;
}

uint8_t interface_keyboard_led(void)
{
    return usb_report_keyboard_led();
}
led_t interfaces_keyboard_led_state(void)
{
    return (led_t)usb_report_keyboard_led();
}
#if 0
void interface_keyboard_send(report_keyboard_t *report)
{
   if (interface_get_protocol() && interface_get_nkro())
   {
       report->nkro.report_id = REPORT_ID_NKRO;
   }
   else
   {
           report->report_id = REPORT_ID_KEYBOARD;
   }

   return usb_report_keyboard_send(report);
}
#endif
void interface_mouse_send(report_mouse_t *report)
{
    report->report_id = REPORT_ID_MOUSE;
    return usb_report_mouse_send(report);
}
void interface_system_send(report_extra_t *report)
{
    static uint16_t last_usage = 0;
    if (report->usage == last_usage) {
        return;
    }
    last_usage = report->usage;
    report->report_id = REPORT_ID_SYSTEM;
    return usb_report_system_send(report);
}

void interface_consumer_send(report_extra_t *report)
{
    static uint16_t last_usage = 0;
    if (report->usage == last_usage) {
        return;
    }
    last_usage = report->usage;
    report->report_id = REPORT_ID_CONSUMER;
    return usb_report_consumer_send(report);
}

void interface_joystick_send(joystick_t *joystick)
{
    report_joystick_t report = {
        .report_id = REPORT_ID_JOYSTICK,
#if JOYSTICK_AXIS_COUNT > 0
        .axes =
            {
                joystick->axes[0],

#if JOYSTICK_AXIS_COUNT >= 2
                joystick->axes[1],
#endif
#if JOYSTICK_AXIS_COUNT >= 3
                joystick->axes[2],
#endif
#if JOYSTICK_AXIS_COUNT >= 4
                joystick->axes[3],
#endif
#if JOYSTICK_AXIS_COUNT >= 5
                joystick->axes[4],
#endif
#if JOYSTICK_AXIS_COUNT >= 6
                joystick->axes[5],
#endif
            },
#endif

#if JOYSTICK_BUTTON_COUNT > 0
        .buttons =
            {
                joystick->buttons[0],

#if JOYSTICK_BUTTON_COUNT > 8
                joystick->buttons[1],
#endif
#if JOYSTICK_BUTTON_COUNT > 16
                joystick->buttons[2],
#endif
#if JOYSTICK_BUTTON_COUNT > 24
                joystick->buttons[3],
#endif
            },
#endif
    };

    //send_joystick(&report);
    memcpy(report.buttons, joystick->buttons, (JOYSTICK_BUTTON_COUNT - 1) / 8 + 1);

    return usb_report_joystick_send(&report);
}

void interface_xinput_send(report_xinput_t *xinput)
{
    report_xinput_t report = {.report_type = 0,
                              .len = 0x14,
                              .buttons = 0,
                              .left_trigger = 0,
                              .right_trigger = 0,
                              .x = 0,
                              .y = 0,
                              .rx = 0,
                              .ry = 0,
                              .reserved = {0}};

    memcpy(&report.buttons, &xinput->buttons, 12);

    return usb_report_xinput_send(&report);
}

ATTR_WEAK void interface_raw_recv(uint8_t *report, uint8_t size)
{
    (void)report;
    (void)size;
    LOG_D("recv raw report size %d\r\n", size);
}

void interface_raw_send(uint8_t *report, uint8_t size)
{
    return usb_report_raw_send(report, size);
}

void interface_raw_task(void)
{
    UINT status;
    uint8_t *report;

    for (;;) {
        status = tx_queue_receive(&queue_hid_raw_out, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        //LOG_RF("%s %d\n\r",__func__,__LINE__);
        KBD_ASSERT_ZERO_PARAM(status);

        interface_raw_recv(report, HID_RAW_USAGE_OUT_SIZE);
        if (tx_block_release(report) != TX_SUCCESS) {
            report = NULL;
        }
    }
}

bool report_has_anykey(report_keyboard_t *report)
{
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
    return kb_keys_count + nkro_bit_count;
#else
    uint8_t cnt = 0;

    uint8_t *p = keyboard_report->keys;
    uint8_t lp = sizeof(keyboard_report->keys);
#ifdef NKRO_ENABLE
    if (interface_get_protocol() == USB_PROTOCOL_REPORT && keymap_config.nkro) {
        p = nkro_report->bits;
        lp = sizeof(nkro_report->bits);
    }
#endif
    while (lp--) {
        if (*p++)
            cnt++;
    }
    return cnt;
#endif
}

bool report_is_key_pressed(report_keyboard_t *report, uint8_t key)
{
    if (key == KC_NO) {
        return false;
    }
#ifdef NKRO_ENABLE
#ifdef APDAPTIVE_NKRO_ENABLE
    if (interface_get_protocol() && nkro_bit_count) {
        if ((key >> 3) < NKRO_REPORT_BITS && (nkro_report->bits[key >> 3] & 1 << (key & 7)))
            return true;
    }
#else
    if (interface_get_protocol() && keymap_config.nkro) {
        if ((key >> 3) < NKRO_REPORT_BITS) {
            return nkro_report->bits[key >> 3] & 1 << (key & 7);
        } else {
            return false;
        }
    }
#endif
#endif
    for (int i = 0; i < KEYBOARD_REPORT_KEYS; i++) {
        if (keyboard_report->keys[i] == key) {
            return true;
        }
    }
    return false;
}

void report_add_key_byte(report_keyboard_t *report, uint8_t code)
{
#if 1
    int8_t i = 0;
    int8_t empty = -1;
    for (; i < KEYBOARD_REPORT_KEYS; i++) {
        if (keyboard_report->keys[i] == code) {
            break;
        }
        if (empty == -1 && keyboard_report->keys[i] == 0) {
            empty = i;
        }
    }
    if (i == KEYBOARD_REPORT_KEYS) {
        if (empty != -1) {
            keyboard_report->keys[empty] = code;
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
            kb_report_changed |= KB_RPT_STD;
            ++kb_keys_count;
#endif
        }
    }
#endif
}
void report_del_key_byte(report_keyboard_t *report, uint8_t code)
{
#if 1
    for (uint8_t i = 0; i < KEYBOARD_REPORT_KEYS; i++) {
        if (keyboard_report->keys[i] == code) {
            keyboard_report->keys[i] = 0;
#if defined(NKRO_ENABLE) && defined(APDAPTIVE_NKRO_ENABLE)
            kb_report_changed |= KB_RPT_STD;
            --kb_keys_count;
#endif
        }
    }
#endif
}

void report_add_key_bit(report_nkro_t *nkro_report, uint8_t code)
{
#if 1
    if ((code >> 3) < NKRO_REPORT_BITS) {
#ifdef APDAPTIVE_NKRO_ENABLE
        if ((nkro_report->bits[code >> 3] & (1 << (code & 7))) == 0) {
            kb_report_changed |= KB_RPT_NKRO;
            ++nkro_bit_count;
        }
#endif
        nkro_report->bits[code >> 3] |= 1 << (code & 7);
    } else {
    }
#endif
}

bool report_del_key_bit(report_nkro_t *nkro_report, uint8_t code)
{
    bool found = false;
    if ((code >> 3) < NKRO_REPORT_BITS) {
#ifdef APDAPTIVE_NKRO_ENABLE
        if (nkro_report->bits[code >> 3] & (1 << (code & 7))) {
            nkro_report->bits[code >> 3] &= ~(1 << (code & 7));
            kb_report_changed |= KB_RPT_NKRO;
            --nkro_bit_count;
            found = true;
        }
#endif
        nkro_report->bits[code >> 3] &= ~(1 << (code & 7));
    } else {
    }

    return found;
}

void report_add_key(report_keyboard_t *report, uint8_t key)
{
#ifdef NKRO_ENABLE
#ifdef APDAPTIVE_NKRO_ENABLE
    if (interface_get_protocol() && kb_keys_count == KEYBOARD_REPORT_KEYS)
#else
    if (interface_get_protocol() && keymap_config.nkro)
#endif
    {
        report_add_key_bit(nkro_report, key);
        return;
    }
#endif
    report_add_key_byte(keyboard_report, key);
}

void report_del_key(report_keyboard_t *report, uint8_t key)
{
#ifdef NKRO_ENABLE
#ifdef APDAPTIVE_NKRO_ENABLE
    if (interface_get_protocol() && nkro_bit_count && report_del_key_bit(nkro_report, key))
        return;
#else
    if (interface_get_protocol() && keymap_config.nkro) {
        report_del_key_bit(nkro_report, key);
        return;
    }
#endif
#endif
    report_del_key_byte(keyboard_report, key);
}

void report_clr_key(report_keyboard_t *report)
{
#ifdef NKRO_ENABLE
#ifdef APDAPTIVE_NKRO_ENABLE
    if (interface_get_protocol()) {
        memset(nkro_report->bits, 0, sizeof(nkro_report->bits));
        if (nkro_bit_count) {
            kb_report_changed |= KB_RPT_NKRO;
            nkro_bit_count = 0;
        }
    }
    memset(keyboard_report->keys, 0, sizeof(keyboard_report->keys));
    if (kb_keys_count) {
        kb_report_changed |= KB_RPT_STD;
        kb_keys_count = 0;
    }
    return;
#else
    if (interface_get_protocol() && keymap_config.nkro) {
        memset(nkro_report->bits, 0, sizeof(nkro_report->bits));
        return;
    }
#endif
#endif
    memset(keyboard_report->keys, 0, sizeof(keyboard_report->keys));
}

bool report_mouse_has_changed(report_mouse_t *new_report, report_mouse_t *old_report)
{
    return memcmp(new_report, old_report, sizeof(report_mouse_t));
}

void interface_keyboard_test(void)
{
    static uint8_t idx = 0;
    const uint8_t array[] = {
        KC_H, KC_E, KC_L, KC_L, KC_O, KC_SPACE, KC_H, KC_P, KC_M, KC_I, KC_C, KC_R, KC_O, KC_ENTER,
    };
    report_keyboard_t report;
    memset(&report, 0, sizeof(report_keyboard_t));

    if (idx % 2) {
        report_del_key(&report, array[idx / 2]);
    } else {
        report_add_key(&report, array[idx / 2]);
    }

    idx++;
    if (idx >= 2 * sizeof(array)) {
        idx = 0;
    }
    interface_keyboard_send(&report);
}
#endif