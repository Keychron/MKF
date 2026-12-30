/*
 * Copyright (c) 2023 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __EEPROM_H__
#define __EEPROM_H__

#include <stdint.h>
#include <stdlib.h>
#include "wear_leveling_driver.h"

uint8_t eeprom_read_byte(const uint8_t *__p);
uint16_t eeprom_read_word(const uint16_t *__p);
uint32_t eeprom_read_dword(const uint32_t *__p);
void eeprom_read_block(void *__dst, const void *__src, size_t __n);
void eeprom_write_byte(uint8_t *__p, uint8_t __value);
void eeprom_write_word(uint16_t *__p, uint16_t __value);
void eeprom_write_dword(uint32_t *__p, uint32_t __value);
void eeprom_write_block(const void *__src, void *__dst, size_t __n);
void eeprom_update_byte(uint8_t *__p, uint8_t __value);
void eeprom_update_word(uint16_t *__p, uint16_t __value);
void eeprom_update_dword(uint32_t *__p, uint32_t __value);
void eeprom_update_block(const void *__src, void *__dst, size_t __n);

// Keep the layout CRC at a fixed address, outside all configurable regions.
#define EEPROM_TOTAL_SIZE (WEAR_LEVELING_LOGICAL_SIZE - 4)
#define EEPROM_LAYOUT_CRC_ADDR ((uint32_t *)EEPROM_TOTAL_SIZE)

#endif
