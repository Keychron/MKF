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

#include "../analog_matrix/xinput_keycodes.h"
#include "../analog_matrix/analog_matrix_type.h"
#include "stdint.h"
#include "led_map.h"

uint8_t profile_gobal_mode[PROFILE_COUNT] = {
#if PROFILE_COUNT > 0
    AKM_REGULAR,
#endif
#if PROFILE_COUNT > 1
    AKM_RAPID,
#endif
#if PROFILE_COUNT > 2
    AKM_RAPID,
#endif
};

// clang-format off
const uint16_t default_profiles[PROFILE_COUNT][MATRIX_ROWS][MATRIX_COLS] = {
#if PROFILE_COUNT > 0
    [0] = KB_DEFAULT_PROFILE_0
#endif
#if PROFILE_COUNT > 1
    [1] = KB_DEFAULT_PROFILE_1
#endif
#if PROFILE_COUNT > 2
    [2] = KB_DEFAULT_PROFILE_2
#endif
};
