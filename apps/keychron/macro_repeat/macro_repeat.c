/* Copyright 2025 ~ 2026 @ Keychron (https://www.keychron.com)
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

#include <string.h>

#include "action.h"
#include "keycode.h"
#include "timer.h"
#include "config.h"
#include "eeprom.h"
#include "eemap.h"
#include "eeconfig_macro_repeat.h"
#include "keychron_raw_hid.h"
#include "macro_repeat.h"

#ifdef DYNAMIC_KEYMAP_ENABLE
#include "dynamic_keymap.h"
#include "macro_keys.h"
#include "hid_report_status.h"
#include "send_string_keycodes.h"
#include "send_string.h"

enum {
    MACRO_REPEAT_MODE_HOLD,
    MACRO_REPEAT_MODE_TOGGLE,
    MACRO_REPEAT_MODE_ANY_KEY,
};

/* New records follow the VIA macro buffer so all existing addresses stay stable. */
#define REPEAT_CONFIG_MAGIC 0x3452504DUL
typedef struct {
    uint8_t mode;
    uint8_t repeat_count;
} macro_repeat_config_t;

_Static_assert(REPEAT_CONFIG_ADDR + 4 + sizeof(macro_repeat_config_t) * MACRO_REPEAT_COUNT <= EEPROM_TOTAL_SIZE,
               "No EEPROM space for repeat configuration");

#define MACRO_REPEAT_DISABLED 0x00
#define MACRO_REPEAT_INFINITE 0xFF
#define MACRO_MOUSE_EDGE_INTERVAL_MS 8U

#ifndef DYNAMIC_KEYMAP_MACRO_DELAY
#define DYNAMIC_KEYMAP_MACRO_DELAY TAP_CODE_DELAY
#endif

typedef struct {
    keypos_t trigger;
    uint8_t macro_id;
    uint8_t mode;
    uint8_t remaining;
} macro_repeat_t;

typedef enum {
    MACRO_PLAYER_IDLE = 0,
    MACRO_PLAYER_CHECK_VALID,
    MACRO_PLAYER_SEEK,
    MACRO_PLAYER_PLAY,
    MACRO_PLAYER_PREFIX_CODE,
    MACRO_PLAYER_PREFIX_KEYCODE,
    MACRO_PLAYER_MOUSE_TAP_UP,
    MACRO_PLAYER_DELAY_PARSE,
    MACRO_PLAYER_DONE,
    MACRO_PLAYER_ABORT,
} macro_player_state_t;

typedef struct {
    macro_player_state_t state;
    bool active;
    bool finished;
    uint8_t seek_remaining;
    uint16_t offset;
    uint16_t start_offset;
    uint16_t size;
    uint32_t next_at;
    uint32_t mouse_next_at;
    uint8_t mouse_tap_code;
    uint8_t prefix_code;
    uint16_t delay_acc;
    uint8_t delay_digits;
    bool start_offset_valid;
    MacroKeys keys;
} macro_player_t;

static macro_repeat_config_t macro_repeat_configs[MACRO_REPEAT_COUNT];
static macro_repeat_t macro_latch;
static macro_player_t macro_player;
static uint32_t macro_last_action_time;

/* Replacements finish the active iteration. Explicit stop cancels it. */
#define MACRO_REPEAT_PENDING_NONE 0xFF
static uint8_t macro_pending_macro_id = MACRO_REPEAT_PENDING_NONE;
static keypos_t macro_pending_trigger;

__attribute__((weak)) bool macro_repeat_rate_limited(uint32_t last_action_time)
{
    (void)last_action_time;
    return false;
}

__attribute__((weak)) bool macro_lock_acquire(void)
{
    return true;
}

__attribute__((weak)) void macro_lock_release(void)
{
}

static void macro_repeat_save(void)
{
    eeprom_update_block(macro_repeat_configs, (void *)(REPEAT_CONFIG_ADDR + 4), sizeof(macro_repeat_configs));
    eeprom_update_dword((void *)REPEAT_CONFIG_ADDR, REPEAT_CONFIG_MAGIC);
}

static uint8_t macro_repeat_count_get(uint8_t macro_id)
{
    return macro_id < MACRO_REPEAT_COUNT ? macro_repeat_configs[macro_id].repeat_count : 0;
}

