/*
 * Copyright (c) 2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#define DBG_TAG "svc dyn_keymap"

#include "log.h"
#include "config.h"
#include "eeprom.h"
#include "eeconfig.h"
#include "keycode.h"
#include "action.h"
#include "send_string.h"
#include "timer.h"
#include "dynamic_keymap.h"
#include "macro_keys.h"
#ifdef MACRO_REPEAT_ENABLE
#include "macro_repeat.h"
#endif
#include "mkf_user.h"

static uint16_t dynamic_keymaps[DYNAMIC_KEYMAP_LAYER_COUNT][MATRIX_ROWS][MATRIX_COLS];
static uint16_t dynamic_encodermaps[DYNAMIC_KEYMAP_LAYER_COUNT][NUM_ENCODERS][2];

static volatile bool cmd_debug_dynamic_keymap_print;

static void dynamic_keymap_print(void)
{
    LOG_RF("\r\n");

    for (uint8_t layer = 0; layer < DYNAMIC_KEYMAP_LAYER_COUNT; layer++) {
        LOG_RF("r/c %d ", layer);
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            LOG_RF("%4d ", col);
        }
        LOG_RF("\r\n");

        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            LOG_RF("%d     ", row);
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                LOG_RF("%04X ", dynamic_keymaps[layer][row][col]);
            }
            LOG_RF("\r\n");
        }
        LOG_RF("\r\n");
    }

    LOG_RF("\r\n");
}

void *dynamic_keymap_key_to_eeprom_address(uint8_t row, uint8_t col, uint8_t layer)
{
    return ((void *)DYNAMIC_KEYMAP_EEPROM_ADDR) + (layer * (MATRIX_ROWS) * (MATRIX_COLS) * sizeof(uint16_t)) +
           (row * (MATRIX_COLS) * sizeof(uint16_t)) + (col * sizeof(uint16_t));
}

uint16_t dynamic_keymap_get_keycode(uint8_t layer, uint8_t row, uint8_t col)
{
    if ((layer >= DYNAMIC_KEYMAP_LAYER_COUNT) || (row >= MATRIX_ROWS) || (col >= MATRIX_COLS)) {
        return KC_NO;
    }

    return dynamic_keymaps[layer][row][col];
}

void dynamic_keymap_set_keycode(uint8_t layer, uint8_t row, uint8_t col, uint16_t keycode)
{
    if ((layer >= DYNAMIC_KEYMAP_LAYER_COUNT) || (row >= MATRIX_ROWS) || (col >= MATRIX_COLS)) {
        return;
    }

    dynamic_keymaps[layer][row][col] = keycode;
    eeprom_update_word(dynamic_keymap_key_to_eeprom_address(row, col, layer), dynamic_keymaps[layer][row][col]);
}

static uint8_t keymap_get_layer_count(void)
{
    return sizeof(keymaps) / ((MATRIX_ROWS) * (MATRIX_COLS) * sizeof(uint16_t));
}

uint8_t dynamic_keymap_get_layer_count(void)
{
    return DYNAMIC_KEYMAP_LAYER_COUNT;
}

void dynamic_keymap_get_buffer(uint16_t offset, uint16_t size, uint8_t *data)
{
    uint8_t *src = (uint8_t *)dynamic_keymaps + offset;
    uint8_t *dst = data;

    for (uint16_t i = 0; i < size; i++) {
        if (offset + i < sizeof(dynamic_keymaps)) {
            if ((offset + i) % 2) {
                *dst = *(src - 1);
            } else {
                *dst = *(src + 1);
            }
        } else {
            *dst = 0;
        }
        src++;
        dst++;
    }
}

void dynamic_keymap_set_buffer(uint16_t offset, uint16_t size, uint8_t *data)
{
    uint8_t *src = data;
    uint8_t *dst = (uint8_t *)dynamic_keymaps + offset;
    void *eeprom_dst = (void *)DYNAMIC_KEYMAP_EEPROM_ADDR + offset;

    for (uint16_t i = 0; i < size; i++) {
        if (offset + i < sizeof(dynamic_keymaps)) {
            if ((offset + i) % 2) {
                *(dst - 1) = *src;
            } else {
                *(dst + 1) = *src;
            }
        }
        src++;
        dst++;
    }

    if (offset + size < sizeof(dynamic_keymaps)) {
        eeprom_update_block(data, eeprom_dst, size);
    } else {
        eeprom_update_block(data, eeprom_dst, sizeof(dynamic_keymaps) - offset);
    }
}

void *dynamic_keymap_encoder_to_eeprom_address(uint8_t index, bool clockwise, uint8_t layer)
{
    return ((void *)DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR) + (layer * (NUM_ENCODERS) * 2 * sizeof(uint16_t)) +
           (index * 2 * sizeof(uint16_t)) + (clockwise * sizeof(uint16_t));
}

uint16_t dynamic_keymap_get_encoder(uint8_t layer, uint8_t index, bool clockwise)
{
    if ((layer >= DYNAMIC_KEYMAP_LAYER_COUNT) || (index >= NUM_ENCODERS)) {
        return KC_NO;
    }

    return dynamic_encodermaps[layer][index][(clockwise == ENCODER_COUNTER_CLOCKWISE)];
}

void dynamic_keymap_set_encoder(uint8_t layer, uint8_t index, bool clockwise, uint16_t keycode)
{
    if ((layer >= DYNAMIC_KEYMAP_LAYER_COUNT) || (index >= NUM_ENCODERS)) {
        return;
    }

    dynamic_encodermaps[layer][index][(uint8_t)clockwise] = keycode;
    eeprom_update_word(dynamic_keymap_encoder_to_eeprom_address(index, clockwise, layer),
                       dynamic_encodermaps[layer][index][(uint8_t)clockwise]);
}

void dynamic_keymap_reset(void)
{
    void *eeprom_encoder_dst = (void *)DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR;
    void *eeprom_dst = (void *)DYNAMIC_KEYMAP_EEPROM_ADDR;

    for (uint8_t layer = 0; layer < DYNAMIC_KEYMAP_LAYER_COUNT; layer++) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                if (layer < keymap_get_layer_count()) {
                    dynamic_keymaps[layer][row][col] = keymaps[layer][row][col];
                } else {
                    dynamic_keymaps[layer][row][col] = KC_TRANSPARENT;
                }
            }
        }

        for (uint8_t i = 0; i < NUM_ENCODERS; i++) {
            if (layer < keymap_get_layer_count()) {
                dynamic_encodermaps[layer][i][0] = encodermaps[layer][i][0];
                dynamic_encodermaps[layer][i][1] = encodermaps[layer][i][1];
            } else {
                dynamic_encodermaps[layer][i][0] = KC_TRANSPARENT;
                dynamic_encodermaps[layer][i][1] = KC_TRANSPARENT;
            }
        }
    }

    eeprom_update_block(dynamic_keymaps, eeprom_dst, sizeof(dynamic_keymaps));
    eeprom_update_block(dynamic_encodermaps, eeprom_encoder_dst, sizeof(dynamic_encodermaps));
    LOG_W("reset to default keymaps\r\n");
    dynamic_keymap_update();
}

bool dynamic_keymap_reset_keys(uint8_t layer_mask, uint8_t encoder_mask, uint32_t row[])
{
    uint8_t layer_count = keymap_get_layer_count();

    for (uint8_t layer = 0; layer < DYNAMIC_KEYMAP_LAYER_COUNT; layer++) {
        if (!(layer_mask & (0x01 << layer))) {
            continue;
        }

        for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                if (row[r] & (0x01 << c)) {
                    uint16_t kc = (layer < layer_count) ? keymaps[layer][r][c] : KC_TRANSPARENT;
                    dynamic_keymap_set_keycode(layer, r, c, kc);
                }
            }
        }

        for (uint8_t i = 0; i < NUM_ENCODERS; i++) {
            if (!(encoder_mask & (0x01 << i))) {
                continue;
            }
            if (layer < layer_count) {
                dynamic_keymap_set_encoder(layer, i, false, encodermaps[layer][i][0]);
                dynamic_keymap_set_encoder(layer, i, true, encodermaps[layer][i][1]);
            } else {
                dynamic_keymap_set_encoder(layer, i, false, KC_TRANSPARENT);
                dynamic_keymap_set_encoder(layer, i, true, KC_TRANSPARENT);
            }
        }
    }

    return true;
}

void dynamic_keymap_update(void)
{
    void *eeprom_encoder_src = (void *)DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR;
    void *eeprom_src = (void *)DYNAMIC_KEYMAP_EEPROM_ADDR;
    eeprom_read_block(dynamic_keymaps, eeprom_src, sizeof(dynamic_keymaps));
    eeprom_read_block(dynamic_encodermaps, eeprom_encoder_src, sizeof(dynamic_encodermaps));
    LOG_I("update\r\n");
}

uint8_t dynamic_keymap_macro_get_count(void)
{
    return DYNAMIC_KEYMAP_MACRO_COUNT;
}

uint16_t dynamic_keymap_macro_get_buffer_size(void)
{
    return DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE;
}

void dynamic_keymap_macro_get_buffer(uint16_t offset, uint16_t size, uint8_t *data)
{
    void *source = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR + offset);
    uint8_t *target = data;
    for (uint16_t i = 0; i < size; i++) {
        if (offset + i < DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE) {
            *target = eeprom_read_byte(source);
        } else {
            *target = 0x00;
        }
        source++;
        target++;
    }
}

void dynamic_keymap_macro_set_buffer(uint16_t offset, uint16_t size, uint8_t *data)
{
#ifdef MACRO_REPEAT_ENABLE
    /* A running repeat caches offsets into this buffer. */
    macro_repeat_stop();
