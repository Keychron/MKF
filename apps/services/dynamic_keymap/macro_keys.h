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

/* Track explicit DOWN commands by one VIA macro playback. */
#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "action.h"

typedef struct {
    uint8_t down[32]; /* One bit per byte-sized send-string keycode. */
} MacroKeys;

/* Track each press so a stop can release keyboard and mouse reports alike. */
static inline void macro_keys_send(MacroKeys *keys, uint8_t code, bool pressed)
{
    uint8_t mask = 1U << (code & 7);
    if (pressed) {
        keys->down[code >> 3] |= mask;
        register_code(code);
    } else {
        keys->down[code >> 3] &= (uint8_t)~mask;
        unregister_code(code);
    }
}

/* Send releases only for DOWN commands still outstanding in this playback. */
static inline void macro_keys_release(MacroKeys *keys)
{
    for (uint8_t byte = 0; byte < sizeof(keys->down); byte++) {
        uint8_t pending = keys->down[byte];
        for (uint8_t bit = 0; pending; bit++, pending >>= 1) {
            if (pending & 1) {
                macro_keys_send(keys, byte * 8 + bit, false);
            }
        }
    }
}
