/* Copyright 2025 @ Keychron (https://www.keychron.com)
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

#include "stdio.h"
#include <string.h>

/* Include keyboard project configuration */
#include "keychron_config.h"

#ifdef KB_WIN_ONLY
enum layers {
    WIN_BASE,
    WIN_FN,
#ifdef KB_WIN_FN1_ENABLE
    WIN_FN1,
#else
    WIN_L2,
#endif
    WIN_L3,
    WIN_L4,
    WIN_L5,
    WIN_L6,
    WIN_L7,
};
#elif defined(KB_FN2_ENABLE)
// Q2 HE 8K
enum layers {
    MAC_BASE,
    WIN_BASE,
    MAC_FN,
    WIN_FN,
    _FN2,
    RESERVE_5,
    RESERVE_6,
    RESERVE_7,
};
#else
enum layers {
    MAC_BASE,
    MAC_FN,
    WIN_BASE,
    WIN_FN,
    RESERVE_4,
    RESERVE_5,
    RESERVE_6,
    RESERVE_7,
};
#endif

#define LAYER_STATE_BIT(layer) (1UL << (layer))

#ifdef KB_WIN_ONLY
#define DEFAULT_MAC_BASE_LAYER_STATE LAYER_STATE_BIT(WIN_BASE)
#define DEFAULT_WIN_BASE_LAYER_STATE LAYER_STATE_BIT(WIN_BASE)
#else
#define DEFAULT_MAC_BASE_LAYER_STATE LAYER_STATE_BIT(MAC_BASE)
#define DEFAULT_WIN_BASE_LAYER_STATE (LAYER_STATE_BIT(MAC_BASE) | LAYER_STATE_BIT(WIN_BASE))
#endif

#ifdef KB_DEFAULT_OS_MAC
#define DEFAULT_BASE_LAYER_STATE DEFAULT_MAC_BASE_LAYER_STATE
#else
#define DEFAULT_BASE_LAYER_STATE DEFAULT_WIN_BASE_LAYER_STATE
#endif

// Format the compiler's build date and time as YYYY-MM-DD-HH:MM:SS.
#define GET_BUILD_DATE() ({                                             \
    static char formatted_date[20];                                     \
    const char* months = "JanFebMarAprMayJunJulAugSepOctNovDec";        \
    char month[4];                                                      \
    int day, year, month_index;                                         \
    sscanf(__DATE__, "%s %d %d", month, &day, &year);                   \
    month_index = (strstr(months, month) - months) / 3 + 1;             \
    snprintf(formatted_date, sizeof(formatted_date),                    \
             "%04d-%02d-%02d-%s", year, month_index, day, __TIME__);    \
    formatted_date;                                                     \
})
#define QMK_BUILDDATE           GET_BUILD_DATE()
#define DEVICE_VER              KB_DEVICE_VER
#define PROTOCOL_VERSION        0x04
#define MISC_PROTOCOL_VERSION   0x0004
#define QMK_COMMAND_SET         COMMAND_SET_HPM

/* Use configured VENDOR_ID and PRODUCT_ID from keyboard config */
#define VENDOR_ID  KB_VENDOR_ID
#define PRODUCT_ID KB_PRODUCT_ID

#define WDG_ENABLE
#define VIA_ENABLE
#define DYNAMIC_KEYMAP_ENABLE
#define FACTORY_TEST_ENABLE
#ifdef KB_FACTORY_TEST_EXIT_REQUIRES_FN
#define FACTORY_TEST_EXIT_REQUIRES_FN
#endif
#define FN_KEY_1 MO(WIN_FN)
#ifndef KB_WIN_ONLY
#define FN_KEY_2 MO(MAC_FN)
#endif
#define RGB_MATRIX_ENABLE
#define ANANLOG_MATRIX
#define NKRO_ENABLE
#define KEYMAP_RESET_ENABLE
#define RESERVED_KEYCODE_RANGE
#define BOOTLOADER_TRIGGER_ENABLE
// #define DYNAMIC_DEBOUNCE_ENABLE
#define REMOTE_FACTORY_RESET_ENABLE
#define SETTINGS_CHANGED_NOTIFY_ENABLE
// Use the MCU's unique hardware ID as the USB serial number.
#define SERIAL_NUMBER_USE_HARDWARE_ID
#define LATCHING_KEY_ENABLE
#define MACRO_REPEAT_ENABLE

