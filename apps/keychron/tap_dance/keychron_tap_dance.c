/* Copyright 2026 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "config.h"
#include "keychron_tap_dance.h"
#include "keychron_raw_hid.h"
#include "keycode.h"
#include "timer.h"
#include "dynamic_keymap.h"
#include "eeprom.h"
#include "eeconfig_macro_repeat.h"
#include <string.h>

#define EECONFIG_BASE_TAP_DANCE REPEAT_CONFIG_END
_Static_assert(REPEAT_CONFIG_END + EECONFIG_SIZE_TAP_DANCE <= EEPROM_TOTAL_SIZE, "Tap dance exceeds EEPROM");
#ifdef KEYCHRON_RGB_ENABLE
_Static_assert(REPEAT_CONFIG_END + EECONFIG_SIZE_TAP_DANCE <= CUSTOM_RGB_EEPROM_ADDR,
               "Repeat and tap dance records overlap the RGB configuration");
#endif
_Static_assert(sizeof(tap_dance_config_t) == SIZE_OF_TAP_DANCE_CONFIG_T, "Invalid tap dance wire layout");

/* EEPROM address of a slot inside the tap dance area. */
#define TAP_DANCE_SLOT_ADDR(n) ((uint8_t *)(EECONFIG_BASE_TAP_DANCE) + ((n) * SIZE_OF_TAP_DANCE_CONFIG_T))

static tap_dance_config_t tap_dance_slots[TAP_DANCE_SLOT_COUNT];

/* Number of non-empty slots, so that the common "nothing configured" case can
 * skip the lookup entirely. */
static uint8_t tap_dance_active_slots;

static inline bool tap_dance_kc_valid(uint16_t kc) {
    return IS_BASIC_KEYCODE(kc) || IS_MODIFIER_KEYCODE(kc);
}

/* An empty slot must be an all-zero record, which is also what a host sends to
 * clear a slot. */
static bool tap_dance_slot_is_valid(const tap_dance_config_t *cfg) {
    if (cfg->tap_kc == 0) {
        return cfg->layer == 0 && cfg->row == 0 && cfg->col == 0 && cfg->double_kc == 0 && cfg->hold_kc == 0 && cfg->term == 0;
    }

    if (cfg->layer >= DYNAMIC_KEYMAP_LAYER_COUNT || cfg->row >= MATRIX_ROWS || cfg->col >= MATRIX_COLS) return false;
    if (!tap_dance_kc_valid(cfg->tap_kc)) return false;
    if (cfg->double_kc && !tap_dance_kc_valid(cfg->double_kc)) return false;
    if (cfg->hold_kc && !tap_dance_kc_valid(cfg->hold_kc)) return false;
    /* term == 0 means "use the default", anything else must be in range. */
    if (cfg->term && (cfg->term < TAP_DANCE_TERM_MIN || cfg->term > TAP_DANCE_TERM_MAX)) return false;

    return true;
}

static void tap_dance_slot_count_update(void) {
    uint8_t count = 0;

    for (uint8_t i = 0; i < TAP_DANCE_SLOT_COUNT; i++) {
        if (tap_dance_slots[i].tap_kc) count++;
    }

    tap_dance_active_slots = count;
}

static void tap_dance_slot_store(uint8_t index, const tap_dance_config_t *cfg) {
    memcpy(&tap_dance_slots[index], cfg, SIZE_OF_TAP_DANCE_CONFIG_T);
    eeprom_update_block(&tap_dance_slots[index], TAP_DANCE_SLOT_ADDR(index), SIZE_OF_TAP_DANCE_CONFIG_T);
}

/* Write a slot. Only the affected slots are written back.
 * A position can only be claimed by one slot, so writing over a position that
 * another slot already holds clears that other slot (last write wins). */
static void tap_dance_slot_write(uint8_t index, const tap_dance_config_t *cfg) {
    if (cfg->tap_kc) {
        tap_dance_config_t empty = {0};

        for (uint8_t i = 0; i < TAP_DANCE_SLOT_COUNT; i++) {
            if (i == index) continue;

            const tap_dance_config_t *other = &tap_dance_slots[i];
            if (other->tap_kc == 0) continue;
            if (other->layer != cfg->layer || other->row != cfg->row || other->col != cfg->col) continue;

            tap_dance_slot_store(i, &empty);
        }
    }

    tap_dance_slot_store(index, cfg);
    tap_dance_slot_count_update();
}

