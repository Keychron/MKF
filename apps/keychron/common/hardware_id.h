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

#pragma once
#include <stdint.h>

/**
 * @brief Hardware unique ID structure.
 *
 * @note Ensure this is sized to cover all hardware scenarios.
 */
typedef struct hardware_id_t {
    uint32_t data[4]; /**< Hardware unique ID bytes (up to 16 bytes) */
    uint8_t length;   /**< Number of valid bytes in data */
} hardware_id_t;

/**
 * @brief Query the device's unique hardware ID.
 *
 * @return hardware_id_t containing the UUID and its valid byte length.
 */
hardware_id_t get_hardware_id(void);
