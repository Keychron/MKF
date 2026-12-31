/* Copyright 2024 @ Keychron (https://www.keychron.com)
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

#include "config.h"

#ifdef REPEAT_KEY_ENABLE

#include "matrix.h"
#include "analog_matrix.h"
#include "profile.h"
#include "timer.h"
#include "action.h"
#include "action_layer.h"
#include "dynamic_keymap.h"

// Dynamic key repeat related
#define DKR_FIRST_TAP         0x80
#define DKR_MIN_FREQ          1
#define DKR_MAX_FREQ          100
#define DKR_FREQ_RANGE_MARGIN 3
#define DKR_TAP_DELAY         1
#define REPEAT_KEY_LIST_MAX   20
#define REPEAT_INVALID_IDX    0xFF

extern switch_param_t switch_data[];
extern bool regular_trigger_action(analog_key_t *key);

matrix_row_t repeat_matrix[MATRIX_ROWS] = {0};

typedef struct {
    analog_key_t *key;
    uint8_t freq;
    uint16_t period_ms; // Turbo only: fixed tap period from the global ms setting; 0 uses freq
    uint32_t last_time;
    uint16_t keycode;
    bool suppress;
} repeat_state_t;

static repeat_state_t repeat_key_list[REPEAT_KEY_LIST_MAX];
uint8_t repeat_key_list_count = 0;
static uint8_t repeat_active_count = 0;

#ifdef DKR_ENABLE
__attribute__((weak)) bool analog_matrix_dkr_lock_acquire(void)
{
    return true;
}

__attribute__((weak)) void analog_matrix_dkr_lock_release(void)
{
}
#endif

#ifdef TURBO_ENABLE
__attribute__((weak)) bool analog_matrix_turbo_lock_acquire(void)
{
    return true;
}

__attribute__((weak)) void analog_matrix_turbo_lock_release(void)
{
}
#endif

static inline bool analog_matrix_repeat_lock_acquire(uint8_t mode)
{
    (void)mode;
#ifdef TURBO_ENABLE
    if (mode == AKM_TURBO)
        return analog_matrix_turbo_lock_acquire();
#endif
#ifdef DKR_ENABLE
    return analog_matrix_dkr_lock_acquire();
#else
    return true;
#endif
}

static inline void analog_matrix_repeat_lock_release(uint8_t mode)
{
    (void)mode;
#ifdef TURBO_ENABLE
    if (mode == AKM_TURBO) {
        analog_matrix_turbo_lock_release();
        return;
    }
#endif
#ifdef DKR_ENABLE
    analog_matrix_dkr_lock_release();
#endif
}

repeat_state_t *repeat_get_state(analog_key_t *key)
{
    uint16_t idx = key->repeat_idx;

    if (idx < repeat_key_list_count && repeat_key_list[idx].key == key) {
        return &repeat_key_list[idx];
    }

    for (uint8_t i = 0; i < repeat_key_list_count; i++) {
        if (repeat_key_list[i].key == key) {
            key->repeat_idx = i;
            return &repeat_key_list[i];
        }
    }

    key->repeat_idx = REPEAT_INVALID_IDX;
    return NULL;
}

void repeat_key_list_add(analog_key_t *key)
{
    uint16_t idx = key->repeat_idx;
    if (idx < repeat_key_list_count && repeat_key_list[idx].key == key) {
        return;
    }

    for (uint8_t i = 0; i < repeat_key_list_count; i++) {
        if (repeat_key_list[i].key == key) {
            key->repeat_idx = i;
            return;
        }
    }

    if (repeat_key_list_count < REPEAT_KEY_LIST_MAX) {
        idx = repeat_key_list_count;
        repeat_state_t *state = &repeat_key_list[repeat_key_list_count++];
        state->key = key;
        state->freq = 0;
        state->period_ms = 0;
        state->last_time = 0;
        state->keycode = 0;
        state->suppress = false;
        key->repeat_idx = idx;
        return;
    }

    key->repeat_idx = REPEAT_INVALID_IDX;
}

void repeat_state_init(analog_key_t *key)
{
    repeat_state_t *state = repeat_get_state(key);
    if (state) {
        state->freq = 0;
        state->period_ms = 0;
        state->keycode = 0;
        state->last_time = 0;
        state->suppress = false;
    }
}

void repeat_key_list_remove(uint8_t row, uint8_t col)
{
    for (uint8_t i = 0; i < repeat_key_list_count; i++) {
        if (repeat_key_list[i].key->r == row && repeat_key_list[i].key->c == col) {
            repeat_key_list[i].key->repeat_idx = REPEAT_INVALID_IDX;
            for (uint8_t j = i; j < repeat_key_list_count - 1; j++) {
                repeat_key_list[j] = repeat_key_list[j + 1];
                repeat_key_list[j].key->repeat_idx = j;
            }
            repeat_key_list_count--;
            break;
        }
    }
}

static inline void clear_repeat_state(analog_key_t *key, repeat_state_t *state)
{
    if (repeat_matrix[key->r] & (0x01 << key->c)) {
        repeat_matrix[key->r] &= ~(0x01 << key->c);
        if (repeat_active_count)
            repeat_active_count--;
        if (!repeat_active_count) {
            analog_matrix_repeat_lock_release(key->mode);
        }
    }

    state->freq = 0;
    state->period_ms = 0;
    state->keycode = 0;
    state->last_time = 0;
}

void dkr_clear_key_runtime(analog_key_t *key, uint8_t row, uint8_t col)
{
    repeat_state_t *state = repeat_get_state(key);
    matrix_row_t key_mask = (matrix_row_t)(0x01U << col);

    if (state) {
        clear_repeat_state(key, state);
        state->suppress = false;
    } else if (repeat_matrix[row] & key_mask) {
        repeat_matrix[row] &= ~key_mask;
        if (repeat_active_count)
            repeat_active_count--;
        if (!repeat_active_count) {
            analog_matrix_repeat_lock_release(key->mode);
        }
    }

    repeat_key_list_remove(row, col);
}

static bool repeat_action(analog_key_t *key, repeat_state_t *state, uint8_t freq)
{
    keypos_t keypos = {.row = key->r, .col = key->c};
    uint16_t keycode = dynamic_keymap_get_keycode(layer_switch_get_layer(keypos), keypos.row, keypos.col);

    bool is_basic = IS_BASIC_KEYCODE(keycode) || IS_MODIFIER_KEYCODE(keycode) || IS_MOUSE_KEYCODE(keycode);

    if (!is_basic) {
        /* repeat -> non-basic layer switch: clear state and suppress until release. */
        if (state->freq != 0 || (repeat_matrix[key->r] & (0x01 << key->c))) {
            clear_repeat_state(key, state);
            state->suppress = true;
        }

        if (state->suppress) {
            if (key->travel == 0 || key->travel < key->regular.deactn_pt) {
                state->suppress = false;
                key->state = AKS_REGULAR_RELEASED;
            }
            return false;
        }

        return regular_trigger_action(key);
    }

    if (state->suppress) {
        if (key->travel == 0 || key->travel < key->regular.deactn_pt) {
            state->suppress = false;
            key->state = AKS_REGULAR_RELEASED;
        }
        return false;
    }

    /* Layer switched from non-basic to basic while held; wait until release. */
    if (key->state == AKS_REGULAR_PRESSED && state->freq == 0)
        return regular_trigger_action(key);

    if (key->travel >= key->regular.actn_pt) {
        if (state->freq == 0) {
            if (!analog_matrix_repeat_lock_acquire(key->mode)) {
                state->suppress = true;
                return false;
            }

            state->last_time = timer_read32();
            /* TURBO starts continuous repeat immediately; DKR waits 500ms after the first tap. */
#ifdef TURBO_ENABLE
            state->freq = (key->mode == AKM_TURBO) ? freq : (DKR_FIRST_TAP | freq);
#else
            state->freq = DKR_FIRST_TAP | freq;
#endif
            state->keycode = keycode;
            repeat_matrix[key->r] |= (0x01 << key->c);
            repeat_active_count++;

            /* Perform the first tap synchronously (mirrors upstream tap_code16_delay). */
            register_code((uint8_t)state->keycode);
            unregister_code((uint8_t)state->keycode);
        } else {
            if (freq == 0) {
                clear_repeat_state(key, state);
                return false;
            }

            /* Update frequency, preserving the FIRST_TAP marker for DKR. */
            state->freq = (state->freq & DKR_FIRST_TAP) | freq;
        }
    } else if (key->travel < key->regular.deactn_pt) {
        /* Use deactn_pt (release threshold with hysteresis) instead of actn_pt to
         * avoid clearing repeat state on tiny travel jitter around the actuation
         * boundary, which would otherwise re-trigger the first-tap path next scan
         * and produce a burst of taps at the moment of trigger. */
        clear_repeat_state(key, state);
    }

    return false;
}

