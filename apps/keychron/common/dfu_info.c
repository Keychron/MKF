/* Copyright 2024 ~ 2025 @ Keychron (https://www.keychron.com)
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

#include <string.h>
#include <stdint.h>
#include "keychron_raw_hid.h"

enum {
    DFU_INFO_CHIP = 1,
    DFU_INFO_TYPE,
    DFU_INFO_NAME,
    DFU_INFO_TRIGGER,
    DFU_INFO_MAX,
};

enum {
    BL_TRIGGER_ESC_TAB = 1,
    BL_TRIGGER_SPLIT_RIGHT,
    BL_TRIGGER_NUMPAD,
    // Add more custom triggers if needed
};

#ifndef BL_TRIGGER_KEY
#define BL_TRIGGER_KEY BL_TRIGGER_ESC_TAB
#endif

const char chip_info_name[] = "HPM5321";
const char dfu_info_name[] = "Boot ROM Open";

void dfu_info_rx(uint8_t *data, uint8_t length)
{
    uint8_t i = 2;
    uint8_t info_list[DFU_INFO_MAX - 1];
    uint8_t len;

    if (length < 2 + (DFU_INFO_MAX - 1)) {
        data[2] = KC_FAIL;
        return;
    }

    memcpy(info_list, &data[2], DFU_INFO_MAX - 1);

    data[i++] = KC_SUCCESS;
    for (uint8_t info_index = 0; info_index < DFU_INFO_MAX - 1; info_index++) {
        switch (info_list[info_index]) {
            case DFU_INFO_CHIP:
                len = strlen(chip_info_name);
                if (i + 2 + len > length) {
                    data[2] = KC_FAIL;
                    return;
                }
                data[i++] = DFU_INFO_CHIP;
                data[i++] = len;
                memcpy(&data[i], chip_info_name, len);
                i += len;
                break;

            case DFU_INFO_TYPE:
                if (i + 3 > length) {
                    data[2] = KC_FAIL;
                    return;
                }
                data[i++] = DFU_INFO_TYPE;
                data[i++] = 1;
                data[i++] = 0;
                break;

            case DFU_INFO_NAME:
                len = strlen(dfu_info_name);

                if (i + 2 + len > length) {
                    data[2] = KC_FAIL;
                    return;
                }
                data[i++] = DFU_INFO_NAME;
                data[i++] = len;
                memcpy(&data[i], dfu_info_name, len);
                i += len;
                break;

            case DFU_INFO_TRIGGER:
                if (i + 3 > length) {
                    data[2] = KC_FAIL;
                    return;
                }
                data[i++] = DFU_INFO_TRIGGER;
                data[i++] = 1;
                data[i++] = BL_TRIGGER_KEY;
                break;

            default:
                break;
        }
    }
}
