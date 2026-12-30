/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "drv wear_leveling"

#include "log.h"

#include "main.h"
#include "wdg_driver.h"
#include "hpm_common.h"
#include "hpm_nor_flash.h"

#include "wear_leveling.h"
#include "wear_leveling_driver.h"
#include "wear_leveling_internal.h"
#include "util.h"

static nor_flash_config_t flash_config;

// Only the keyboard thread may extend its watchdog deadline. A completed
// sector or 16 successful log writes (128 bytes) counts as progress.
static void flash_progress(size_t bytes)
{
#ifdef WDG_ENABLE
    static size_t pending_bytes;
    if (tx_thread_identify() != &thread_main || !HPM_EWDG0->WDT_EN)
        return;
    pending_bytes += bytes;
    if (pending_bytes >= 16 * BACKING_STORE_WRITE_SIZE) {
        pending_bytes = 0;
        wdg_refresh();
    }
#else
    (void)bytes;
#endif
}

bool backing_store_init(void)
{
    flash_config.xpi_base = BOARD_APP_XPI_NOR_XPI_BASE;
    flash_config.base_addr = BOARD_FLASH_BASE_ADDRESS;
    flash_config.opt_header = BOARD_APP_XPI_NOR_CFG_OPT_HDR;
    flash_config.opt0 = BOARD_APP_XPI_NOR_CFG_OPT_OPT0;
    flash_config.opt1 = BOARD_APP_XPI_NOR_CFG_OPT_OPT1;

    if (status_success != nor_flash_init(&flash_config) || flash_config.sector_size != WEAR_LEVELING_SECTOR_SIZE) {
        flash_config.sector_size = 0;
        return false;
    }

    LOG_I("initialize\r\n");
    return true;
}

bool backing_store_lock(void)
{
    return true;
}

bool backing_store_unlock(void)
{
    return true;
}

bool backing_store_erase(void)
{
    if (!flash_config.sector_size)
        return false;

    for (int i = 0; i < (WEAR_LEVELING_BACKING_SIZE / WEAR_LEVELING_SECTOR_SIZE); ++i) {
        uint32_t address = WEAR_LEVELING_START_ADDR + i * WEAR_LEVELING_SECTOR_SIZE;
        if (nor_flash_erase(&flash_config, address, WEAR_LEVELING_SECTOR_SIZE) != status_success)
            return false;
        flash_progress(WEAR_LEVELING_SECTOR_SIZE);
    }

    return true;
}

bool backing_store_write(uint32_t address, backing_store_int_t value)
{
    return backing_store_write_bulk(address, &value, 1);
}

bool backing_store_read(uint32_t address, backing_store_int_t *value)
{
    return backing_store_read_bulk(address, value, 1);
}

bool backing_store_read_bulk(uint32_t address, backing_store_int_t *values, size_t item_count)
{
    uint32_t offset = WEAR_LEVELING_START_ADDR + address;
    bs_dprintf("Read  \r\n");
    if (status_success !=
        nor_flash_read(&flash_config, (uint8_t *)values, offset, sizeof(backing_store_int_t) * item_count)) {
        return false;
    }

    for (size_t i = 0; i < item_count; i++) {
        values[i] = ~values[i];
        wl_dump(offset, values, sizeof(backing_store_int_t) * item_count);
    }

    return true;
}

bool backing_store_write_bulk(uint32_t address, backing_store_int_t *values, size_t item_count)
{
    uint32_t offset = WEAR_LEVELING_START_ADDR + address;
    size_t index = 0;
    backing_store_int_t temp[WEAR_LEVELING_BACKING_SIZE / WEAR_LEVELING_SECTOR_SIZE];

    do {
        // Copy out the block of data we want to transmit first
        size_t this_loop = MIN(item_count, WEAR_LEVELING_BACKING_SIZE / WEAR_LEVELING_SECTOR_SIZE);
        for (size_t i = 0; i < this_loop; ++i) {
            temp[i] = values[index + i];
        }
        bs_dprintf("Write \t\n");
        wl_dump(offset, temp, sizeof(backing_store_int_t) * this_loop);

        // Take the complement instead
        for (size_t i = 0; i < this_loop; ++i) {
            temp[i] = ~temp[i];
        }

        // Write out the block
        if (status_success !=
            nor_flash_write(&flash_config, (uint8_t *)temp, offset, sizeof(backing_store_int_t) * this_loop)) {
            return false;
        }

        flash_progress(this_loop * sizeof(backing_store_int_t));
        offset += this_loop * sizeof(backing_store_int_t);
        index += this_loop;
        item_count -= this_loop;
    } while (item_count > 0);

    return true;
}