#define APDAPTIVE_NKRO_ENABLE
#define HSUSB_8K_ENABLE
#define FACTORY_TEST_SEND_ENABLE
#define DKR_ENABLE
#define TURBO_ENABLE

#if defined(DKR_ENABLE) || defined(TURBO_ENABLE)
#define REPEAT_KEY_ENABLE
#endif
/*********************************joystick macro**********************************/
#define JOYSTICK_ENABLE
#ifdef JOYSTICK_ENABLE
#define JOYSTICK_AXIS_COUNT 6
#define JOYSTICK_BUTTON_COUNT 16
#endif

#define XINPUT_ENABLE
/**************************************end*****************************************/

#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_CYCLE_LEFT_RIGHT
#define RGB_MATRIX_DEFAULT_HUE 0         // Sets the default hue value, if none has been set
#define RGB_MATRIX_DEFAULT_SAT UINT8_MAX // Sets the default saturation value, if none has been set
#ifndef RGB_MATRIX_DEFAULT_VAL
#define RGB_MATRIX_DEFAULT_VAL 196 // Sets the default brightness value, if none has been set
#endif
#define RGB_MATRIX_DEFAULT_SPD UINT8_MAX/2 // Sets the default animation speed, if none has been set
#ifndef RGB_MATRIX_MAXIMUM_BRIGHTNESS
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS RGB_MATRIX_DEFAULT_VAL // maximum brightness
#endif
#ifndef RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL
#define RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL 14
#endif
#define RGB_MATRIX_KEYPRESSES          // reacts to keypresses
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS // enable framebuffer effects
#define RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE

#define INDICATORS_LED_IDX_CAPS_LOCK 32
#define INDICATORS_IND_IDX_CAPS_LOCK 0
#define INDICATORS_0_ENABLE
#define INDICATORS_0_DEFAULT_USAGE INDICATORS_USAGE_CAPS_LOCK

//#define INDICATORS_LED_IDX_SCROLL_LOCK 14
#define INDICATORS_IND_IDX_SCROLL_LOCK 1
#define INDICATORS_1_ENABLE
#define INDICATORS_1_DEFAULT_USAGE INDICATORS_USAGE_SCROLL_LOCK

#ifndef KB_INDICATORS_LED_IDX_SCAPS_LOCK
#define INDICATORS_LED_IDX_SCAPS_LOCK 0
#define INDICATORS_IND_IDX_SCAPS_LOCK 0
#else
#define INDICATORS_LED_IDX_SCAPS_LOCK KB_INDICATORS_LED_IDX_SCAPS_LOCK
#define INDICATORS_IND_IDX_SCAPS_LOCK KB_INDICATORS_IND_IDX_SCAPS_LOCK
#endif
#define INDICATORS_2_ENABLE
#define INDICATORS_2_DEFAULT_USAGE INDICATORS_USAGE_CAPS_LOCK

#ifndef KB_INDICATORS_LED_IDX_SSCROLL_LOCK
#define INDICATORS_LED_IDX_SSCROLL_LOCK 0
#define INDICATORS_IND_IDX_SSCROLL_LOCK 1
#else
#define INDICATORS_LED_IDX_SSCROLL_LOCK KB_INDICATORS_LED_IDX_SSCROLL_LOCK
#define INDICATORS_IND_IDX_SSCROLL_LOCK KB_INDICATORS_IND_IDX_SSCROLL_LOCK
#endif
#define INDICATORS_3_ENABLE
#define INDICATORS_3_DEFAULT_USAGE INDICATORS_USAGE_SCROLL_LOCK