static uint8_t macro_repeat_mode_get(uint8_t macro_id)
{
    return macro_repeat_configs[macro_id].mode;
}

static inline bool macro_repeat_active(void)
{
    return macro_latch.remaining != 0;
}

static inline bool macro_player_state_may_emit(void)
{
    return macro_player.state == MACRO_PLAYER_PLAY || macro_player.state == MACRO_PLAYER_PREFIX_KEYCODE ||
           macro_player.state == MACRO_PLAYER_MOUSE_TAP_UP;
}

static inline void macro_player_read_byte(uint16_t offset, uint8_t *out)
{
    dynamic_keymap_macro_get_buffer(offset, 1, out);
}

static bool macro_player_find_start_offset(uint8_t macro_id, uint16_t size, uint16_t *out_start_offset)
{
    if (size == 0) {
        return false;
    }

    uint8_t last = 0;
    macro_player_read_byte((uint16_t)(size - 1), &last);
    if (last != 0) {
        return false;
    }

    uint16_t offset = 0;
    uint8_t seek_remaining = macro_id;
    uint8_t b = 0;

    while (seek_remaining > 0) {
        if (offset >= size) {
            return false;
        }

        macro_player_read_byte(offset, &b);
        offset++;
        if (b == 0) {
            seek_remaining--;
        }
    }

    *out_start_offset = offset;
    return true;
}

static void macro_player_cancel(void)
{
    macro_player.active = false;
    macro_player.finished = false;
    macro_player.state = MACRO_PLAYER_IDLE;
    macro_player.start_offset_valid = false;
}

static void macro_player_start(uint8_t macro_id)
{
    macro_player.active = true;
    macro_player.finished = false;
    macro_player.size = dynamic_keymap_macro_get_buffer_size();
    macro_player.next_at = timer_read32();
    macro_player.prefix_code = 0;
    macro_player.delay_acc = 0;
    macro_player.delay_digits = 0;

    if (macro_player.start_offset_valid) {
        macro_player.state = MACRO_PLAYER_PLAY;
        macro_player.seek_remaining = 0;
        macro_player.offset = macro_player.start_offset;
        return;
    }

    if (macro_player_find_start_offset(macro_id, macro_player.size, &macro_player.start_offset)) {
        macro_player.start_offset_valid = true;
        macro_player.state = MACRO_PLAYER_PLAY;
        macro_player.seek_remaining = 0;
        macro_player.offset = macro_player.start_offset;
        return;
    }

    macro_player.state = MACRO_PLAYER_CHECK_VALID;
    macro_player.seek_remaining = macro_id;
    macro_player.offset = 0;
}

static inline void macro_player_note_action(void)
{
    macro_last_action_time = timer_read32();
}

/* Schedule the next state machine step.
 *
 * Accumulating onto the previous deadline (instead of resetting to "now")
 * keeps the average rate exact: the per-step cost of send_char()/tap_code16()
 * no longer accumulates into the period. If we ever fall a full interval
 * behind - because the transport was throttled, or a step took unusually long -
 * resync to now so we don't try to burst-catch-up. */
static inline void macro_player_schedule_next(uint32_t interval) {
    macro_player.next_at += interval;

    /* next_at is normally in the future, so compare signed: a negative delta
     * means we are still ahead of schedule. Only resync once we are a whole
     * interval behind. */
    if ((int32_t)(timer_read32() - macro_player.next_at) >= (int32_t)interval) {
        macro_player.next_at = timer_read32();
    }
}

static void macro_repeat_reset_runtime(void)
{
    macro_keys_release(&macro_player.keys);
    macro_pending_macro_id = MACRO_REPEAT_PENDING_NONE;
    macro_latch.remaining = 0;
    macro_last_action_time = 0;
    macro_player_cancel();
}

void macro_repeat_config_reset(void)
{
    macro_repeat_stop();
    memset(macro_repeat_configs, 0, sizeof(macro_repeat_configs));
    macro_repeat_save();
}

