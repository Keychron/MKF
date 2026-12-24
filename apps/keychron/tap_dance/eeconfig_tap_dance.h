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

/* eeconfig_tap_dance.h
 * Slot count, record size and EEPROM layout of the tap dance area.
 *
 * The area is a fixed-size slot table: slot index n maps to TD(n), so a slot
 * can be addressed directly by index without keeping a length/count field.
 * An empty slot is a record whose tap_kc is 0 (all bytes zero).
 *
 * This header is reachable from config.h chains that get force-included into
 * assembler sources, so it must stay macro-only (no typedefs, no includes).
 * The record type lives in keychron_tap_dance.h.
 */

#pragma once

#ifndef TAP_DANCE_SLOT_COUNT
#    define TAP_DANCE_SLOT_COUNT 20
#endif

/* Tapping term (ms): default value and the accepted range.
 * Each slot carries its own term; a slot whose term is 0 uses the default. */
#define TAP_DANCE_TERM_DEFAULT 200
#define TAP_DANCE_TERM_MIN 50
#define TAP_DANCE_TERM_MAX 1000

/* Record size: layer(1) + row(1) + col(1) + tap_kc(2) + double_kc(2) + hold_kc(2)
 * + term(2).
 * Plain byte fields, no bit packing, so a host can copy a record as-is. */
#define SIZE_OF_TAP_DANCE_CONFIG_T 11

#define EECONFIG_SIZE_TAP_DANCE (TAP_DANCE_SLOT_COUNT * SIZE_OF_TAP_DANCE_CONFIG_T)

/* Records per raw HID frame: 5 + 2 * 11 = 27 for GET and 4 + 2 * 11 = 26 for SET,
 * both fit in a 32 byte report. */
#define TAP_DANCE_CFG_GET_MAX 2
#define TAP_DANCE_CFG_SET_MAX 2