/* Use configured RGB_MATRIX_LED_COUNT from keyboard config */
#define RGB_MATRIX_LED_COUNT KB_RGB_MATRIX_LED_COUNT
#ifdef KB_DYNAMIC_KEYMAP_LAYER_COUNT
#define DYNAMIC_KEYMAP_LAYER_COUNT KB_DYNAMIC_KEYMAP_LAYER_COUNT
#else
#define DYNAMIC_KEYMAP_LAYER_COUNT 8
#endif

// Compiled layers can differ from the number stored in EEPROM.
#ifdef KB_KEYMAP_LAYER_COUNT
#define KEYMAP_LAYER_COUNT KB_KEYMAP_LAYER_COUNT
#else
#define KEYMAP_LAYER_COUNT DYNAMIC_KEYMAP_LAYER_COUNT
#endif

/* Use configured matrix dimensions from keyboard config */
#define MATRIX_ROWS KB_MATRIX_ROWS
#define MATRIX_COLS KB_MATRIX_COLS

/**************encoder*************************/
/* Use configured encoder settings from keyboard config */
#define NUM_ENCODERS        KB_NUM_ENCODERS
#if (NUM_ENCODERS > 0)
#define ENCODER_ROW_INDEX   KB_ENCODER_ROW_INDEX // Matrix row of the encoder push switch.
#define ENCODER_COL_INDEX   KB_ENCODER_COL_INDEX
#define ENCODER_ADRR        KB_ENCODER_ADDR
#define ENCODER_RESOLUTIONS KB_ENCODER_RESOLUTIONS
#endif /* NUM_ENCODERS > 0 */

#ifdef KB_ENCODER_DISABLED
#define ENCODER_DISABLED
#endif

#ifdef KB_REPORT_RATE_SWITCH_ENABLE
#define REPORT_RATE_SWITCH_ENABLE
#define REPORT_RATE_SWITCH_PINS KB_REPORT_RATE_SWITCH_PINS
#ifdef KB_REPORT_RATE_SWITCH_RAW_1_RATE
#define REPORT_RATE_SWITCH_RAW_1_RATE KB_REPORT_RATE_SWITCH_RAW_1_RATE
#else
#define REPORT_RATE_SWITCH_RAW_1_RATE 3 /* Default/V14: 1K */
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_1_SLOT
#define REPORT_RATE_SWITCH_RAW_1_SLOT KB_REPORT_RATE_SWITCH_RAW_1_SLOT
#else
#define REPORT_RATE_SWITCH_RAW_1_SLOT 0
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_2_RATE
#define REPORT_RATE_SWITCH_RAW_2_RATE KB_REPORT_RATE_SWITCH_RAW_2_RATE
#else
#define REPORT_RATE_SWITCH_RAW_2_RATE 2 /* Default/V14: 2K */
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_2_SLOT
#define REPORT_RATE_SWITCH_RAW_2_SLOT KB_REPORT_RATE_SWITCH_RAW_2_SLOT
#else
#define REPORT_RATE_SWITCH_RAW_2_SLOT 1
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_0_RATE
#define REPORT_RATE_SWITCH_RAW_0_RATE KB_REPORT_RATE_SWITCH_RAW_0_RATE
#else
#define REPORT_RATE_SWITCH_RAW_0_RATE 0 /* Default/V14: 8K */
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_0_SLOT
#define REPORT_RATE_SWITCH_RAW_0_SLOT KB_REPORT_RATE_SWITCH_RAW_0_SLOT
#else
#define REPORT_RATE_SWITCH_RAW_0_SLOT 2
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_3_RATE
#define REPORT_RATE_SWITCH_RAW_3_RATE KB_REPORT_RATE_SWITCH_RAW_3_RATE
#else
#define REPORT_RATE_SWITCH_RAW_3_RATE 0xFF /* Invalid by default */
#endif
#ifdef KB_REPORT_RATE_SWITCH_RAW_3_SLOT
#define REPORT_RATE_SWITCH_RAW_3_SLOT KB_REPORT_RATE_SWITCH_RAW_3_SLOT
#else
#define REPORT_RATE_SWITCH_RAW_3_SLOT 0xFF
#endif
#endif