#ifdef DKR_ENABLE
bool dkr_action(analog_key_t *key)
{
    repeat_state_t *state = repeat_get_state(key);
    if (!state)
        return false;

    keypos_t keypos = {.row = key->r, .col = key->c};
    uint16_t keycode = dynamic_keymap_get_keycode(layer_switch_get_layer(keypos), keypos.row, keypos.col);
    (void)keycode;

    if (key->travel < key->regular.deactn_pt) {
        return repeat_action(key, state, 0);
    }

    /* Calculate frequency based on the position between actuation point and travel.
     * All intermediate values use uint16_t to avoid overflow in 005 mode
     * where native travel units (0.001mm) exceed uint8_t range. */
    uint16_t actn_pt_unit = key->regular.actn_pt / TRAVEL_SCALE;
    uint16_t travel_unit = key->travel / TRAVEL_SCALE;
    uint16_t full_travel = switch_data[switch_index_get()].curve_data.full_travel_unit;
    uint16_t margin = (uint16_t)DKR_FREQ_RANGE_MARGIN * TRAVEL_UNIT_DIVISOR;
    uint16_t range_unit = (full_travel > margin + actn_pt_unit) ? (full_travel - margin - actn_pt_unit) : 1;
    uint16_t depth_unit = (travel_unit > actn_pt_unit) ? (travel_unit - actn_pt_unit) : 0;

    /* Keep depth within the effective repeat range to avoid overshoot. */
    if (depth_unit > range_unit)
        depth_unit = range_unit;

    analog_matrix_profile_t *cur_prof = profile_get_current();
    uint8_t cfg_freq = cur_prof->key_config[key->r][key->c].freq;
    uint8_t freq = (uint32_t)depth_unit * cfg_freq / range_unit;
    /* Floor freq to 1 while past actuation, otherwise small cfg_freq + shallow
     * press would yield freq==0, which makes repeat_action() clear the state
     * and re-enter the FIRST_TAP branch every matrix scan -- producing a
     * machine-gun burst at shallow depths and the (apparently slower) normal
     * periodic taps only after pressing deeper. Mirrors upstream behavior. */
    if (freq == 0 && key->travel >= key->regular.actn_pt)
        freq = 1;

    return repeat_action(key, state, freq);
}
#endif

