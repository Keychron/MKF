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

/**
 * @file keymap.h
 * @brief Compiled key and encoder maps for the selected keyboard layout.
 */

#pragma once

#include <stdint.h>
#include "config.h"

// Keep user-defined tables consistent with the EEPROM reset code.
extern const uint16_t keymaps[KEYMAP_LAYER_COUNT][MATRIX_ROWS][MATRIX_COLS];
extern const uint16_t encodermaps[KEYMAP_LAYER_COUNT][NUM_ENCODERS][2];
