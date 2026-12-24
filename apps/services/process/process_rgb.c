/* Copyright 2019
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
#include "process_rgb.h"
#include "rgb_matrix.h"

typedef void (*rgb_func_pointer)(void);

/**
 * Wrapper for inc/dec rgb keycode
 *
 * noinline to optimise for firmware size not speed (not in hot path)
 */
static void __attribute__((noinline)) handleKeycodeRGB(const uint8_t is_shifted, const rgb_func_pointer inc_func,
                                                       const rgb_func_pointer dec_func)
{
    if (is_shifted) {
        dec_func();
    } else {
        inc_func();
    }
}

/**
 * Wrapper for animation mode
 *   - if not in animation family -> jump to that animation
 *   - otherwise -> wrap round animation speed
 *
 * noinline to optimise for firmware size not speed (not in hot path)
 */
static void __attribute__((noinline, unused)) handleKeycodeRGBMode(const uint8_t start, const uint8_t end)
{
    if ((start <= rgblight_get_mode()) && (rgblight_get_mode() < end)) {
        rgblight_step();
    } else {
        rgblight_mode(start);
    }
}

/**
 * Handle keycodes for both rgblight and rgbmatrix
 */
bool process_rgb(const uint16_t keycode, const keyrecord_t *record)
{
    // need to trigger on key-up for edge-case issue
    extern bool process_record_keychron_rgb(uint16_t keycode, const keyrecord_t *record);
    if (!process_record_keychron_rgb(keycode, record)) {
        return false;
    }
    if (record->event.pressed) {
        uint8_t shifted = action_get_mods() & MOD_MASK_SHIFT;
        switch (keycode) {
            case RGB_TOG:
                rgb_matrix_toggle();
                return false;

            case RGB_MODE_FORWARD:
                handleKeycodeRGB(shifted, rgb_matrix_step, rgb_matrix_step_reverse);
                return false;

            case RGB_MODE_REVERSE:
                handleKeycodeRGB(shifted, rgb_matrix_step_reverse, rgb_matrix_step);
                return false;

            case RGB_HUI:
                handleKeycodeRGB(shifted, rgb_matrix_increase_hue, rgb_matrix_decrease_hue);
                return false;

            case RGB_HUD:
                handleKeycodeRGB(shifted, rgb_matrix_decrease_hue, rgb_matrix_increase_hue);
                return false;

            case RGB_SAI:
                handleKeycodeRGB(shifted, rgb_matrix_increase_sat, rgb_matrix_decrease_sat);
                return false;

            case RGB_SAD:
                handleKeycodeRGB(shifted, rgb_matrix_decrease_sat, rgb_matrix_increase_sat);
                return false;

            case RGB_VAI:
                handleKeycodeRGB(shifted, rgb_matrix_increase_val, rgb_matrix_decrease_val);
                return false;

            case RGB_VAD:
                handleKeycodeRGB(shifted, rgb_matrix_decrease_val, rgb_matrix_increase_val);
                return false;

            case RGB_SPI:
                handleKeycodeRGB(shifted, rgb_matrix_increase_speed, rgb_matrix_decrease_speed);
                return false;

            case RGB_SPD:
                handleKeycodeRGB(shifted, rgb_matrix_decrease_speed, rgb_matrix_increase_speed);
                return false;

            case RGB_MODE_PLAIN:
                rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
                return false;

            case RGB_MODE_BREATHE:
#if defined(ENABLE_RGB_MATRIX_BREATHING)
                rgb_matrix_mode(RGB_MATRIX_BREATHING);
#endif
                return false;

            case RGB_MODE_RAINBOW:
#if defined(ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT)
                rgb_matrix_mode(RGB_MATRIX_CYCLE_LEFT_RIGHT);
#endif
                return false;

            case RGB_MODE_SWIRL:
#if defined(ENABLE_RGB_MATRIX_CYCLE_PINWHEEL)
                rgb_matrix_mode(RGB_MATRIX_CYCLE_PINWHEEL);
#endif
                return false;

            case RGB_MODE_SNAKE:
                return false;

            case RGB_MODE_KNIGHT:
                return false;

            case RGB_MODE_XMAS:
                return false;

            case RGB_MODE_GRADIENT:
                return false;

            case RGB_MODE_RGBTEST:
                return false;

            case RGB_MODE_TWINKLE:
                return false;
        }
    }

    return true;
}
