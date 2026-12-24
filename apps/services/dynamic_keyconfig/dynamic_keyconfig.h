/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DYNAMIC_KEYCONFIG_H__
#define __DYNAMIC_KEYCONFIG_H__

#include <stdint.h>
#include <stdbool.h>
#include "config.h"
#include "eeconfig.h"
#include "linear.h"
#include "via.h"

#define DYNAMIC_KEYCONFIG_EEPROM_ADDR (VIA_EEPROM_CONFIG_END)
#define DYNAMIC_KEYCONFIG_EEPROM_SIZE ((MATRIX_ROWS) * (MATRIX_COLS) * (KEYCFG_IDX_MAX))

#define DYNAMIC_KEYCONFIG_THD_MAX 160

#define DYNAMIC_KEYCONFIG_MODE_ABSOLUTE 0
#define DYNAMIC_KEYCONFIG_MODE_RELATIVE 1
#define DYNAMIC_KEYCONFIG_MODE_HYBRID 2

extern uint8_t dynamic_keyconfig_get_flag(uint8_t row, uint8_t col);
extern bool dynamic_keyconfig_get_flag_global(uint8_t row, uint8_t col);
extern bool dynamic_keyconfig_get_flag_pole(uint8_t row, uint8_t col);
extern bool dynamic_keyconfig_get_flag_type(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_flag_model(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_flag_mode(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_noise_avg(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_full_release_avg(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_full_pressed_avg(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_release_abs_thd(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_pressed_abs_thd(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_release_rel_thd(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_pressed_rel_thd(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_release_abs_thd_limit(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_pressed_abs_thd_limit(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_release_rel_thd_limit(uint8_t row, uint8_t col);
extern uint8_t dynamic_keyconfig_get_pressed_rel_thd_limit(uint8_t row, uint8_t col);

extern void dynamic_keyconfig_set_flag(uint8_t row, uint8_t col, uint8_t flag);
extern void dynamic_keyconfig_set_flag_global(uint8_t row, uint8_t col, bool global);
extern void dynamic_keyconfig_set_flag_pole(uint8_t row, uint8_t col, bool pole);
extern void dynamic_keyconfig_set_flag_type(uint8_t row, uint8_t col, bool type);
extern void dynamic_keyconfig_set_flag_model(uint8_t row, uint8_t col, uint8_t model);
extern void dynamic_keyconfig_set_flag_mode(uint8_t row, uint8_t col, uint8_t mode);
extern void dynamic_keyconfig_set_noise_avg(uint8_t row, uint8_t col, uint8_t noise_avg);
extern void dynamic_keyconfig_set_full_release_avg(uint8_t row, uint8_t col, uint8_t full_release_avg);
extern void dynamic_keyconfig_set_full_pressed_avg(uint8_t row, uint8_t col, uint8_t full_pressed_avg);
extern void dynamic_keyconfig_set_release_abs_thd(uint8_t row, uint8_t col, uint8_t release_abs_thd);
extern void dynamic_keyconfig_set_pressed_abs_thd(uint8_t row, uint8_t col, uint8_t pressed_abs_thd);
extern void dynamic_keyconfig_set_release_rel_thd(uint8_t row, uint8_t col, uint8_t release_rel_thd);
extern void dynamic_keyconfig_set_pressed_rel_thd(uint8_t row, uint8_t col, uint8_t pressed_rel_thd);

extern void *dynamic_keyconfig_key_to_eeprom_address(uint8_t row, uint8_t col, uint8_t index);
extern void dynamic_keyconfig_get_buffer(uint16_t offset, uint16_t size, uint8_t *data);
extern void dynamic_keyconfig_set_buffer(uint16_t offset, uint16_t size, const uint8_t *data);

extern void dynamic_keyconfig_reset(void);
extern void dynamic_keyconfig_update(void);
extern void dynamic_keyconfig_init(void);
extern void dynamic_keyconfig_task(void);

#endif
