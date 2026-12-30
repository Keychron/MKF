/*
 * Copyright 2022 Nick Brassel (@tzarc)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 */
#define DBG_TAG "drv eeprom"

#include <stdint.h>
#include <string.h>

#include "log.h"
#include "eeprom_driver.h"
#include "wear_leveling.h"

// Wear leveling updates its RAM cache before programming flash. A failed
// write must stop further appends until a successful erase or reload.
static bool storage_ok;

bool eeprom_driver_is_ok(void)
{
    return storage_ok;
}

bool eeprom_driver_init(void)
{
    storage_ok = wear_leveling_init() != WEAR_LEVELING_FAILED;
    return storage_ok;
}

bool eeprom_driver_erase(void)
{
    storage_ok = wear_leveling_erase() != WEAR_LEVELING_FAILED;
    return storage_ok;
}

void eeprom_read_block(void *buf, const void *addr, size_t len)
{
    wear_leveling_read((uint32_t)addr, buf, len);
}

void eeprom_write_block(const void *buf, void *addr, size_t len)
{
    if (!storage_ok)
        wear_leveling_write_cache((uint32_t)addr, buf, len);
    else if (wear_leveling_write((uint32_t)addr, buf, len) == WEAR_LEVELING_FAILED)
        storage_ok = false;
}
