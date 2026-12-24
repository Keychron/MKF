/* Copyright 2020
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

#include "process_grave_esc.h"
#include "keycode.h"

/* Release the same code that was pressed even if Shift/GUI changed meanwhile. */
static bool grave_esc_was_shifted = false;

bool process_grave_esc(uint16_t keycode, keyrecord_t *record)
{
    if (keycode != SK_GRAVE_ESCAPE) {
        return true;
    }

    const uint8_t mods = action_get_mods();
    bool shifted = (mods & MOD_MASK_SG) != 0;

#ifdef GRAVE_ESC_ALT_OVERRIDE
    if (mods & MOD_MASK_ALT) {
        shifted = false;
    }
#endif
#ifdef GRAVE_ESC_CTRL_OVERRIDE
    if (mods & MOD_MASK_CTRL) {
        shifted = false;
    }
#endif
#ifdef GRAVE_ESC_GUI_OVERRIDE
    if (mods & MOD_MASK_GUI) {
        shifted = false;
    }
#endif
#ifdef GRAVE_ESC_SHIFT_OVERRIDE
    if (mods & MOD_MASK_SHIFT) {
        shifted = false;
    }
#endif

    if (record->event.pressed) {
        grave_esc_was_shifted = shifted;
        register_code(shifted ? KC_GRAVE : KC_ESCAPE);
    } else {
        unregister_code(grave_esc_was_shifted ? KC_GRAVE : KC_ESCAPE);
    }
    return false;
}