/* Use configured driver settings from keyboard config */
#ifdef KB_LINEAR_FILTER_KALMAN
#define LINEAR_FILTER_KALMAN
#endif
/* Opt-in Hall EMA with parameters from the keyboard config. */
#if defined(KB_HALL_EMA_ENABLE) && KB_HALL_EMA_ENABLE
#define HALL_EMA_ENABLE 1
#endif

#ifdef KB_AUDIO_PWM_DRIVER
#define AUDIO_PWM_DRIVER
#endif
#ifdef KB_SNLED27351_DRIVER
#define SNLED27351_DRIVER
#endif
#ifdef KB_SN3734_DRIVER
#define SN3734_DRIVER
#endif
#ifdef KB_CHYT6028_DRIVER
#define CHYT6028_DRIVER
#endif
#ifdef KB_WB20144P_DRIVER
#define WB20144P_DRIVER
#endif

#ifdef WB20144P_DRIVER
#define WB20144P_LED_COUNT    RGB_MATRIX_LED_COUNT
#define WB20144P_DRIVER_COUNT KB_WB20144P_DRIVER_COUNT
#endif

#ifdef SN3734_DRIVER
#define SN3734_LED_COUNT  RGB_MATRIX_LED_COUNT
#define SN3734_DRIVER_COUNT KB_LED_DRIVER_COUNT
#endif

/* Use configured pin settings from keyboard config */
#ifdef KB_DIP_SW_PINS
#define DIP_SW_PINS     KB_DIP_SW_PINS
#endif

#ifdef KB_PROFILE_GPIO_LED_PINS
#define PROFILE_GPIO_LED_PINS KB_PROFILE_GPIO_LED_PINS
#endif

#ifdef KB_PROFILE_GPIO_LED_STARTUP_MS
#define PROFILE_GPIO_LED_STARTUP_MS KB_PROFILE_GPIO_LED_STARTUP_MS
#endif

#ifdef KB_PROFILE_SWITCH_ENABLE
#define PROFILE_SWITCH_ENABLE
#define PROFILE_SWITCH_PINS KB_PROFILE_SWITCH_PINS
#define PROFILE_SWITCH_RAW_0_PROFILE KB_PROFILE_SWITCH_RAW_0_PROFILE
#define PROFILE_SWITCH_RAW_1_PROFILE KB_PROFILE_SWITCH_RAW_1_PROFILE
#define PROFILE_SWITCH_RAW_2_PROFILE KB_PROFILE_SWITCH_RAW_2_PROFILE
#define PROFILE_SWITCH_RAW_3_PROFILE KB_PROFILE_SWITCH_RAW_3_PROFILE
#endif

#ifdef SNLED27351_DRIVER
#define SNLED27351_LED_COUNT  RGB_MATRIX_LED_COUNT
#define SNLED27351_DRIVER_COUNT KB_LED_DRIVER_COUNT
#endif
#if defined(SN3734_DRIVER) || defined(SNLED27351_DRIVER) || defined(CHYT6028_DRIVER)
#define DRIVER_CS_PINS  KB_DRIVER_CS_PINS
#define DRIVER_EN_PINS  KB_DRIVER_EN_PINS
#endif

/*******************************led config***********************************/
#ifdef KB_OPENRGB_ENABLE
#define OPENRGB_ENABLE
#else
#define KEYCHRON_RGB_ENABLE
#define RETAIL_DEMO_ENABLE
#endif
#define RGB_MATRIX_CUSTOM_KB

