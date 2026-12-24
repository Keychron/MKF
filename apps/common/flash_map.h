#ifndef __FLASH_MAP_H__
#define __FLASH_MAP_H__

/*
 * HPM5321 1 MiB flash layout. The offsets below are relative to FLASH_ADDR_BASE.
 *
 * Offset    Size      Region
 * 0x00000   0x03000   EXIP, NOR flash configuration, and boot header
 * 0x03000   0x40000   Bootloader
 * 0x43000   0x5A000   Application slot
 * 0x9D000   0x20000   EEPROM emulation
 * 0xBD000   0x03000   User configuration
 * 0xC0000   0x40000   Unallocated
 */

/** @brief Firmware image offset. */
#define IMG_LINKER_START_ADDR (0)

/** @brief Erase sector size in bytes. */
#define FLASH_SECTOR_SIZE (0x1000)

/** @brief Base address of memory-mapped flash. */
#define FLASH_ADDR_BASE (0x80000000)

/** @brief Starting offset of the flash layout. */
#define FLASH_START_ADDR (0)

/** @brief Total flash size in bytes. */
#define FLASH_MAX_SIZE (0x100000)

/** @brief EXIP configuration offset. */
#define FLASH_EXIP_INFO_ADDR (FLASH_START_ADDR)

/** @brief EXIP configuration size in bytes. */
#define FLASH_EXIP_INFO_SIZE (0x400)

/** @brief NOR flash configuration offset. */
#define FLASH_NORCFG_OPTION_ADDR (FLASH_EXIP_INFO_ADDR + FLASH_EXIP_INFO_SIZE)

/** @brief NOR flash configuration size in bytes. */
#define FLASH_NORCFG_OPTION_SIZE (0xC00)

/** @brief Boot header offset. */
#define FLASH_BOOT_HEADER_ADDR (FLASH_NORCFG_OPTION_ADDR + FLASH_NORCFG_OPTION_SIZE)

/** @brief Boot header size in bytes. */
#define FLASH_BOOT_HEADER_SIZE (0x2000)

/** @brief Bootloader region offset. */
#define FLASH_BOOT_USER_ADDR (FLASH_BOOT_HEADER_ADDR + FLASH_BOOT_HEADER_SIZE)

/** @brief Bootloader region size in bytes. */
#define FLASH_BOOT_USER_SIZE (0x40000)

/** @brief Application slot offset. */
#define FLASH_USER_APP1_ADDR (FLASH_BOOT_USER_ADDR + FLASH_BOOT_USER_SIZE)

/** @brief Application slot size in bytes. */
#define FLASH_USER_APP1_SIZE (0x5A000)

/** @brief EEPROM emulation region offset. */
#define FLASH_EEPROM_ADDR (FLASH_USER_APP1_ADDR + FLASH_USER_APP1_SIZE)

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