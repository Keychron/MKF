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

#include "analog_matrix.h"
#include "kb_log.h"
#define RT_DEBUG_LOG  0

#if RT_DEBUG_LOG
#define RT_LOG(...)  KB_LOG(__VA_ARGS__)
#else
#define RT_LOG(...)  ((void)0)
#endif

/* Let the RT peak (pressed) or trough (released) follow the key at this rate,
 * so slow sensor or mechanical drift is not accumulated into an RT reversal.
 * Decay uses the position held during the elapsed interval. */
#ifndef KB_RT_PEAK_DECAY_UM_PER_S
#define KB_RT_PEAK_DECAY_UM_PER_S 0
#endif
/* TRAVEL_UNIT_DIVISOR is the number of travel units in 0.1 mm. */
#define RT_PEAK_DECAY_UNITS_PER_S (KB_RT_PEAK_DECAY_UM_PER_S * TRAVEL_UNIT_DIVISOR * TRAVEL_SCALE / 100)

#if RT_PEAK_DECAY_UNITS_PER_S > 0
#include "timer.h"

#define RT_PEAK_DECAY_MS_PER_UNIT ((1000U + RT_PEAK_DECAY_UNITS_PER_S / 2U) / RT_PEAK_DECAY_UNITS_PER_S)
#if RT_PEAK_DECAY_MS_PER_UNIT == 0
#error "KB_RT_PEAK_DECAY_UM_PER_S is too large"
#endif

static uint32_t rt_decay_ms[MATRIX_ROWS][MATRIX_COLS];

static uint16_t rt_previous_travel[MATRIX_ROWS][MATRIX_COLS];

static void rt_peak_decay(analog_key_t *key)
{
    uint32_t *last = &rt_decay_ms[key->r][key->c];
    /* The ADC gate may suppress identical samples for seconds. Do not
     * spend that idle time cancelling the first deliberate reversal. */
    const uint16_t previous = rt_previous_travel[key->r][key->c];
    rt_previous_travel[key->r][key->c] = key->travel;
    const uint32_t now = timer_read32();
    const bool pressed = key->state == AKS_REGULAR_PRESSED || key->state == AKS_RAPID_PRESSED;

    if (!pressed && key->state != AKS_RAPID_RELEASED) {
        *last = now;
        return;
    }

    const uint32_t units = (now - *last) / RT_PEAK_DECAY_MS_PER_UNIT;
    if (units == 0U) {
        return;
    }
    /* Keep the sub-unit remainder for the next call. */
    *last += units * RT_PEAK_DECAY_MS_PER_UNIT;

    if (pressed) {
        uint32_t peak = key->rapid.actn_pt > units ? key->rapid.actn_pt - units : 0U;
        if (peak < previous) {
            peak = previous;
        }
        if (peak < key->rapid.actn_pt) {
            key->rapid.actn_pt = (uint16_t)peak;
            key->rapid.deactn_pt = peak > key->rpd_trig_sen_rls ? (uint16_t)(peak - key->rpd_trig_sen_rls) : 0U;
        }
    } else {
        uint32_t trough = (uint32_t)key->rapid.deactn_pt + units;
        if (trough > previous) {
            trough = previous;
        }
        if (trough > key->rapid.deactn_pt) {
            uint8_t idx = switch_index_get();
            uint32_t limit = (uint32_t)(switch_data[idx].curve_data.full_travel_unit -
                                        switch_data[idx].curve_data.btm_dead_travel) *
                             TRAVEL_SCALE;
            uint32_t actn = trough + key->rpd_trig_sen;
            key->rapid.deactn_pt = (uint16_t)trough;
            key->rapid.actn_pt = (uint16_t)(actn > limit ? limit : actn);
        }
    }
}
#endif

bool rapid_trigger_action(analog_key_t *key)
{
    bool changed = false;
    int8_t update_rapid_pts = 0;

#if RT_PEAK_DECAY_UNITS_PER_S > 0
    rt_peak_decay(key);
#endif
    switch (key->state) {
        case AKS_REGULAR_RELEASED:
            // Chick first actuation
            if (key->travel >= key->regular.actn_pt) {
                key->state = AKS_REGULAR_PRESSED;
                changed = true;
                RT_LOG("RT+[%d,%d] ADC:%u\n", key->r, key->c, (unsigned)key->value);
                // First update rapid trigger point
                update_rapid_pts = 1;
            }
            break;

        case AKS_REGULAR_PRESSED:
            // Key releasing
            if (key->travel <= key->regular.deactn_pt) {
                key->state = AKS_REGULAR_RELEASED;
                changed = true;
            } else if (key->travel <= key->rapid.deactn_pt) {
                key->state = AKS_RAPID_RELEASED;
                changed = true;
                update_rapid_pts = -1;
            }
            // Continue pressing
            else if (key->travel > key->rapid.actn_pt) {
                update_rapid_pts = 1;
            }
            break;

        case AKS_RAPID_RELEASED:
            // Continue releasing
            if (key->travel <= key->regular.deactn_pt) {
                key->state = AKS_REGULAR_RELEASED;
            }
            // Press again (block re-press in bottom dead zone to prevent jitter)
            else if (key->travel >= key->rapid.actn_pt && key->travel >= key->regular.actn_pt) {
                key->state = AKS_RAPID_PRESSED;
                changed = true;
                RT_LOG("RT+[%d,%d] ADC:%u\n", key->r, key->c, (unsigned)key->value);
                update_rapid_pts = 1;
            } else if (key->travel < key->rapid.deactn_pt) {
                update_rapid_pts = -1;
            }
            break;

        case AKS_RAPID_PRESSED:
            // Key releasing
            //if (key->travel > FULL_TRAVEL_UNIT * TRAVEL_SCALE) {
            //    break;
            //}
            if (key->travel <= key->regular.deactn_pt) {
                key->state = AKS_REGULAR_RELEASED;
                changed = true;
            } else if (key->travel <= key->rapid.deactn_pt) {
                key->state = AKS_RAPID_RELEASED;
                changed = true;
                update_rapid_pts = -1;
            }
            // Continue pressing
            else if (key->travel > key->rapid.actn_pt) {
                update_rapid_pts = 1;
            }
            break;

        default:
            break;
    }

    if (update_rapid_pts) {
        if (update_rapid_pts > 0) {
            key->rapid.deactn_pt = key->travel - key->rpd_trig_sen_rls > 0 ? key->travel - key->rpd_trig_sen_rls : 0;
            key->rapid.actn_pt = key->travel;
        } else {
            key->rapid.deactn_pt = key->travel;
            key->rapid.actn_pt = key->travel + key->rpd_trig_sen;
            uint8_t idx = switch_index_get();
            if (key->rapid.actn_pt >
                (switch_data[idx].curve_data.full_travel_unit - switch_data[idx].curve_data.btm_dead_travel) *
                    TRAVEL_SCALE) {
                key->rapid.actn_pt =
                    (switch_data[idx].curve_data.full_travel_unit - switch_data[idx].curve_data.btm_dead_travel) *
                    TRAVEL_SCALE;
            }
        }
    }

    return changed;
}