void macro_repeat_init(void)
{
    if (eeprom_read_dword((void *)REPEAT_CONFIG_ADDR) == REPEAT_CONFIG_MAGIC) {
        eeprom_read_block(macro_repeat_configs, (void *)(REPEAT_CONFIG_ADDR + 4), sizeof(macro_repeat_configs));
    } else {
        /* v3 stored only counts and used toggle semantics. Write the marker last. */
        for (uint8_t i = 0; i < MACRO_REPEAT_COUNT; i++) {
            macro_repeat_configs[i].mode = MACRO_REPEAT_MODE_TOGGLE;
            macro_repeat_configs[i].repeat_count = eeprom_read_byte((uint8_t *)EECONFIG_BASE_MACRO_REPEAT + i);
        }
        macro_repeat_save();
    }
    for (uint8_t i = 0; i < MACRO_REPEAT_COUNT; i++) {
        if (macro_repeat_configs[i].mode > MACRO_REPEAT_MODE_ANY_KEY) {
            macro_repeat_configs[i] = (macro_repeat_config_t){0};
        }
    }
    macro_repeat_reset_runtime();
}

void macro_repeat_raw_hid_rx(uint8_t *data, uint8_t length)
{
    if (!data || length < 3) {
        return;
    }
    uint8_t count = data[2];
    data[2] = 1;
    if (data[1] == MACRO_REPEAT_GET && length >= 5) {
        uint8_t offset = count;
        count = data[3];
        if (5 + count * 2 > length || offset + count > MACRO_REPEAT_COUNT) {
            return;
        }
        data[3] = offset;
        data[4] = count;
        memcpy(data + 5, macro_repeat_configs + offset, count * sizeof(*macro_repeat_configs));
    } else if (data[1] == MACRO_REPEAT_SET && 3 + count * 3 <= length) {
        for (uint8_t i = 0; i < count; i++) {
            const uint8_t *item = data + 3 + i * 3;
            if (item[0] >= MACRO_REPEAT_COUNT || item[1] > MACRO_REPEAT_MODE_ANY_KEY) {
                return;
            }
        }
        for (uint8_t i = 0; i < count; i++) {
            const uint8_t *item = data + 3 + i * 3;
            if ((macro_repeat_active() && item[0] == macro_latch.macro_id) ||
                item[0] == macro_pending_macro_id) {
                macro_repeat_stop();
            }
            macro_repeat_configs[item[0]] = (macro_repeat_config_t){item[1], item[2]};
        }
        macro_repeat_save();
    } else {
        return;
    }
    data[2] = 0;
}

/* On USB, wait before consuming a mouse opcode so blocked transfers never
 * pace the matrix task. */
static bool macro_mouse_ready(uint32_t now)
{
    if (!timer_expired32(now, macro_player.mouse_next_at)) {
        return false;
    }
    return hid_keyboard_in_idle();
}