#ifdef TURBO_ENABLE
bool turbo_action(analog_key_t *key)
{
    repeat_state_t *state = repeat_get_state(key);
    if (!state)
        return false;

    analog_matrix_profile_t *cur_prof = profile_get_current();
    uint8_t freq = cur_prof->key_config[key->r][key->c].freq;
    if (freq < DKR_MIN_FREQ)
        freq = DKR_MIN_FREQ;
    if (freq > DKR_MAX_FREQ)
        freq = DKR_MAX_FREQ;

    state->period_ms = 0;
#ifdef LATCHING_KEY_ENABLE
    /* The global ms period (default 250 ms) overrides the per-key frequency
     * unless it was set to "use per-key CPS". */
    extern bool latching_turbo_global_period_ms(uint16_t * period_ms);
    uint16_t period_ms;
    if (latching_turbo_global_period_ms(&period_ms)) {
        state->period_ms = period_ms;
    }
#endif

    return repeat_action(key, state, freq);
}
#endif

void repeat_task(void)
{
    if (!repeat_active_count)
        return;

    for (uint8_t i = 0; i < repeat_key_list_count; i++) {
        repeat_state_t *state = &repeat_key_list[i];
        analog_key_t *key = state->key;
        uint8_t r = key->r;
        uint8_t c = key->c;
        if (repeat_matrix[r] & (0x01 << c)) {
            if ((state->freq & DKR_FIRST_TAP) == DKR_FIRST_TAP) {
                if (timer_elapsed32(state->last_time) > 500) {
                    state->freq &= 0x7F;
                    state->last_time = timer_read32();
                }
            } else if (state->freq) {
                uint32_t interval = state->period_ms ? state->period_ms : 1000 / state->freq;
                if (timer_elapsed32(state->last_time) <= interval - DKR_TAP_DELAY) {
                    continue;
                }
                state->last_time += interval;
                if (timer_elapsed32(state->last_time) >= interval) {
                    state->last_time = timer_read32();
                }

                if (IS_BASIC_KEYCODE(state->keycode) || IS_MODIFIER_KEYCODE(state->keycode) ||
                    IS_MOUSE_KEYCODE(state->keycode)) {
                    register_code((uint8_t)state->keycode);
                    unregister_code((uint8_t)state->keycode);
                }
            }
        }
    }
}

bool dkr_get_key_state(analog_key_t *key, uint8_t row, uint8_t col)
{
    repeat_state_t *state = repeat_get_state(key);

    if (state && state->freq == 0) {
        keypos_t keypos = {.row = key->r, .col = key->c};
        uint16_t keycode = dynamic_keymap_get_keycode(layer_switch_get_layer(keypos), keypos.row, keypos.col);
        if (!(IS_BASIC_KEYCODE(keycode) || IS_MODIFIER_KEYCODE(keycode) || IS_MOUSE_KEYCODE(keycode))) {
            return (key->state == AKS_REGULAR_PRESSED);
        }
    }
    return false;
}

void dkr_reset_all(void)
{
    memset(repeat_matrix, 0, sizeof(repeat_matrix));
    /* Keep the registered DKR/Turbo key slots; only clear runtime state so the
     * features remain functional after AMC_SET_JOYSTICK_MODE / clear_analog_state. */
    for (uint8_t i = 0; i < repeat_key_list_count; i++) {
        repeat_key_list[i].freq = 0;
        repeat_key_list[i].period_ms = 0;
        repeat_key_list[i].keycode = 0;
        repeat_key_list[i].last_time = 0;
        repeat_key_list[i].suppress = false;
    }
    repeat_active_count = 0;
#ifdef DKR_ENABLE
    analog_matrix_dkr_lock_release();
#endif
#ifdef TURBO_ENABLE
    analog_matrix_turbo_lock_release();
#endif
}

#endif // REPEAT_KEY_ENABLE