static int8_t tap_dance_find_slot(uint8_t layer, uint8_t row, uint8_t col) {
    if (tap_dance_active_slots == 0) return -1;

    for (uint8_t i = 0; i < TAP_DANCE_SLOT_COUNT; i++) {
        const tap_dance_config_t *cfg = &tap_dance_slots[i];

        if (cfg->tap_kc == 0) continue;
        if (cfg->layer == layer && cfg->row == row && cfg->col == col) return (int8_t)i;
    }

    return -1;
}

/* Only one dance can be undecided. A different press resolves it, while a
 * finished hold stays owned by its physical position until release. Snapshot
 * the configuration on press so a host edit cannot change the release code. */
static struct {
    tap_dance_config_t cfg;
    uint32_t deadline;
    bool active;
    bool pressed;
    bool repeated;
} dance;
static uint8_t held[MATRIX_ROWS][MATRIX_COLS];

uint16_t tap_dance_keycode(uint8_t layer, keypos_t key)
{
    int8_t slot = tap_dance_find_slot(layer, key.row, key.col);
    return slot < 0 ? KC_NO : KR_TAP_DANCE + slot;
}

static void finish_dance(bool hold)
{
    const tap_dance_config_t *cfg = &dance.cfg;
    uint8_t kc = (hold && !dance.repeated && cfg->hold_kc) ? cfg->hold_kc : cfg->tap_kc;
    if (dance.pressed) {
        held[cfg->row][cfg->col] = kc;
        register_code(kc);
    } else {
        tap_code(kc);
    }
    dance.active = false;
}

void tap_dance_task(void)
{
    if (dance.active && timer_expired32(timer_read32(), dance.deadline)) {
        finish_dance(dance.pressed);
    }
}

bool tap_dance_process(uint16_t keycode, keyrecord_t *record)
{
    const keypos_t key = record->event.key;
    bool pressed = record->event.pressed;
    bool physical = key.row < MATRIX_ROWS && key.col < MATRIX_COLS;
    tap_dance_task();
    bool same = dance.active && key.row == dance.cfg.row && key.col == dance.cfg.col;
    if (!pressed && physical && held[key.row][key.col]) {
        unregister_code(held[key.row][key.col]);
        held[key.row][key.col] = 0;
        return false;
    }
    if (same && !pressed) {
        dance.pressed = false;
        return false;
    }
    if (!pressed) {
        return true;
    }
    if (same && !dance.pressed && keycode == tap_dance_keycode(dance.cfg.layer, key) &&
        IS_KR_TAP_DANCE(keycode)) {
        if (dance.cfg.double_kc) {
            held[key.row][key.col] = dance.cfg.double_kc;
            register_code(dance.cfg.double_kc);
            dance.active = false;
            return false;
        }
        tap_code(dance.cfg.tap_kc);
        dance.repeated = true;
    } else {
        if (dance.active) {
            finish_dance(false);
        }
        if (!physical || keycode < KR_TAP_DANCE || keycode >= KR_TAP_DANCE + TAP_DANCE_SLOT_COUNT) {
            return true;
        }
        dance.cfg = tap_dance_slots[keycode - KR_TAP_DANCE];
        if (!dance.cfg.tap_kc || dance.cfg.row != key.row || dance.cfg.col != key.col) {
            return true;
        }
        dance.repeated = false;
    }
    dance.pressed = true;
    dance.active = true;
    dance.deadline = timer_read32() + (dance.cfg.term ? dance.cfg.term : TAP_DANCE_TERM_DEFAULT);
    return false;
}

void tap_dance_clear(void)
{
    dance.active = false;
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (held[row][col]) {
                unregister_code(held[row][col]);
                held[row][col] = 0;
            }
        }
    }
}