static void macro_player_step(void)
{
    if (!macro_player.active)
        return;

    uint32_t now = timer_read32();
    if (!timer_expired32(now, macro_player.next_at))
        return;

    if (macro_player.state == MACRO_PLAYER_IDLE)
        return;

    if (macro_player_state_may_emit() && macro_repeat_rate_limited(macro_last_action_time)) {
        return;
    }

    if (macro_player.size == 0) {
        macro_player.state = MACRO_PLAYER_ABORT;
        macro_player.active = false;
        macro_player.finished = true;
        return;
    }

    uint8_t b = 0;

    switch (macro_player.state) {
        case MACRO_PLAYER_CHECK_VALID: {
            uint8_t last = 0;
            macro_player_read_byte((uint16_t)(macro_player.size - 1), &last);
            if (last != 0) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            macro_player.state = MACRO_PLAYER_SEEK;
            return;
        }

        case MACRO_PLAYER_SEEK: {
            if (macro_player.offset >= macro_player.size) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            if (macro_player.seek_remaining == 0) {
                macro_player.start_offset = macro_player.offset;
                macro_player.start_offset_valid = true;
                macro_player.state = MACRO_PLAYER_PLAY;
                return;
            }
            macro_player_read_byte(macro_player.offset, &b);
            macro_player.offset++;
            if (b == 0) {
                macro_player.seek_remaining--;
            }
            return;
        }

        case MACRO_PLAYER_PLAY: {
            if (macro_player.offset >= macro_player.size) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            macro_player_read_byte(macro_player.offset, &b);
            macro_player.offset++;

            if (b == 0) {
                /* An empty slot must not keep an infinite repeat active. */
                macro_player.state = (macro_player.offset - 1 == macro_player.start_offset)
                                         ? MACRO_PLAYER_ABORT : MACRO_PLAYER_DONE;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            if (b == SS_QMK_PREFIX) {
                macro_player.state = MACRO_PLAYER_PREFIX_CODE;
                return;
            }

            send_char((char)b);
            macro_player_note_action();
            macro_player_schedule_next(DYNAMIC_KEYMAP_MACRO_DELAY);
            return;
        }

        case MACRO_PLAYER_PREFIX_CODE: {
            if (macro_player.offset >= macro_player.size) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            macro_player_read_byte(macro_player.offset, &b);
            macro_player.offset++;

            if (b == 0) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            macro_player.prefix_code = b;
            if (b == SS_TAP_CODE || b == SS_DOWN_CODE || b == SS_UP_CODE) {
                macro_player.state = MACRO_PLAYER_PREFIX_KEYCODE;
                return;
            }
            if (b == SS_DELAY_CODE) {
                macro_player.delay_acc = 0;
                macro_player.delay_digits = 0;
                macro_player.state = MACRO_PLAYER_DELAY_PARSE;
                return;
            }

            macro_player.state = MACRO_PLAYER_ABORT;
            macro_player.active = false;
            macro_player.finished = true;
            return;
        }

        case MACRO_PLAYER_PREFIX_KEYCODE: {
            if (macro_player.offset >= macro_player.size) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            macro_player_read_byte(macro_player.offset, &b);
            if (b == 0) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            bool mouse = IS_MOUSE_KEYCODE(b);
            if (mouse && !macro_mouse_ready(now)) {
                return;
            }

            macro_player.offset++;
            macro_player.state = MACRO_PLAYER_PLAY;
            switch (macro_player.prefix_code) {
                case SS_TAP_CODE:
                    if (mouse) {
                        macro_keys_send(&macro_player.keys, b, true);
                        macro_player.mouse_tap_code = b;
                        macro_player.state = MACRO_PLAYER_MOUSE_TAP_UP;
                    } else {
                        tap_code(b);
                    }
                    break;
                case SS_DOWN_CODE:
                case SS_UP_CODE:
                    macro_keys_send(&macro_player.keys, b, macro_player.prefix_code == SS_DOWN_CODE);
                    break;
            }
            macro_player_note_action();
            if (mouse) {
                /* Pace from the report just sent, including after USB stalls. */
                macro_player.mouse_next_at = macro_last_action_time + MACRO_MOUSE_EDGE_INTERVAL_MS;
            }
            macro_player_schedule_next(DYNAMIC_KEYMAP_MACRO_DELAY);
            return;
        }

        case MACRO_PLAYER_MOUSE_TAP_UP: {
            if (macro_mouse_ready(now)) {
                macro_keys_send(&macro_player.keys, macro_player.mouse_tap_code, false);
                macro_player_note_action();
                macro_player.mouse_next_at = macro_last_action_time + MACRO_MOUSE_EDGE_INTERVAL_MS;
                macro_player.state = MACRO_PLAYER_PLAY;
                macro_player_schedule_next(DYNAMIC_KEYMAP_MACRO_DELAY);
            }
            return;
        }

        case MACRO_PLAYER_DELAY_PARSE: {
            if (macro_player.offset >= macro_player.size) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }
            macro_player_read_byte(macro_player.offset, &b);
            macro_player.offset++;

            if (b == 0) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            if (b == '|') {
                macro_player.state = MACRO_PLAYER_PLAY;
                macro_player.next_at = timer_read32() + (uint32_t)macro_player.delay_acc;
                return;
            }

            if (b < '0' || b > '9') {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            if (macro_player.delay_digits >= 4) {
                macro_player.state = MACRO_PLAYER_ABORT;
                macro_player.active = false;
                macro_player.finished = true;
                return;
            }

            macro_player.delay_acc = (uint16_t)(macro_player.delay_acc * 10 + (uint16_t)(b - '0'));
            macro_player.delay_digits++;
            return;
        }

        case MACRO_PLAYER_DONE:
        case MACRO_PLAYER_ABORT:
        default:
            macro_player.active = false;
            macro_player.finished = true;
            return;
    }
}

/* Cancel at the current command boundary, including a scheduled delay. */
void macro_repeat_stop(void)
{
    macro_repeat_reset_runtime();
    macro_lock_release();
}

void macro_repeat_abort(void)
{
    macro_repeat_stop();
}

static void macro_repeat_start(uint8_t macroId, keypos_t trigger)
{
    const macro_repeat_config_t *config = &macro_repeat_configs[macroId];
    macro_latch.trigger = trigger;
    macro_latch.macro_id = macroId;
    macro_latch.mode = config->mode;
    macro_latch.remaining = config->mode == MACRO_REPEAT_MODE_HOLD ? MACRO_REPEAT_INFINITE : config->repeat_count;
    macro_player.mouse_next_at = timer_read32();
    macro_player_start(macroId);
}

bool macro_repeat_process_record(uint16_t keycode, keyrecord_t *record)
{
    keypos_t trigger = record->event.key;
    uint8_t macroId = IS_MACRO_KEYCODE(keycode) ? (uint8_t)(keycode - SK_MACRO_0) : MACRO_REPEAT_PENDING_NONE;
    bool repeating = macro_repeat_count_get(macroId) != MACRO_REPEAT_DISABLED;

    if (!record->event.pressed) {
        /* Resolve releases by physical position even if the keymap changed. */
        if (macro_pending_macro_id != MACRO_REPEAT_PENDING_NONE &&
            macro_repeat_mode_get(macro_pending_macro_id) == MACRO_REPEAT_MODE_HOLD &&
            KEYEQ(trigger, macro_pending_trigger)) {
            macro_pending_macro_id = MACRO_REPEAT_PENDING_NONE;
            return false;
        }
        if (macro_repeat_active() && macro_latch.mode == MACRO_REPEAT_MODE_HOLD &&
            KEYEQ(trigger, macro_latch.trigger)) {
            macro_repeat_stop();
            return false;
        }
        return !repeating;
    }

    if (macro_repeat_active()) {
        if (macroId == macro_latch.macro_id || (repeating && KEYEQ(trigger, macro_latch.trigger)) ||
            (macro_pending_macro_id != MACRO_REPEAT_PENDING_NONE && macroId == macro_pending_macro_id)) {
            macro_repeat_stop();
            return false;
        }

        if (repeating) {
            macro_pending_macro_id = macroId;
            macro_pending_trigger = trigger;
            return false;
        }

        if (macro_latch.mode == MACRO_REPEAT_MODE_ANY_KEY) {
            /* Release macro keys before the ordinary event follows its normal path. */
            macro_repeat_stop();
        }
    }

    if (!repeating) {
        return true;
    }
    if (macro_lock_acquire()) {
        macro_repeat_start(macroId, trigger);
    }
    return false;
}

void macro_repeat_task(void)
{
    if (!macro_repeat_active()) {
        return;
    }

    macro_player_step();
    if (!macro_player.finished) {
        return;
    }

    /* A missing UP, including after malformed data, must not outlive a pass. */
    macro_keys_release(&macro_player.keys);
    if (macro_pending_macro_id != MACRO_REPEAT_PENDING_NONE) {
        uint8_t pending = macro_pending_macro_id;
        keypos_t trigger = macro_pending_trigger;
        macro_repeat_reset_runtime();
        macro_repeat_start(pending, trigger);
        return;
    }

    if (macro_latch.remaining != MACRO_REPEAT_INFINITE) {
        macro_latch.remaining--;
    }
    if (macro_player.state == MACRO_PLAYER_ABORT || !macro_repeat_active()) {
        macro_repeat_stop();
    } else {
        macro_player_start(macro_latch.macro_id);
    }
}


#else

void macro_repeat_init(void)
{
}
void macro_repeat_config_reset(void)
{
}
void macro_repeat_task(void)
{
}
void macro_repeat_stop(void)
{
}

void macro_repeat_abort(void)
{
}
void macro_repeat_raw_hid_rx(uint8_t *data, uint8_t length)
{
    (void)length;
    data[0] = 0xFF;
    data[2] = 1;
}

bool macro_repeat_process_record(uint16_t keycode, keyrecord_t *record)
{
    (void)keycode;
    (void)record;
    return true;
}

__attribute__((weak)) bool macro_repeat_rate_limited(uint32_t last_action_time)
{
    (void)last_action_time;
    return false;
}

#endif
