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

#include "hardware_id.h"
#include "hpm_romapi.h"

#define UUID_ADDR_START (88U)
#define UUID_ADDR_END   (91U)

__attribute__((weak)) hardware_id_t get_hardware_id(void)
{
    hardware_id_t id = {0};
    uint32_t index = 0;

    for (uint32_t i = UUID_ADDR_START; i <= UUID_ADDR_END; i++) {
        id.data[index++] = ROM_API_TABLE_ROOT->otp_driver_if->read_from_shadow(i);
    }
    id.length = 16;
    return id;
}
