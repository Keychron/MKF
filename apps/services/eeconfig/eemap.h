/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#pragma once
#ifndef __EEMAP_H__
#define __EEMAP_H__

#include <stdbool.h>
#include "analog_matrix_eeconfig.h"
#include "eeconfig_custom_rgb.h"

#ifdef LATCHING_KEY_ENABLE
#include "eeconfig_latching_key.h"
#define __EECONFIG_SIZE_LATCHING_KEY EECONFIG_SIZE_LATCHING_KEY
#else
#define __EECONFIG_SIZE_LATCHING_KEY 0
#endif

#ifdef MACRO_REPEAT_ENABLE
#include "eeconfig_macro_repeat.h"
#define __EECONFIG_SIZE_MACRO_REPEAT EECONFIG_SIZE_MACRO_REPEAT
#else
#define __EECONFIG_SIZE_MACRO_REPEAT 0
#endif

#define EECONFIG_MAGIC                  (uint16_t *)0
#define EECONFIG_DEBUG                  (uint32_t *)2
#define EECONFIG_DEFAULT_LAYER          (uint8_t *)6
#define EECONFIG_KEYMAP                 (uint16_t *)7
#define EECONFIG_BACKLIGHT              (uint8_t *)9
#define EECONFIG_AUDIO                  (uint8_t *)10
#define EECONFIG_RGBLIGHT               (uint32_t *)11
#define EECONFIG_UNICODEMODE            (uint8_t *)15
#define EECONFIG_STENOMODE              (uint8_t *)16
#define EECONFIG_HANDEDNESS             (uint8_t *)17
#define EECONFIG_KEYBOARD               (uint32_t *)18
#define EECONFIG_USER                   (uint32_t *)22
#define EECONFIG_VELOCIKEY              (uint8_t *)26
//#define EECONFIG_LED_MATRIX           (uint32_t *)27
#define EECONFIG_RGB_MATRIX             (uint64_t *)27
#define EECONFIG_HAPTIC                 (uint32_t *)35
#define EECONFIG_RGBLIGHT_EXTENDED      (uint8_t *)39
#define EECONFIG_INDICATORS             (uint8_t *)40
#define EECONFIG_SIDE_RGB               (uint32_t *)120
#define EECONFIG_BASE_HSUSB_REPORT_RATE (uint8_t *)128
#define EECONFIG_BASE_3DIP_DATE         (uint8_t *)129
#define EECONFIG_BASE_3DIP_FUNC         (uint8_t *)132
#define EECONFIG_BASE_DEBOUNCE          (uint8_t *)133
#define EECONFIG_KB_DATABLOCK           ((uint8_t *)(EECONFIG_BASE_SIZE))

/* Size of EEPROM dedicated to core config */
#define EECONFIG_BASE_SIZE              135

/* Size of EEPROM being used, other code can refer to this for available EEPROM */
#define EECONFIG_SIZE ((EECONFIG_BASE_SIZE) + (EECONFIG_KB_DATA_SIZE))

//#define EECONFIG_KB_DATA_VERSION (EECONFIG_KB_DATA_SIZE)
#define EECONFIG_USER_DATA_SIZE 0
#define EECONFIG_USER_DATA_VERSION (EECONFIG_USER_DATA_SIZE)

#define EECONFIG_BASE_LATCHING_KEY ((EECONFIG_BASE_SIZE) + (EECONFIG_KB_DATA_SIZE) + (EECONFIG_SIZE_CUSTOM_RGB))
#define EECONFIG_BASE_MACRO_REPEAT ((EECONFIG_BASE_LATCHING_KEY) + (__EECONFIG_SIZE_LATCHING_KEY))
#define EECONFIG_USER_DATABLOCK ((uint8_t *)((EECONFIG_BASE_MACRO_REPEAT) + (__EECONFIG_SIZE_MACRO_REPEAT)))

#ifndef EECONFIG_MAGIC_NUMBER
#define EECONFIG_MAGIC_NUMBER 0xC0DE
#endif

#ifndef EECONFIG_MAGIC_NUMBER_OFF
#define EECONFIG_MAGIC_NUMBER_OFF 0xFFFF
#endif

/* Size of EEPROM dedicated to keyboard */
#ifndef EECONFIG_KB_DATA_SIZE
#define EECONFIG_KB_DATA_SIZE 0
#endif

#ifndef EECONFIG_KB_DATA_VERSION
#define EECONFIG_KB_DATA_VERSION (EECONFIG_KB_DATA_SIZE)
#endif

/* debug print bit */
#define EECONFIG_DEBUG_REPORT_LED (uint32_t)(1 << 0)
#define EECONFIG_DEBUG_REPORT_KEYBOARD (uint32_t)(1 << 1)
#define EECONFIG_DEBUG_REPORT_MOUSE (uint32_t)(1 << 2)
#define EECONFIG_DEBUG_REPORT_SYSTEM (uint32_t)(1 << 3)
#define EECONFIG_DEBUG_REPORT_CONSUMER (uint32_t)(1 << 4)
#define EECONFIG_DEBUG_REPORT_PROGRAMMABLE_BUTTON (uint32_t)(1 << 5)
#define EECONFIG_DEBUG_REPORT_NKRO (uint32_t)(1 << 6)
#define EECONFIG_DEBUG_REPORT_JOYSTICK (uint32_t)(1 << 7)
#define EECONFIG_DEBUG_REPORT_DIGITIZER (uint32_t)(1 << 8)
#define EECONFIG_DEBUG_REPORT_DIAL (uint32_t)(1 << 9)
#define EECONFIG_DEBUG_REPORT_RAW_IN (uint32_t)(1 << 10)
#define EECONFIG_DEBUG_REPORT_RAW_OUT (uint32_t)(1 << 11)
#define EECONFIG_DEBUG_MATRIX (uint32_t)(1 << 12)
#define EECONFIG_DEBUG_MATRIX_PREF (uint32_t)(1 << 13)
#define EECONFIG_DEBUG_LINEAR (uint32_t)(1 << 14)
#define EECONFIG_DEBUG_LINEAR_CALIBRATION (uint32_t)(1 << 15)
#define EECONFIG_DEBUG_LINEAR_THRESHOLD (uint32_t)(1 << 16)

/* keymap config bit */
#define EECONFIG_KEYMAP_SWAP_CONTROL_CAPSLOCK (uint16_t)(1 << 0)
#define EECONFIG_KEYMAP_CAPSLOCK_TO_CONTROL (uint16_t)(1 << 1)
#define EECONFIG_KEYMAP_SWAP_LALT_LGUI (uint16_t)(1 << 2)
#define EECONFIG_KEYMAP_SWAP_RALT_RGUI (uint16_t)(1 << 3)
#define EECONFIG_KEYMAP_NO_GUI (uint16_t)(1 << 4)
#define EECONFIG_KEYMAP_SWAP_GRAVE_ESC (uint16_t)(1 << 5)
#define EECONFIG_KEYMAP_SWAP_BACKSLASH_BACKSPACE (uint16_t)(1 << 6)
#define EECONFIG_KEYMAP_NKRO (uint16_t)(1 << 7)

#endif
