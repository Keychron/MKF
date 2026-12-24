/* Copyright 2022 @ lokher (https://www.keychron.com)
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
#include "usb_config.h"

void report_rate_reset(void);
void report_rate_init(void);
void report_rate_hid_rx(uint8_t *data, uint8_t length);
void sof_fun_handle(uint8_t usbid);
void sof_cnt_clear(uint8_t usbid);
void process_report_rate_select_combo(void);
bool process_record_report_rate(uint16_t keycode, keyrecord_t *record);
void report_rate_indication(void);
#ifdef REPORT_RATE_SWITCH_ENABLE
void report_rate_switch_init(void);
void report_rate_switch_task(void);
#endif
#ifdef DIP_3POS_FUNC_ENABLE
void report_rate_dip_set_task(void);
#endif
