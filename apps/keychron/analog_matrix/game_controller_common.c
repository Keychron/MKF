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

//#include "quantum.h"
#include "eeconfig.h"
#include "matrix.h"
#include "game_controller_common.h"
#include "config.h"
#include "analog_matrix.h"
#include "eeprom.h"
#include <stdint.h>
uint8_t game_controller_mode;
uint8_t game_controller_mode_save;
point_t curve[CURVE_POINTS_COUNT];
float slope[CURVE_POINTS_COUNT - 1];
matrix_row_t game_controller_matrix[MATRIX_ROWS] = {0};

void game_controller_curve_init(point_t *pt)
{
    uint8_t switch_idx = switch_index_get();
    memcpy(curve, pt, CURVE_POINTS_COUNT * SIZE_OF_POINT_T);

    if (curve[0].y == 0 && curve[1].y == 0 && curve[2].y == 0 && curve[3].y == 0) {
        uint8_t full_travel = ((switch_data[switch_idx].curve_data.full_travel_unit -
                                switch_data[switch_idx].curve_data.btm_dead_travel) /
                               TRAVEL_UNIT_DIVISOR);
        /*
         * Match host algorithm: findSegmentPoints with ratio 1/3 and 2/3
         * p1 = (0, 0), p4 = (full_travel, 127)
         * p2.x = p1.x + (1/3) * (p4.x - p1.x) = full_travel / 3
         * p2.y = p1.y + (1/3) * (p4.y - p1.y) = 127 / 3 = 42
         * p3.x = p1.x + (2/3) * (p4.x - p1.x) = full_travel * 2 / 3
         * p3.y = p1.y + (2/3) * (p4.y - p1.y) = 127 * 2 / 3 = 84
         */
        uint8_t x1 = (uint8_t)(full_travel / 3);
        uint8_t x2 = (uint8_t)(full_travel * 2 / 3);
        point_t default_curve[CURVE_POINTS_COUNT] = {{0, 0}, {x1, 42}, {x2, 84}, {full_travel, 127}};
        memcpy(curve, default_curve, sizeof(default_curve));
        slope[0] = slope[1] = slope[2] = (float)127 / full_travel;
    } else {
        slope[0] = (float)(curve[1].y - curve[0].y) / (curve[1].x - curve[0].x);
        slope[1] = (float)(curve[2].y - curve[1].y) / (curve[2].x - curve[1].x);
        slope[2] = (float)(curve[3].y - curve[2].y) / (curve[3].x - curve[2].x);
    }
}
void game_controller_mode_init(uint8_t mode)
{
    game_controller_mode = mode;
    game_controller_mode_save = mode;
}

bool game_controller_mode_get(uint8_t *data)
{
    data[1] = game_controller_mode;
    return true;
}

bool game_controller_mode_set(uint8_t mode)
{
    if (game_controller_mode == mode)
        return false;

#ifdef JOYSTICK_ENABLE
    extern void joystick_factory_reset(void);
    joystick_factory_reset();
#endif
#ifdef XINPUT_ENABLE
    extern void xinput_factory_reset(void);
    xinput_factory_reset();
#endif

    game_controller_mode = mode;

    // Save
    if (!eeconfig_is_kb_datablock_valid())
        eeprom_update_dword(EECONFIG_KEYBOARD, (EECONFIG_KB_DATA_VERSION));
    uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_GAME_CONTROLLER_MODE_START;

    eeprom_update_byte((uint8_t *)addr, game_controller_mode);

    //    usbDisconnectBus(&USBD1);
    //    usbStop(&USBD1);
    //    wait_ms(1000);
    //    usb_start(&USBD1);

    return true;
}

bool game_controller_set_curve(point_t *pt)
{
    if (curve[0].x > curve[1].x || curve[1].x > curve[2].x || curve[2].x > curve[3].x)
        return false;

    memcpy(curve, pt, sizeof(curve));
    if (curve[0].x != curve[1].x)
        slope[0] = (float)(curve[1].y - curve[0].y) / (curve[1].x - curve[0].x);
    if (curve[1].x != curve[2].x)
        slope[1] = (float)(curve[2].y - curve[1].y) / (curve[2].x - curve[1].x);
    if (curve[2].x != curve[3].x)
        slope[2] = (float)(curve[3].y - curve[2].y) / (curve[3].x - curve[2].x);

    uint32_t addr = EECONFIG_BASE_SIZE + OFFSET_CURVE_PTS_START;
    eeprom_update_block(curve, (uint8_t *)addr, CURVE_POINTS_COUNT * SIZE_OF_POINT_T);
    return true;
}

bool game_controller_get_curve(uint8_t *data)
{
    memcpy(data, curve, sizeof(curve));
    return true;
}

bool game_controller_xinput_enabled(void)
{
    return game_controller_mode_save & GC_MASK_XINPUT;
}

bool game_controller_type_enabled(void)
{
    return game_controller_mode & GC_MASK_TYPING;
}

bool game_controller_disabled(void)
{
    return (game_controller_mode & GC_MASK_DISABLE) != 0;
}
