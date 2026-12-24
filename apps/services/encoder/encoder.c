/*
 * Copyright 2018 Jack Humbert <jack.humb@gmail.com>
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

#define DBG_TAG "svc encoder"

#include <string.h>

#include "log.h"
#include "config.h"
#include "keyboard.h"
#include "encoder_driver.h"
#include "encoder.h"
#include "action.h"
#include "timer.h"
#include "util.h"

#if (NUM_ENCODERS > 0)

bool debug_encoder_print;

static const int8_t encoder_LUT[] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
static uint8_t encoder_resolutions[NUM_ENCODERS] = ENCODER_RESOLUTIONS;
static uint8_t encoder_state[NUM_ENCODERS] = {0};
static int8_t encoder_pulses[NUM_ENCODERS] = {0};
static uint8_t encoder_value[NUM_ENCODERS] = {0};

__attribute__((weak)) bool encoder_update_kb(uint8_t index, bool clockwise)
{
    (void)index;
    (void)clockwise;
    return false;
}

static void encoder_print_task(uint8_t index, bool clockwise)
{
    (void)index;
    (void)clockwise;
    if (!debug_encoder_print) {
        return;
    }

    LOG_RF("encoder[%d] %s\r\n", index, (clockwise == ENCODER_COUNTER_CLOCKWISE) ? "ccw" : "cw");
}

void encoder_init(void)
{
    debug_encoder_print = false;

    encoder_driver_init();
    memset(encoder_value, 0, sizeof(encoder_value));
    memset(encoder_state, 0, sizeof(encoder_state));
    memset(encoder_pulses, 0, sizeof(encoder_pulses));
    wait_ms(1);
    for (uint8_t i = 0; i < NUM_ENCODERS; i++) {
        encoder_state[i] = (encoder_driver_get_a(i) << 0) | (encoder_driver_get_b(i) << 1);
    }

    LOG_I("initialize\r\n");
}

static void encoder_exec_mapping(uint8_t index, bool clockwise)
{
    action_exec(clockwise ? MAKE_ENCODER_CW_EVENT(index, true) : MAKE_ENCODER_CCW_EVENT(index, true));
    action_exec(clockwise ? MAKE_ENCODER_CW_EVENT(index, false) : MAKE_ENCODER_CCW_EVENT(index, false));
}

static bool encoder_update(uint8_t index, uint8_t state)
{
    bool changed = false;
    uint8_t i = index;

    const uint8_t resolution = encoder_resolutions[i];

    encoder_pulses[i] += encoder_LUT[state & 0xF];

#ifdef ENCODER_DEFAULT_POS
    if ((encoder_pulses[i] >= resolution) || (encoder_pulses[i] <= -resolution) ||
        ((state & 0x3) == ENCODER_DEFAULT_POS)) {
        if (encoder_pulses[i] >= 1) {
#else
    if (encoder_pulses[i] >= resolution) {
#endif

            encoder_value[index]++;
            changed = true;
            encoder_print_task(index, ENCODER_COUNTER_CLOCKWISE);
            if (!encoder_update_kb(index, ENCODER_COUNTER_CLOCKWISE)) {
                encoder_exec_mapping(index, ENCODER_COUNTER_CLOCKWISE);
            }
        }

#ifdef ENCODER_DEFAULT_POS
        if (encoder_pulses[i] <= -1) {
#else
    if (encoder_pulses[i] <= -resolution) {
#endif
            encoder_value[index]--;
            changed = true;
            encoder_print_task(index, ENCODER_CLOCKWISE);
            if (!encoder_update_kb(index, ENCODER_CLOCKWISE)) {
                encoder_exec_mapping(index, ENCODER_CLOCKWISE);
            }
        }

        encoder_pulses[i] %= resolution;
#ifdef ENCODER_DEFAULT_POS
        encoder_pulses[i] = 0;
    }
#endif

    return changed;
}

bool encoder_task(void)
{
    bool activity = false;
    static uint32_t encoder_time[NUM_ENCODERS];
    uint16_t timeout_val = 300;
    for (uint8_t i = 0; i < NUM_ENCODERS; i++) {
        uint8_t new_status = (encoder_driver_get_a(i) << 0) | (encoder_driver_get_b(i) << 1);
        if (new_status == 0x3) {
            if (encoder_resolutions[i] <= 4) {
                timeout_val = 300;
            } else {
                timeout_val = 6000;
            }
            if (timer_elapsed32(encoder_time[i]) > timeout_val) //reset step count when missing knob step
            {
                encoder_time[i] = timer_read32();
                encoder_pulses[i] = 0;
            }
        }
        if ((encoder_state[i] & 0x3) != new_status) {
            /*
             * Treat every quadrature phase transition as input activity.
             * A complete encoder detent may require several transitions, so
             * waiting for encoder_update() to emit a mapped event can miss the
             * user's first movement while USB is suspended.  The mapped event
             * is still emitted only after the configured resolution is met.
             */
            activity = true;
            encoder_time[i] = timer_read32();
            encoder_state[i] <<= 2;
            encoder_state[i] |= new_status;
            encoder_update(i, encoder_state[i]);
        }
    }
    return activity;
}

#endif /* NUM_ENCODERS > 0 */
