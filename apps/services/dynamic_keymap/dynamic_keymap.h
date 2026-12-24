/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DYNAMIC_KEYMAP_H__
#define __DYNAMIC_KEYMAP_H__

#include <stdint.h>
#include <stdbool.h>
#include "config.h"
#include "eeconfig.h"
#include "eeprom.h"
#include "encoder.h"
#include "dynamic_keyconfig.h"
#include "util.h"

#ifndef DYNAMIC_KEYMAP_LAYER_COUNT
#define DYNAMIC_KEYMAP_LAYER_COUNT 2
#endif

#ifndef DYNAMIC_KEYMAP_MACRO_COUNT
#define DYNAMIC_KEYMAP_MACRO_COUNT 16
#endif

#define DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR ((DYNAMIC_KEYCONFIG_EEPROM_ADDR) + (DYNAMIC_KEYCONFIG_EEPROM_SIZE))
#define DYNAMIC_KEYMAP_ENCODER_EEPROM_SIZE ((DYNAMIC_KEYMAP_LAYER_COUNT) * (NUM_ENCODERS) * 3 * sizeof(uint16_t))

#define DYNAMIC_KEYMAP_EEPROM_ADDR ((DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR) + (DYNAMIC_KEYMAP_ENCODER_EEPROM_SIZE))
#define DYNAMIC_KEYMAP_EEPROM_SIZE ((DYNAMIC_KEYMAP_LAYER_COUNT) * (MATRIX_ROWS) * (MATRIX_COLS) * sizeof(uint16_t))

#define DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR ((DYNAMIC_KEYMAP_EEPROM_ADDR) + (DYNAMIC_KEYMAP_EEPROM_SIZE))
#define DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE MIN(2048, (EEPROM_TOTAL_SIZE - DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR))

_Static_assert((DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE) >= 100,
               "Dynamic keymaps macro are configured to use more EEPROM than is available.");

extern uint16_t dynamic_keymap_get_keycode(uint8_t layer, uint8_t row, uint8_t col);
extern void dynamic_keymap_set_keycode(uint8_t layer, uint8_t row, uint8_t col, uint16_t keycode);

extern uint8_t dynamic_keymap_get_layer_count(void);
extern void *dynamic_keymap_key_to_eeprom_address(uint8_t row, uint8_t col, uint8_t layer);
extern void dynamic_keymap_get_buffer(uint16_t offset, uint16_t size, uint8_t *data);
extern void dynamic_keymap_set_buffer(uint16_t offset, uint16_t size, uint8_t *data);

extern void *dynamic_keymap_encoder_to_eeprom_address(uint8_t index, bool clockwise, uint8_t layer);
extern uint16_t dynamic_keymap_get_encoder(uint8_t layer, uint8_t index, bool clockwise);
extern void dynamic_keymap_set_encoder(uint8_t layer, uint8_t index, bool clockwise, uint16_t keycode);

extern void dynamic_keymap_reset(void);
extern bool dynamic_keymap_reset_keys(uint8_t layer_mask, uint8_t encoder_mask, uint32_t row[]);
extern void dynamic_keymap_update(void);
extern void dynamic_keymap_init(void);
extern void dynamic_keymap_task(void);

uint8_t dynamic_keymap_macro_get_count(void);
uint16_t dynamic_keymap_macro_get_buffer_size(void);
void dynamic_keymap_macro_get_buffer(uint16_t offset, uint16_t size, uint8_t *data);
void dynamic_keymap_macro_set_buffer(uint16_t offset, uint16_t size, uint8_t *data);
void dynamic_keymap_macro_reset(void);
void dynamic_keymap_macro_send(uint8_t id);

#endif
