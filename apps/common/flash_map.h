/*
 * Copyright (c) HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __FLASH_MAP_H__
#define __FLASH_MAP_H__

/*
 * MKF flash_xip offsets relative to FLASH_ADDR_BASE (1 MiB flash).
 * The updater writes the binary starting at the NOR configuration.
 * The ROM bootloader is not a separate partition in this image.
 *
 * Offset    Size      Region
 * 0x00000   0x00400   Reserved before the binary
 * 0x00400   0x00C00   NOR flash configuration and padding
 * 0x01000   0x02000   Boot header and padding
 * 0x03000   0x9A000   Application and initialized data
 * 0x9D000   0x20000   EEPROM emulation
 * 0xBD000   0x03000   User configuration
 * 0xC0000   0x40000   Unallocated
 */

#define FLASH_SECTOR_SIZE (0x1000)
#define FLASH_ADDR_BASE (0x80000000)
#define FLASH_MAX_SIZE (0x100000)

/* Keep these as literal offsets for cmake/check_firmware.cmake. */
#define FLASH_NORCFG_OPTION_ADDR (0x400)
#define FLASH_EEPROM_ADDR (0x9D000)

/** @brief EEPROM emulation region size in bytes. */
#define FLASH_EEPROM_SIZE (0x20000)

/** @brief User configuration region offset. */
#define FLASH_USER_COMMON_ADDR (FLASH_EEPROM_ADDR + FLASH_EEPROM_SIZE)

/** @brief User configuration region size in bytes. */
#define FLASH_USER_COMMON_SIZE (0x3000)

#if ((FLASH_USER_COMMON_ADDR + FLASH_USER_COMMON_SIZE) > FLASH_MAX_SIZE)
#error("flash map error!\r\n")
#endif

#endif //__FLASH_MAP_H