/* Use configured RGB index from keyboard config */
#ifdef KB_RGB_CAP_LOCK_INDEX
#define RGB_CAP_LOCK_INDEX      KB_RGB_CAP_LOCK_INDEX
#ifndef CAPS_LOCK_INDEX
#define CAPS_LOCK_INDEX         KB_RGB_CAP_LOCK_INDEX
#endif
#endif

#ifdef KB_RGB_WIN_LOCK_INDEX
#define RGB_WIN_LOCK_INDEX      KB_RGB_WIN_LOCK_INDEX
#endif

#define RGB_Z_INDEX             KB_RGB_Z_INDEX
#define RGB_X_INDEX             KB_RGB_X_INDEX
#define RGB_C_INDEX             KB_RGB_C_INDEX

#define PROFILE_LED_MATRIX_LIST { RGB_Z_INDEX, RGB_X_INDEX, RGB_C_INDEX}

#define REPORT_RATE_LED_MATRIX_LIST {RGB_Z_INDEX, RGB_X_INDEX, RGB_C_INDEX}

#ifdef KB_LED_CAPS_LOCK_IO_MODE
#define LED_CAPS_LOCK_IO_MODE    KB_LED_CAPS_LOCK_IO_MODE
#define LED_CAPS_LOCK_PAD        KB_LED_CAPS_LOCK_PAD
#define LED_CAPS_LOCK_PORT       KB_LED_CAPS_LOCK_PORT
#define LED_CAPS_LOCK_PIN        KB_LED_CAPS_LOCK_PIN
#endif

#ifdef KB_LED_NUM_LOCK_IO_MODE
#define LED_NUM_LOCK_IO_MODE     KB_LED_NUM_LOCK_IO_MODE
#define LED_NUM_LOCK_PAD         KB_LED_NUM_LOCK_PAD
#define LED_NUM_LOCK_PORT        KB_LED_NUM_LOCK_PORT
#define LED_NUM_LOCK_PIN         KB_LED_NUM_LOCK_PIN
#endif

#ifdef KB_LED_MAC_IO_MODE
#define LED_MAC_IO_MODE     KB_LED_MAC_IO_MODE
#define LED_MAC_PAD         KB_LED_MAC_PAD
#define LED_MAC_PORT        KB_LED_MAC_PORT
#define LED_MAC_PIN         KB_LED_MAC_PIN
#endif

#ifdef KB_LED_WIN_IO_MODE
#define LED_WIN_IO_MODE     KB_LED_WIN_IO_MODE
#define LED_WIN_PAD         KB_LED_WIN_PAD
#define LED_WIN_PORT        KB_LED_WIN_PORT
#define LED_WIN_PIN         KB_LED_WIN_PIN
#endif

#ifdef KB_LED_WIN_LOCK_IO_MODE
#define LED_WIN_LOCK_IO_MODE     KB_LED_WIN_LOCK_IO_MODE
#define LED_WIN_LOCK_PAD         KB_LED_WIN_LOCK_PAD
#define LED_WIN_LOCK_PORT        KB_LED_WIN_LOCK_PORT
#define LED_WIN_LOCK_PIN         KB_LED_WIN_LOCK_PIN
#endif

#ifdef KB_SIDE_LED_VDD
#define SIDE_LED_VDD
#endif

#ifdef KB_SIDE_LED_USE_RGB_MATRIX
#define SIDE_LED_USE_RGB_MATRIX
#endif

#ifdef KB_RGBLED_NUM
#define RGBLED_NUM KB_RGBLED_NUM
#else
#define RGBLED_NUM 25
#endif

#ifdef KB_SIDE_LED_VDD_EN
#define SIDE_LED_VDD_EN  KB_SIDE_LED_VDD_EN
#else
#define SIDE_LED_VDD_EN  1
#endif

