/* Copyright 2025 @ Keychron (https://www.keychron.com)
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
#pragma once

#include "keyboard.h"

typedef enum {
    BL_IDLE = 0,
    BL_WAITING,       // Waiting for Esc+Tab.
    BL_HOLDING,       // Timing the Esc+Tab hold.
    BL_AWAIT_CONFIRM, // Waiting for the second host request.
    BL_CONFIRMED,     // Host confirmation received.
    BL_TIMEOUT,       // Confirmation timed out.
    BL_EXCEEDED       // Request limit reached.
} bl_state_t;

void bootloader_confirm_start(void);
void bootloader_confirm_scan(void);
void bootloader_confirm_event(bl_state_t state);
bool bootloader_confirm_block_key(keyrecord_t *record);
void bootloader_confirm_rx(uint8_t *data, uint8_t length);