#endif
    void *target = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR + offset);
    uint8_t *source = data;
    for (uint16_t i = 0; i < size; i++) {
        if (offset + i < DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE) {
            eeprom_update_byte(target, *source);
        }
        source++;
        target++;
    }
}

void dynamic_keymap_macro_reset(void)
{
#ifdef MACRO_REPEAT_ENABLE
    /* A running repeat caches offsets into this buffer. */
    macro_repeat_stop();
#endif
    void *p = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR);
    void *end = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR + DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE);
    while (p != end) {
        eeprom_update_byte(p, 0);
        ++p;
    }
}

void dynamic_keymap_macro_send(uint8_t id)
{
    if (id >= DYNAMIC_KEYMAP_MACRO_COUNT) {
        return;
    }

    // Check the last byte of the buffer.
    // If it's not zero, then we are in the middle
    // of buffer writing, possibly an aborted buffer
    // write. So do nothing.
    void *p = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR + DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE - 1);
    if (eeprom_read_byte(p) != 0) {
        return;
    }

    // Skip N null characters
    // p will then point to the Nth macro
    p = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR);
    void *end = (void *)(DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR + DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE);
    while (id > 0) {
        // If we are past the end of the buffer, then there is
        // no Nth macro in the buffer.
        if (p == end) {
            return;
        }
        if (eeprom_read_byte(p) == 0) {
            --id;
        }
        ++p;
    }

    // Send the macro string by making a temporary string.
    char data[8] = {0};
    MacroKeys keys = {0};
    /* Bound reads by the EEPROM region even for malformed commands. */
    while (p != end) {
        data[0] = eeprom_read_byte(p++);
        data[1] = 0;
        // Stop at the null terminator of this macro string
        if (data[0] == 0) {
            break;
        }
        if (data[0] == SS_QMK_PREFIX) {
            // Get the code
            if (p == end) {
                break;
            }
            data[1] = eeprom_read_byte(p++);
            // Unexpected null, abort.
            if (data[1] == 0) {
                goto release;
            }
            if (data[1] == SS_TAP_CODE || data[1] == SS_DOWN_CODE || data[1] == SS_UP_CODE) {
                // Get the keycode
                if (p == end) {
                    break;
                }
                data[2] = eeprom_read_byte(p++);
                // Unexpected null, abort.
                if (data[2] == 0) {
                    goto release;
                }
                if (data[1] != SS_TAP_CODE) {
                    macro_keys_send(&keys, (uint8_t)data[2], data[1] == SS_DOWN_CODE);
                    wait_ms(TAP_CODE_DELAY);
                    continue;
                }
                data[3] = 0;
            } else if (data[1] == SS_DELAY_CODE) {
                // Get the number and '|'
                // At most 4 digits followed by '|'.
                uint8_t i = 2;
                while (1) {
                    if (p == end) {
                        goto release;
                    }
                    data[i] = eeprom_read_byte(p++);
                    // Unexpected null, abort
                    if (data[i] == 0) {
                        goto release;
                    }
                    // Found '|', send it
                    if (data[i] == '|') {
                        data[i + 1] = 0;
                        break;
                    }
                    // If haven't found '|' by i==6 then
                    // number too big, abort
                    if (i == 6 || data[i] < '0' || data[i] > '9') {
                        goto release;
                    }
                    ++i;
                }
            } else {
                break;
            }
        }
        send_string_with_delay(data, TAP_CODE_DELAY);
    }
release:
    macro_keys_release(&keys);
}

void dynamic_keymap_init(void)
{
    cmd_debug_dynamic_keymap_print = false;

    dynamic_keymap_update();
    LOG_I("initialize\r\n");
}

void dynamic_keymap_task(void)
{
    if (cmd_debug_dynamic_keymap_print) {
        dynamic_keymap_print();
        cmd_debug_dynamic_keymap_print = false;
    }
}

#if defined(CONFIG_A_CHERRYSH) && CONFIG_A_CHERRYSH

static int cmd_dynamic_keymap_print(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    cmd_debug_dynamic_keymap_print = true;
    return 0;
}
CSH_CMD_EXPORT_ALIAS(cmd_dynamic_keymap_print, dynamic_keymap_print, );

#endif