/* Use configured space key dead zone from keyboard config */
#define SPACE_ROW_INDEX      KB_SPACE_ROW_INDEX
#define SPACE_COL_INDEX      KB_SPACE_COL_INDEX
#define SPACE_TOP_DEATH_VAL  KB_SPACE_TOP_DEATH_VAL //(ADC:900-0.4 500-0.3 300-0.24 200-0.2  0-0.1)

/* Extra full-travel dead zone for stabilizer keys (added during calibration).
 * Default 0 / empty mask -> no extra dead zone for any key.
 */
#ifdef KB_EXTRA_DEAD_VAL
#define EXTRA_DEAD_VAL       KB_EXTRA_DEAD_VAL
#else
#define EXTRA_DEAD_VAL       0
#endif
#ifdef KB_EXTRA_DEAD_VAL_MASK
#define EXTRA_DEAD_VAL_MASK  KB_EXTRA_DEAD_VAL_MASK
#else
#define EXTRA_DEAD_VAL_MASK  { 0, 0, 0, 0, 0, 0 }
#endif

/* Long key (stabilizer) debounce for symmetric eager per-key mode. */
#ifdef KB_LONG_KEY_DEBOUNCE_ENABLE
#define LONG_KEY_DEBOUNCE_ENABLE
#define LONG_KEY_DEBOUNCE_TIME   KB_LONG_KEY_DEBOUNCE_TIME
#define LONG_KEY_DEBOUNCE_MASK   KB_LONG_KEY_DEBOUNCE_MASK
/* Override in the keyboard config, in unscaled travel units. Default: 0.4 mm. */
#ifndef SYM_EAGER_PK_MS_TOP_TRAVEL_THRESHOLD
#ifdef KB_TRAVEL_UNIT_005
#define SYM_EAGER_PK_MS_TOP_TRAVEL_THRESHOLD 400U /* 0.001 mm units */
#else
#define SYM_EAGER_PK_MS_TOP_TRAVEL_THRESHOLD 40U /* 0.01 mm units */
#endif
#endif
#endif

/*******************************hall adc config***********************************/
#define KEY_SCAN_FREQ             KB_KEY_SCAN_FREQ // From project config

#define ADC_SWITCH_TIME           KB_ADC_SWITCH_TIME

#define BUFFER_SIZE               KB_BUFFER_SIZE // The ring buffer size must be a power of two.
#define BUFFER_IDX                (KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_SWITCH_CH_COUNT)     // Number of ADC scan positions, including unused matrix positions.

/* Use configured ADC scan parameters from keyboard config */
#define KEY_SCAN_SWITCH_CH_COUNT  KB_KEY_SCAN_SWITCH_CH_COUNT
#define KEY_SCAN_ADC_BUFF_COUNT   KB_KEY_SCAN_ADC_BUFF_COUNT
#define KEY_SCAN_ADC_ONCE_TIMES   KB_KEY_SCAN_ADC_ONCE_TIMES
#define KEY_SCAN_ADC_ONCE_COUNT   KB_KEY_SCAN_ADC_ONCE_COUNT
#define KEY_SCAN_ADC16_COUNT      KB_KEY_SCAN_ADC16_COUNT

/* Use configured ADC channels from keyboard config */
#define KEY_SCAN_ADC0_CH          KB_KEY_SCAN_ADC0_CH /*ADC0 channels*/
#define KEY_SCAN_ADC1_CH          KB_KEY_SCAN_ADC1_CH /*ADC1 channels*/

/* Use configured analog switch control from keyboard config */
#define KEY_SCAN_SWITCH_BIT_COUNT KB_KEY_SCAN_SWITCH_BIT_COUNT // Number of GPIOs that select the analog multiplexer channel.
#define KEY_SCAN_SWITCH_BIT_VALS  KB_KEY_SCAN_SWITCH_BIT_VALS // PA12 PA14 PA15
#include "keycode.h"
#include "keychron_common.h"

