/* Copyright 2023 @ Keychron (https://www.keychron.com)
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
#include "keycode.h"
#include "stdint.h"
#include "stdbool.h"
#include "keyboard.h"
#include "config.h"

// clang-format off
enum {
    KC_LOPTN = SK_KB_0,
    KC_ROPTN,
    KC_LCMMD,
    KC_RCMMD,
    KC_MCTRL,
    KC_LNPAD,
    KC_GLOBE,
    KC_FOCUS,
    KC_TASK_VIEW,
    KC_FILE_EXPLORER,
    KC_SCREEN_SHOT,
    KC_CORTANA,
    KC_VOICE_TYPING,
    KC_SIRI,

#ifdef ANANLOG_MATRIX
    PROF1,
    PROF2,
#if !defined(PROFILE_COUNT) || PROFILE_COUNT > 2
    PROF3,
#endif
#endif
#ifdef KC_OSSW_ENABLE
    KC_OSSW,
#endif
#ifndef KC_MAC_LAUNCHER_DISABLE
    KC_MAC_LAUNCHER,
#endif
#ifndef KC_WIN_LAUNCHER_DISABLE
    KC_WIN_LAUNCHER,
#endif
#ifdef OPENRGB_ENABLE
    SW_ORGB_VIA,
#endif
    SIDE_HUE,
    SIDE_MOD,
    SIDE_VAD,
    SIDE_VAI,
    SIDE_SPD,
    SIDE_SPI,
    NEW_SAFE_RANGE,
};



enum dip_effect{
   polling_rate_effect = 0,
   profile_effect,
};

#define BT_HST1     KC_TRANS
#define BT_HST2     KC_TRANS
#define BT_HST3     KC_TRANS
#define P2P4G       KC_TRANS
#define BAT_LVL     KC_TRANS

#ifndef ANANLOG_MATRIX
    #define PROF1 KC_TRANS
    #define PROF2 KC_TRANS
    #define PROF3 KC_TRANS
#endif

#define KC_TASK KC_TASK_VIEW
#define KC_FILE KC_FILE_EXPLORER
#define KC_SNAP KC_SCREEN_SHOT
#define KC_CTANA KC_CORTANA
#define KC_VOICE KC_VOICE_TYPING
#define MAC_LCHR KC_MAC_LAUNCHER
#define WIN_LCHR KC_WIN_LAUNCHER

#ifdef ANANLOG_MATRIX
enum {
    KEY_PRESS_FN = 0x01 << 0,
    KEY_PRESS_P  = 0x01 << 1,
    KEY_PRESS_K  = 0x01 << 2,
    KEY_PRESS_D  = 0x01 << 3,
    KEY_PRESS_E  = 0x01 << 4,
    KEY_PRESS_PROF_COMBO = KEY_PRESS_FN | KEY_PRESS_P,
    KEY_PRESS_RATE_COMBO = KEY_PRESS_FN | KEY_PRESS_K,
    KEY_PRESS_RETAIL_DEMO = KEY_PRESS_FN | KEY_PRESS_D | KEY_PRESS_E,
};
#endif

typedef struct PACKED {
    uint8_t len;
    uint8_t keycode[3];
} key_combination_t;

// Count the pressed keys.
#define COUNT_PRESSED_KEYS() ({                         \
    uint8_t count = 0;                                  \
    extern matrix_row_t virtual_matrix[MATRIX_ROWS];    \
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {         \
        count += __builtin_popcount(virtual_matrix[r]); \
    }                                                   \
    count;                                              \
})


void keychron_common_init(void);
bool process_record_keychron_common(uint16_t keycode, keyrecord_t *record);
void keychron_common_task(void);
#ifdef KC_OSSW_ENABLE
bool kc_ossw_process_record_kb(keyrecord_t *record);
#endif

#ifdef ANANLOG_MATRIX
void analog_matrix_rx(uint8_t *data, uint8_t length);
#endif
