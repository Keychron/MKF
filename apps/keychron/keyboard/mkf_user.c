/* Copyright 2025 @ Keychron (https://www.keychron.com)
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

#include "mkf_user.h"

__attribute__((weak)) void keyboard_post_init_user(void) {}
__attribute__((weak)) void housekeeping_task_user(void) {}
__attribute__((weak)) void eeconfig_init_user(void) {}

__attribute__((weak)) bool process_record_user(uint16_t keycode, keyrecord_t *record)
{
    return true;
}

__attribute__((weak)) void post_process_record_user(uint16_t keycode, keyrecord_t *record) {}

__attribute__((weak)) layer_state_t layer_state_set_user(layer_state_t state)
{
    return state;
}