#define xx      255
#ifdef KB_DIP_LAYER_ENABLE
#define DIP_LAYER_ENABLE
#endif
#ifdef KB_DIP_LAYER_ACTIVE_WIN
#define DIP_LAYER_ACTIVE_WIN
#endif
#ifdef KB_DIP_3POS_FUNC_ENABLE
#define THREE_CFG_SWITCH_ENABLE
#define DIP_3POS_FUNC_ENABLE
#ifdef KB_DIP_3POS_FIXED_PROFILE
#define DIP_3POS_FIXED_PROFILE
#endif
#ifdef KB_DIP_3POS_RAW_0_STATE
#define DIP_3POS_RAW_0_STATE KB_DIP_3POS_RAW_0_STATE
#else
#define DIP_3POS_RAW_0_STATE 0xFF
#endif
#ifdef KB_DIP_3POS_RAW_1_STATE
#define DIP_3POS_RAW_1_STATE KB_DIP_3POS_RAW_1_STATE
#else
#define DIP_3POS_RAW_1_STATE 1
#endif
#ifdef KB_DIP_3POS_RAW_2_STATE
#define DIP_3POS_RAW_2_STATE KB_DIP_3POS_RAW_2_STATE
#else
#define DIP_3POS_RAW_2_STATE 3
#endif
#ifdef KB_DIP_3POS_RAW_3_STATE
#define DIP_3POS_RAW_3_STATE KB_DIP_3POS_RAW_3_STATE
#else
#define DIP_3POS_RAW_3_STATE 2
#endif
#endif
#ifdef KB_DIP_3POS_DEFAULT_RATE
#define DIP_3POS_DEFAULT_RATE
#endif
#ifdef KB_TRAVEL_UNIT_005
#define TRAVEL_UNIT_005
#endif

