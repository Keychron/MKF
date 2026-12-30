# Copyright 2025 @ Keychron (https://www.keychron.com)
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <http://www.gnu.org/licenses/>.

# objcopy starts the binary at the NOR configuration, before the application.
foreach(offset IN ITEMS FLASH_NORCFG_OPTION_ADDR FLASH_EEPROM_ADDR)
    file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/../common/flash_map.h" definition
        REGEX "^#define +${offset} +")
    if(NOT definition MATCHES "^#define +${offset} +[(](0x[0-9a-fA-F]+)[)]$")
        message(FATAL_ERROR "Expected a hexadecimal offset for ${offset} in flash_map.h")
    endif()
    set(${offset} "${CMAKE_MATCH_1}")
endforeach()

math(EXPR limit "${FLASH_EEPROM_ADDR} - ${FLASH_NORCFG_OPTION_ADDR}")
file(SIZE "${IMAGE}" size)
math(EXPR remaining "${limit} - ${size}")
if(size EQUAL 0 OR remaining LESS 0)
    # Do not leave a rejected image in the updater's input directory.
    file(REMOVE "${IMAGE}")
    message(FATAL_ERROR "Invalid MKF image size: ${size} bytes. Expected 1 to ${limit} bytes before EEPROM. Removed ${IMAGE}")
endif()
message(STATUS "MKF image: ${size} of ${limit} bytes used, ${remaining} bytes free before EEPROM")
