#include "led_map.h"
#include "keychron_common.h"
#include "config.h"

// clang-format off

#ifdef KB_WIN_ONLY
const uint16_t encodermaps[][NUM_ENCODERS][2] = {
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU )},
    [WIN_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [2] = {ENCODER_CCW_CW(_______, _______)},
    [3] = {ENCODER_CCW_CW(_______, _______)},
    [4] = {ENCODER_CCW_CW(_______, _______)},
    [5] = {ENCODER_CCW_CW(_______, _______)},
    [6] = {ENCODER_CCW_CW(_______, _______)},
    [7] = {ENCODER_CCW_CW(_______, _______)},
};

const uint16_t keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = KEYMAP_WIN_0_VAL,
    [WIN_FN]   = KEYMAP_WIN_1_VAL,
#ifdef KEYMAP_WIN_2_VAL
    [WIN_FN1]  = KEYMAP_WIN_2_VAL,
#else
    [2] = KEYMAP_RESERVE_VAL,
#endif
    [3] = KEYMAP_RESERVE_VAL,
    [4] = KEYMAP_RESERVE_VAL,
    [5] = KEYMAP_RESERVE_VAL,
    [6] = KEYMAP_RESERVE_VAL,
    [7] = KEYMAP_RESERVE_VAL,
};
#elif defined(KB_FN2_ENABLE)
const uint16_t encodermaps[][NUM_ENCODERS][2] = {
    [MAC_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU )},
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU )},
    [MAC_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [WIN_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [4] = {ENCODER_CCW_CW(_______, _______)},
    [5] = {ENCODER_CCW_CW(_______, _______)},
    [6] = {ENCODER_CCW_CW(_______, _______)},
};

const uint16_t keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = KEYMAP_MAC_0_VAL,
    [WIN_BASE]   = KEYMAP_WIN_0_VAL,
    [MAC_FN] = KEYMAP_MAC_1_VAL,
    [WIN_FN]   = KEYMAP_WIN_1_VAL,
    [_FN2] = KEYMAP_WIN_MAC_VAL,
    [5] = KEYMAP_RESERVE_VAL,
    [6] = KEYMAP_RESERVE_VAL,
};
#else
const uint16_t encodermaps[][NUM_ENCODERS][2] = {
    [MAC_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU )},
    [MAC_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU )},
    [WIN_FN]   = {ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [4] = {ENCODER_CCW_CW(_______, _______)},
#ifndef KEYMAP_WIN_MAC_VAL
    [5] = {ENCODER_CCW_CW(_______, _______)},
    [6] = {ENCODER_CCW_CW(_______, _______)},
    [7] = {ENCODER_CCW_CW(_______, _______)},
#endif
};

const uint16_t keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = KEYMAP_MAC_0_VAL,
    [MAC_FN]   = KEYMAP_MAC_1_VAL,
    [WIN_BASE] = KEYMAP_WIN_0_VAL,
    [WIN_FN]   = KEYMAP_WIN_1_VAL,
#ifdef KEYMAP_WIN_MAC_VAL
    [_FN2] = KEYMAP_WIN_MAC_VAL,
#else
    [4] = KEYMAP_RESERVE_VAL,
    [5] = KEYMAP_RESERVE_VAL,
    [6] = KEYMAP_RESERVE_VAL,
    [7] = KEYMAP_RESERVE_VAL,
#endif
};
#endif