/* Optional Hall zero-point drift compensation without a temperature sensor. */
#ifdef KB_TEMPERATURE_DRIFT_ENABLE
#define TEMPERATURE_DRIFT_ENABLE
#ifdef KB_TEMPERATURE_DRIFT_REFERENCE_KEYS
#define TEMPERATURE_DRIFT_REFERENCE_KEYS          KB_TEMPERATURE_DRIFT_REFERENCE_KEYS
#endif
#ifdef KB_TEMPERATURE_DRIFT_REFERENCE_KEY_COUNT
#define TEMPERATURE_DRIFT_REFERENCE_KEY_COUNT     KB_TEMPERATURE_DRIFT_REFERENCE_KEY_COUNT
#endif
#ifdef KB_TEMPERATURE_DRIFT_MIN_VALID_REFERENCES
#define TEMPERATURE_DRIFT_MIN_VALID_REFERENCES    KB_TEMPERATURE_DRIFT_MIN_VALID_REFERENCES
#endif
#ifdef KB_TEMPERATURE_DRIFT_TRIGGER_DROP
#define TEMPERATURE_DRIFT_TRIGGER_DROP            KB_TEMPERATURE_DRIFT_TRIGGER_DROP
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_ZERO_STEP
#define TEMPERATURE_DRIFT_MAX_ZERO_STEP           KB_TEMPERATURE_DRIFT_MAX_ZERO_STEP
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_TRAVEL
#define TEMPERATURE_DRIFT_MAX_TRAVEL              KB_TEMPERATURE_DRIFT_MAX_TRAVEL
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_ACTUATION
#define TEMPERATURE_DRIFT_MAX_ACTUATION           KB_TEMPERATURE_DRIFT_MAX_ACTUATION
#endif
#ifdef KB_TEMPERATURE_DRIFT_STARTUP_SETTLE_MS
#define TEMPERATURE_DRIFT_STARTUP_SETTLE_MS        KB_TEMPERATURE_DRIFT_STARTUP_SETTLE_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_CONFIRM_MS
#define TEMPERATURE_DRIFT_CONFIRM_MS               KB_TEMPERATURE_DRIFT_CONFIRM_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_EVAL_INTERVAL_MS
#define TEMPERATURE_DRIFT_EVAL_INTERVAL_MS         KB_TEMPERATURE_DRIFT_EVAL_INTERVAL_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_REFERENCE_AGREEMENT
#define TEMPERATURE_DRIFT_REFERENCE_AGREEMENT      KB_TEMPERATURE_DRIFT_REFERENCE_AGREEMENT
#endif
#ifdef KB_TEMPERATURE_DRIFT_KEY_STABLE_MS
#define TEMPERATURE_DRIFT_KEY_STABLE_MS            KB_TEMPERATURE_DRIFT_KEY_STABLE_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_KEY_STABLE_JITTER
#define TEMPERATURE_DRIFT_KEY_STABLE_JITTER        KB_TEMPERATURE_DRIFT_KEY_STABLE_JITTER
#endif
#ifdef KB_TEMPERATURE_DRIFT_FILTER_SHIFT
#define TEMPERATURE_DRIFT_FILTER_SHIFT             KB_TEMPERATURE_DRIFT_FILTER_SHIFT
#endif
#ifdef KB_TEMPERATURE_DRIFT_DEFERRED_MS
#define TEMPERATURE_DRIFT_DEFERRED_MS              KB_TEMPERATURE_DRIFT_DEFERRED_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_LOG_ENABLE
#define TEMPERATURE_DRIFT_LOG_ENABLE
#endif
#ifdef KB_TEMPERATURE_DRIFT_LOG_INTERVAL_MS
#define TEMPERATURE_DRIFT_LOG_INTERVAL_MS          KB_TEMPERATURE_DRIFT_LOG_INTERVAL_MS
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_ZONES
#define TEMPERATURE_DRIFT_MAX_ZONES                 KB_TEMPERATURE_DRIFT_MAX_ZONES
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_COLUMN_ZONES
#define TEMPERATURE_DRIFT_MAX_COLUMN_ZONES          KB_TEMPERATURE_DRIFT_MAX_COLUMN_ZONES
#endif
#ifdef KB_TEMPERATURE_DRIFT_MAX_ROW_ZONES
#define TEMPERATURE_DRIFT_MAX_ROW_ZONES             KB_TEMPERATURE_DRIFT_MAX_ROW_ZONES
#endif
#ifdef KB_TEMPERATURE_DRIFT_ZONE_MIN_KEYS
#define TEMPERATURE_DRIFT_ZONE_MIN_KEYS             KB_TEMPERATURE_DRIFT_ZONE_MIN_KEYS
#endif
#ifdef KB_TEMPERATURE_DRIFT_ZONE_MIN_AGREEMENT_PERCENT
#define TEMPERATURE_DRIFT_ZONE_MIN_AGREEMENT_PERCENT KB_TEMPERATURE_DRIFT_ZONE_MIN_AGREEMENT_PERCENT
#endif
#ifdef KB_TEMPERATURE_DRIFT_ZONE_MIN_ROWS
#define TEMPERATURE_DRIFT_ZONE_MIN_ROWS             KB_TEMPERATURE_DRIFT_ZONE_MIN_ROWS
#endif
#endif
#ifdef KB_DIP_2POS_FUNC_ENABLE
#define DIP_2POS_FUNC_ENABLE
#endif
/* Use configured ANALOG_MATRIX_MASK from keyboard config */
#define ANALOG_MATRIX_MASK  KB_ANALOG_MATRIX_MASK
#define ANALOG_MATRIX_ZERO_TRAVEL_DRIFT_CALIBRATION_ENABLE

/* Use configured MATRIX_INDEX_VALUE from keyboard config */
#define MATRIX_INDEX_VALUE  KB_MATRIX_INDEX_VALUE
