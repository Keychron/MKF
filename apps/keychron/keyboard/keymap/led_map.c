/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "led_map"

#include <stdbool.h>
#include <stdint.h>
#include "log.h"
#include "config.h"
#include "led_map.h"
#include "encoder_driver.h"
#include "indicators_effect.h"
#include "matrix.h"
#include "bootloader_confirm.h"

// clang-format off

/* Use configured LED mapping from keyboard config */
const led_config_t g_led_config = {
    .matrix_co = LEDMAP(KB_LED_MATRIX_CO),
    KB_LED_POSITIONS,
    KB_LED_FLAGS,
};


// Default Color of Per Key RGB
#define DC_RED {HSV_RED}
#define DC_BLU {HSV_BLUE}
#define DC_YLW {HSV_YELLOW}

/* Use configured default per key LED colors from keyboard config */
const HSV default_per_key_led[RGB_MATRIX_LED_COUNT] = KB_DEFAULT_PER_KEY_LED;

/* Use configured default mixed RGB region from keyboard config */
const uint8_t default_region[RGB_MATRIX_LED_COUNT] = KB_DEFAULT_REGION;

// clang-format on

int keyboard_pre_init(void)
{
    return 0;
}

int keyboard_post_init(void)
{
    // debug_linear_print = true;
    //debug_linear_calibration_print = true;
    debug_matrix_perf = true;
    // debug_encoder_print = true;
    // debug_matrix_print = true;

    return 0;
}

void keyboard_pre_task(void)
{
    return;
}

bool matrix_scan_kb(void)
{
#if (NUM_ENCODERS > 0)
    static bool button_last = false;
    bool button;
#endif
    bool matrix_changed = false;

    bootloader_confirm_scan();
#if (NUM_ENCODERS > 0)
    button = encoder_driver_get_button(0);
    matrix_set_key_raw(ENCODER_ROW_INDEX, ENCODER_COL_INDEX, !button);
    matrix_changed = button ^ button_last;
    button_last = button;
#endif

    return matrix_changed;
}

void indicators_effect_advanced(indicators_effect_param_t param, uint8_t led_min, uint8_t led_max)
{
    (void)led_min;
    (void)led_max;
    INDICATOR_EFFECT_INDICATOR_HELPER(INDICATORS_LED_IDX_CAPS_LOCK, INDICATORS_IND_IDX_CAPS_LOCK);
    //    INDICATOR_EFFECT_INDICATOR_HELPER(INDICATORS_LED_IDX_SCROLL_LOCK, INDICATORS_IND_IDX_SCROLL_LOCK);
    INDICATOR_EFFECT_INDICATOR_HELPER(INDICATORS_LED_IDX_SCAPS_LOCK, INDICATORS_IND_IDX_SCAPS_LOCK);
    INDICATOR_EFFECT_INDICATOR_HELPER(INDICATORS_LED_IDX_SSCROLL_LOCK, INDICATORS_IND_IDX_SSCROLL_LOCK);
}