void tap_dance_config_reset(void) {
    memset(tap_dance_slots, 0, sizeof(tap_dance_slots));
    tap_dance_clear();
    tap_dance_active_slots = 0;

    eeprom_update_block(tap_dance_slots, TAP_DANCE_SLOT_ADDR(0), sizeof(tap_dance_slots));
}

void tap_dance_init(void) {
    eeprom_read_block(tap_dance_slots, TAP_DANCE_SLOT_ADDR(0), sizeof(tap_dance_slots));

    /* Reading-time validation instead of a magic number: the area may hold
     * leftovers from an older firmware (it is appended to the data block), so
     * drop every slot that does not describe a usable configuration. */
    bool changed = false;

    for (uint8_t i = 0; i < TAP_DANCE_SLOT_COUNT; i++) {
        if (tap_dance_slot_is_valid(&tap_dance_slots[i])) continue;

        memset(&tap_dance_slots[i], 0, SIZE_OF_TAP_DANCE_CONFIG_T);
        changed = true;
    }

    if (changed) {
        eeprom_update_block(tap_dance_slots, TAP_DANCE_SLOT_ADDR(0), sizeof(tap_dance_slots));
    }

    tap_dance_clear();
    tap_dance_slot_count_update();
}

/* ------------------------------------------------------------- raw HID API */

/* Request : data[2] = start slot, data[3] = slot count
 * Response: data[2] = status, data[3] = start slot, data[4] = slot count,
 *           data[5..] = records */
static bool tap_dance_cfg_get(uint8_t *data, uint8_t length) {
    if (length < 4) return false;

    uint8_t start = data[2];
    uint8_t count = data[3];

    if (count == 0 || count > TAP_DANCE_CFG_GET_MAX) return false;
    if ((uint16_t)start + (uint16_t)count > TAP_DANCE_SLOT_COUNT) return false;

    if (length < 5 + count * SIZE_OF_TAP_DANCE_CONFIG_T) return false;
    memcpy(&data[5], &tap_dance_slots[start], (uint16_t)count * SIZE_OF_TAP_DANCE_CONFIG_T);

    data[3] = start;
    data[4] = count;

    return true;
}

/* Request : data[2] = start slot, data[3] = slot count, data[4..] = records
 * Response: data[2] = status, data[3] = start slot, data[4] = slot count
 *
 * Records are validated first, so a rejected request changes nothing. An
 * all-zero record clears that slot. */
static bool tap_dance_cfg_set(uint8_t *data, uint8_t length) {
    if (length < 4) return false;

    uint8_t start = data[2];
    uint8_t count = data[3];

    if (count == 0 || count > TAP_DANCE_CFG_SET_MAX) return false;
    if ((uint16_t)start + (uint16_t)count > TAP_DANCE_SLOT_COUNT) return false;
    if (length < 4 + (uint16_t)count * SIZE_OF_TAP_DANCE_CONFIG_T) return false;

    for (uint8_t i = 0; i < count; i++) {
        tap_dance_config_t cfg;

        memcpy(&cfg, &data[4 + ((uint16_t)i * SIZE_OF_TAP_DANCE_CONFIG_T)], SIZE_OF_TAP_DANCE_CONFIG_T);
        if (!tap_dance_slot_is_valid(&cfg)) return false;
    }

    for (uint8_t i = 0; i < count; i++) {
        tap_dance_config_t cfg;

        memcpy(&cfg, &data[4 + ((uint16_t)i * SIZE_OF_TAP_DANCE_CONFIG_T)], SIZE_OF_TAP_DANCE_CONFIG_T);
        tap_dance_slot_write(start + i, &cfg);
    }

    data[3] = start;
    data[4] = count;

    return true;
}

void tap_dance_rx(uint8_t *data, uint8_t length) {
    if (!data || length < 3) return;
    uint8_t cmd     = data[1];
    bool    success = true;

    switch (cmd) {
        case TAP_DANCE_CFG_GET:
            success = tap_dance_cfg_get(data, length);
            break;

        case TAP_DANCE_CFG_SET:
            success = tap_dance_cfg_set(data, length);
            break;

        default:
            data[0] = 0xFF;
            break;
    }

    data[2] = success ? KC_SUCCESS : KC_FAIL;
}
