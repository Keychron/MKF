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

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "action.h"
#include "eeconfig_tap_dance.h"

/* Slot record, SIZE_OF_TAP_DANCE_CONFIG_T bytes, packed with no padding.
 * An empty slot is an all-zero record, which is also what a host sends to
 * clear a slot: tap_kc == 0 means the slot is unused.
 * term == 0 means the slot uses TAP_DANCE_TERM_DEFAULT. */
typedef struct __attribute__((__packed__)) {
    uint8_t  layer;
    uint8_t  row;
    uint8_t  col;
    uint16_t tap_kc;    /* single tap, 0 = slot is empty */
    uint16_t double_kc; /* double tap, 0 = use tap_kc */
    uint16_t hold_kc;   /* hold, 0 = hold tap_kc */
    uint16_t term;      /* tapping term in ms, 0 = TAP_DANCE_TERM_DEFAULT */
} tap_dance_config_t;

/* Reset the area to defaults (called from eeconfig_init_kb_datablock()). */
void tap_dance_config_reset(void);

/* Load the configuration from EEPROM and validate it. */
void tap_dance_init(void);

/* Raw HID MISC command group handler. */
void tap_dance_rx(uint8_t *data, uint8_t length);

uint16_t tap_dance_keycode(uint8_t layer, keypos_t key);
bool tap_dance_process(uint16_t keycode, keyrecord_t *record);
void tap_dance_task(void);
void tap_dance_clear(void);
