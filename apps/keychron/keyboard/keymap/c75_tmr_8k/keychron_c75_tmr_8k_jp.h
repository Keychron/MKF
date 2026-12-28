/**
 * @file keychron_c75_tmr_8k_jp.h
 * @brief Configuration for Keychron C75 TMR 8K (JIS JP Layout with Knob)
 *
 * Configuration Module Order:
 * 1. Product Information (USB Descriptor)
 * 2. Hardware Configuration (MCU, Pins, Drivers)
 * 3. Matrix Configuration (Rows, Cols, Mask)
 * 4. RGB/LED Configuration (LED Count, Positions, Colors)
 * 5. Keymap Configuration (Layouts)
 * 6. Profile Configuration (XInput, etc.)
 * 7. LED Driver Configuration (SNLED27351)
 *
 * IMPORTANT: This file must NOT include any headers that depend on config.h
 * to avoid circular dependency. All values must be raw literals or
 * forward-declared macros.
 */

#pragma once

/* Forward declare placeholder macros using raw values to avoid circular dependency.
 * KC_NO = 0x0000 (from keycode.h)
 * NO_LED = 255 (from rgb_matrix_types.h)
 * KCFG_NO = 255 (from linear.h)
 */
#define XXXX 0x0000
#define NLED 255
#define NCFG 255

/*------------------------------------------------------------------------------
 * Switch Configuration (Three-axis)
 *----------------------------------------------------------------------------*/
#define KB_TRAVEL_UNIT_005

#define SWITCHS_ID_NUM              1
#define SUPPORT_SWITCHS             0b1000000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      7500

/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             45000
#define SW0_DEFAULT_RANGE           35000
#define SW0_MIN_VALUE               3000
#define SW0_MAX_VALUE               50000
#define SW0_REF_ZERO_VAL            45194
#define SW0_REF_FULL_VAL            13951
#define SW0_FULL_TRAVEL_UNIT        3500
#define SW0_BTM_DEAD_TRAVEL         150
#define SW0_GAME_BTN_DEAD_VAL       1700
#define SW0_NORMAL_BTN_DEAD_VAL     1700
#define SW0_POLYNOMIAL              tmr_curve_polynomial_gaote_005RT

/* SW1 - Ciyu Gaming */
#define SW1_ZERO_TRAVEL             46000
#define SW1_DEFAULT_RANGE           30000
#define SW1_MIN_VALUE               3000
#define SW1_MAX_VALUE               50000
#define SW1_REF_ZERO_VAL            46439
#define SW1_REF_FULL_VAL            15787
#define SW1_FULL_TRAVEL_UNIT        3350
#define SW1_BTM_DEAD_TRAVEL         150
#define SW1_GAME_BTN_DEAD_VAL       1700
#define SW1_NORMAL_BTN_DEAD_VAL     1700
#define SW1_POLYNOMIAL              tmr_curve_polynomial_ciyugaming_005RT

/* SW2 - Wanciwang */
#define SW2_ZERO_TRAVEL             46000
#define SW2_DEFAULT_RANGE           30000
#define SW2_MIN_VALUE               8000
#define SW2_MAX_VALUE               50000
#define SW2_REF_ZERO_VAL            46160
#define SW2_REF_FULL_VAL            16855
#define SW2_FULL_TRAVEL_UNIT        3360
#define SW2_BTM_DEAD_TRAVEL         160
#define SW2_GAME_BTN_DEAD_VAL       1200
#define SW2_NORMAL_BTN_DEAD_VAL     1200
#define SW2_POLYNOMIAL              tmr_curve_polynomial_wanciwang_005RT

/* SW3 - Yulong */
#define SW3_ZERO_TRAVEL             46000
#define SW3_DEFAULT_RANGE           20000
#define SW3_MIN_VALUE               10000
#define SW3_MAX_VALUE               50000
#define SW3_REF_ZERO_VAL            46093
#define SW3_REF_FULL_VAL            25933
#define SW3_FULL_TRAVEL_UNIT        3100
#define SW3_BTM_DEAD_TRAVEL         100
#define SW3_GAME_BTN_DEAD_VAL       1100
#define SW3_NORMAL_BTN_DEAD_VAL     1100
#define SW3_POLYNOMIAL              tmr_curve_polynomial_yulong_005RT

/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x0460
#define KB_DEVICE_VER       0x0110
#define KB_PRODUCT_NAME     "Keychron C75 TMR 8K"
#define KB_PRODUCT_NAME_LEN 19      /* Character count (not including null) */
#define VIA_FIRMWARE_VERSION 0x00000001
/* USB String Descriptor for Product Name (UTF-16LE encoded) */
#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    /* bLength: (KB_PRODUCT_NAME_LEN * 2 + 2) = 40 bytes */ \
    0x28, \
    0x03,                                       /* bDescriptorType: String descriptor */ \
    'K', 0x00,                                 /* 'K' */ \
    'e', 0x00,                                 /* 'e' */ \
    'y', 0x00,                                 /* 'y' */ \
    'c', 0x00,                                 /* 'c' */ \
    'h', 0x00,                                 /* 'h' */ \
    'r', 0x00,                                 /* 'r' */ \
    'o', 0x00,                                 /* 'o' */ \
    'n', 0x00,                                 /* 'n' */ \
    ' ', 0x00,                                 /* ' ' */ \
    'C', 0x00,                                 /* 'C' */ \
    '7', 0x00,                                 /* '7' */ \
    '5', 0x00,                                 /* '5' */ \
    ' ', 0x00,                                 /* ' ' */ \
    'T', 0x00,                                 /* 'T' */ \
    'M', 0x00,                                 /* 'M' */ \
    'R', 0x00,                                 /* 'R' */ \
    ' ', 0x00,                                 /* ' ' */ \
    '8', 0x00,                                 /* '8' */ \
    'K', 0x00                                  /* 'K' */

/*##############################################################################
 * 2. HARDWARE CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 2.1 Matrix Dimensions
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_ROWS              6
#define KB_MATRIX_COLS              16

/*------------------------------------------------------------------------------
 * 2.2 Encoder Configuration
 *----------------------------------------------------------------------------*/
#define KB_NUM_ENCODERS             1

#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0       /* Encoder push button row */
#define KB_ENCODER_COL_INDEX        14
#define KB_ENCODER_RESOLUTIONS      { 4 }
#define KB_ENCODER_ADDR             (1 << KB_ENCODER_COL_INDEX)

/* Encoder GPIO Pins */
#define KB_ENCODER_SW_PAD           IOC_PAD_PA21    /* Button/Switch */
#define KB_ENCODER_SW_FUNC          IOC_PA21_FUNC_CTL_GPIO_A_21
#define KB_ENCODER_SW_PIN           21
#define KB_ENCODER_A_PAD            IOC_PAD_PA20    /* Encoder A */
#define KB_ENCODER_A_FUNC           IOC_PA20_FUNC_CTL_GPIO_A_20
#define KB_ENCODER_A_PIN            20
#define KB_ENCODER_B_PAD            IOC_PAD_PA19    /* Encoder B */
#define KB_ENCODER_B_FUNC           IOC_PA19_FUNC_CTL_GPIO_A_19
#define KB_ENCODER_B_PIN            19
#endif /* KB_NUM_ENCODERS > 0 */

/*------------------------------------------------------------------------------
 * 2.3 Driver Enable Flags
 *----------------------------------------------------------------------------*/
#define KB_LINEAR_FILTER_KALMAN
#define KB_AUDIO_PWM_DRIVER
#define KB_SNLED27351_DRIVER
// #define KB_DIP_LAYER_ENABLE
#define KB_DIP_3POS_FUNC_ENABLE
// #define PROFILE_COMB_KEY
// #define REPORT_RATE_COMB_KEY

/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 * Pin 0: Layer DIP switch
 * Pin 1-2: 3-position DIP switch (enabled when KB_DIP_3POS_FUNC_ENABLE is defined)
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9},  \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8}   \
}

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (SNLED27351)
 *----------------------------------------------------------------------------*/
#define KB_LED_DRIVER_COUNT     2  /* Number of LED driver chips. */
#define KB_DRIVER_CS_PINS  { \
    {IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30}, \
    {IOC_PA22_FUNC_CTL_GPIO_A_22, IOC_PAD_PA22, HPM_GPIO0, GPIO_DO_GPIOA, 22}  \
}
#define KB_DRIVER_EN_PINS  {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

/*------------------------------------------------------------------------------
 * 2.6 Indicator LED Pins (Optional - Comment out if not used)
 *----------------------------------------------------------------------------*/
/* Caps Lock uses RGB lighting instead of a dedicated GPIO. */
// #define KB_LED_CAPS_LOCK_IO_MODE    IOC_PY01_FUNC_CTL_GPIO_Y_01
// #define KB_LED_CAPS_LOCK_PAD        IOC_PAD_PY01
// #define KB_LED_CAPS_LOCK_PORT       GPIO_DO_GPIOY
// #define KB_LED_CAPS_LOCK_PIN        1

/* No dedicated Win Lock GPIO. */
// #define KB_LED_WIN_LOCK_IO_MODE     IOC_PA31_FUNC_CTL_GPIO_A_31
// #define KB_LED_WIN_LOCK_PAD         IOC_PAD_PA31
// #define KB_LED_WIN_LOCK_PORT        GPIO_DO_GPIOA
// #define KB_LED_WIN_LOCK_PIN         31

/*------------------------------------------------------------------------------
 * 2.7 Key Scan Switch GPIO Pins
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_GPIO_PINS  { \
    {IOC_PA12_FUNC_CTL_GPIO_A_12, IOC_PAD_PA12, HPM_GPIO0, GPIO_DO_GPIOA, 12}, \
    {IOC_PA14_FUNC_CTL_GPIO_A_14, IOC_PAD_PA14, HPM_GPIO0, GPIO_DO_GPIOA, 14}, \
    {IOC_PA15_FUNC_CTL_GPIO_A_15, IOC_PAD_PA15, HPM_GPIO0, GPIO_DO_GPIOA, 15}  \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/*------------------------------------------------------------------------------
 * 2.8 Hall ADC Pins
 *----------------------------------------------------------------------------*/
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB11, IOC_PAD_PB10, \
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04  \
}
#define KB_HALL_ADC_PIN_COUNT           12

/*------------------------------------------------------------------------------
 * 2.9 ADC / Key Scan Configuration
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8  /* Number of multiplexer channels scanned. */
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2       /* ADC buffer count */
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2  /* Samples taken per ADC channel. */
#define KB_KEY_SCAN_ADC_ONCE_COUNT      6  /* Channels sampled by each ADC. */
#define KB_KEY_SCAN_ADC16_COUNT         2       /* Number of 16-bit ADC modules */
#define KB_KEY_SCAN_ADC0_CH             {7, 6, 5, 4, 3, 2}      /* ADC0 channels */
#define KB_KEY_SCAN_ADC1_CH             {1, 11, 10, 9, 13, 0}   /* ADC1 channels */
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3  /* Number of multiplexer select GPIOs. */
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x1000U, 0x4000U, 0x8000U}  /* PA12, PA14, PA15 */

/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              600  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  64       /* BUFFER_SIZE must be a power of 2 */
#define TRAVEL_MIN_VAR           60      /* Default/fallback ADC minimum change */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      500     /* ADC threshold value */

/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 * JIS layout: 16 columns
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b0011111111111111,    \
        0b1111111111111111,    \
        0b0111111111111111,    \
        0b0101111111111111,    \
        0b0111111111111101,    \
        0b0111111101001111,    \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping (JIS - 16 columns)
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
    {{0,  12,  24,  36,  48,  60,  72,  84,  1,  13,  25,  37,  49,  61,  255,  255,}, \
     {2,  14,  26,  38,  50,  62,  74,  86,  3,  15,  27,  39,  51,  63,  73,   75,},  \
     {4,  16,  28,  40,  52,  64,  76,  88,  5,  17,  29,  41,  53,  65,  77,   255,}, \
     {6,  18,  30,  42,  54,  66,  78,  90,  7,  19,  31,  43,  55,  255, 79,   255,}, \
     {8,  255, 32,  44,  56,  68,  80,  92,  9,  21,  33,  45,  57,  69,  81,   255,}, \
     {10, 22,  34,  46,  255, 255, 82,  255, 11, 23,  35,  47,  59,  71,  83,   255,}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     85

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              60
#define KB_RGB_X_INDEX              61
#define KB_RGB_C_INDEX              62
#define CAPS_LOCK_INDEX             45
#define RGB_WIN_LOCK_INDEX          74
/* OS indicator default color: red */
#define OS_INDICATOR_DEFAULT_H      0x00
#define OS_INDICATOR_DEFAULT_S      0xFF
#define OS_INDICATOR_DEFAULT_V      0xFF
#define RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL 13
#define RGB_MATRIX_VAL_STEP 15

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (JIS Layout with Knob)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                              \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,  \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K015, K113, K114,  \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214,  \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313,  \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413,  \
    K500, K501, K502, K503,              K504,      K505, K506, K507, K508, K509, K510, K511   \
) {                                                                                            \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, XXXX}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K015, K113, K114}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, XXXX}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, K313, XXXX}, \
   {K400, XXXX, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, XXXX}, \
   {K500, K501, K502, K503, XXXX, XXXX, K504, XXXX, K505, K506, K507, K508, K509, K510, K511, XXXX}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (JIS Layout with Knob)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                              \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,  \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,  \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214,  \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313,  \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413,  \
    K500, K501, K502, K503,              K504,      K505, K506, K507, K508, K509, K510, K511   \
) {                                                                                            \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, NLED, NLED}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K014, K114}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, NLED}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, K313, NLED}, \
   {K400, NLED, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, NLED}, \
   {K500, K501, K502, K503, NLED, NLED, K504, NLED, K505, K506, K507, K508, K509, K510, K511, NLED}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
         0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14, \
        15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29, \
        30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44, \
        45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,       57,  58, \
        59,       60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,  72, \
        73,  74,  75,  76,            77,       78,  79,  80,  81,  82,  83,  84

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions (85 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {3,  0}, {18,   0}, {32,   0}, {46,   0}, {60,   0}, {81,   0}, {95,   0}, {109,   0},  {123,   0}, {140,   0}, {154,   0}, {168,   0}, {182,   0}, {203,   0}, {204,  12}, \
    {3, 12}, {17,  12}, {31,  12}, {45,  12}, {59,  12}, {73,  12}, {87,  12}, {101,  12},  {115,  12}, {129,  12}, {143,  12}, {157,  12}, {171,  12}, {185,  12}, {224,  12}, \
    {5, 24}, {24,  24}, {38,  24}, {52,  24}, {66,  24}, {80,  24}, {94,  24}, {108,  24},  {122,  24}, {136,  24}, {150,  24}, {164,  24}, {178,  24}, {204,  24}, {224,  24}, \
    {6, 36}, {25,  36}, {39,  36}, {53,  36}, {67,  36}, {81,  36}, {95,  36}, {109,  36},  {123,  36}, {137,  36}, {151,  36}, {165,  36}, {176,  36},             {224,  36}, \
    {10,48},            {32,  48}, {46,  48}, {60,  48}, {74,  48}, {88,  48}, {102,  48},  {116,  48}, {130,  48}, {144,  48}, {158,  48}, {168,  48}, {182,  48}, {210,  48}, \
    {4, 60}, {18,  60}, {39,  60}, {53,  60},                       {95,  60},              {123,  60}, {137,  60}, {151,  60}, {168,  60}, {182,  60}, {210,  60}, {224,  60}  \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags (85 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04, \
    0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04,             0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04  \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors (85 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_YLW, \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, \
    DC_YLW, DC_YLW, DC_YLW, DC_YLW,                 DC_BLU,         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW  \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region (85 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,            0, \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,     0,                   0,            0,     0,     0,     0,     0,     0,     0  \
}

/*------------------------------------------------------------------------------
 * 4.9 SNLED27351 LED Driver Mapping (85 LEDs)
 * Format: {driver_index, R_address, G_address, B_address}
 *----------------------------------------------------------------------------*/
#define SNLED27351_CURRENT_TUNE \
    { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40 }

#define KB_SNLED27351_LEDS { \
    {0, SW7_15,  SW9_15,  SW8_15}, \
    {0, SW7_14,  SW9_14,  SW8_14}, \
    {0, SW7_13,  SW9_13,  SW8_13}, \
    {0, SW7_12,  SW9_12,  SW8_12}, \
    {0, SW7_11,  SW9_11,  SW8_11}, \
    {0, SW7_10,  SW9_10,  SW8_10}, \
    {0, SW7_9,   SW9_9,   SW8_9 }, \
    {0, SW7_8,   SW9_8,   SW8_8 }, \
    {0, SW7_7,   SW9_7,   SW8_7 }, \
    {0, SW7_6,   SW9_6,   SW8_6 }, \
    {0, SW7_5,   SW9_5,   SW8_5 }, \
    {0, SW7_4,   SW9_4,   SW8_4 }, \
    {0, SW7_3,   SW9_3,   SW8_3 }, \
    {0, SW7_2,   SW9_2,   SW8_2 }, \
    {0, SW7_1,   SW9_1,   SW8_1 }, \
\
    {0, SW1_15,  SW3_15,  SW2_15}, \
    {0, SW1_14,  SW3_14,  SW2_14}, \
    {0, SW1_13,  SW3_13,  SW2_13}, \
    {0, SW1_12,  SW3_12,  SW2_12}, \
    {0, SW1_11,  SW3_11,  SW2_11}, \
    {0, SW1_10,  SW3_10,  SW2_10}, \
    {0, SW1_9,   SW3_9,   SW2_9 }, \
    {0, SW1_8,   SW3_8,   SW2_8 }, \
    {0, SW1_7,   SW3_7,   SW2_7 }, \
    {0, SW1_6,   SW3_6,   SW2_6 }, \
    {0, SW1_5,   SW3_5,   SW2_5 }, \
    {0, SW1_4,   SW3_4,   SW2_4 }, \
    {0, SW1_3,   SW3_3,   SW2_3 }, \
    {0, SW1_2,   SW3_2,   SW2_2 }, \
    {0, SW1_1,   SW3_1,   SW2_1 }, \
\
    {0, SW4_15,  SW6_15,  SW5_15}, \
    {0, SW4_14,  SW6_14,  SW5_14}, \
    {0, SW4_13,  SW6_13,  SW5_13}, \
    {0, SW4_12,  SW6_12,  SW5_12}, \
    {0, SW4_11,  SW6_11,  SW5_11}, \
    {0, SW4_10,  SW6_10,  SW5_10}, \
    {0, SW4_9,   SW6_9,   SW5_9 }, \
    {0, SW4_8,   SW6_8,   SW5_8 }, \
    {0, SW4_7,   SW6_7,   SW5_7 }, \
    {0, SW4_6,   SW6_6,   SW5_6 }, \
    {0, SW4_5,   SW6_5,   SW5_5 }, \
    {0, SW4_4,   SW6_4,   SW5_4 }, \
    {0, SW4_3,   SW6_3,   SW5_3 }, \
    {0, SW4_2,   SW6_2,   SW5_2 }, \
    {0, SW4_1,   SW6_1,   SW5_1 }, \
\
    {1, SW1_15,  SW3_15,  SW2_15}, \
    {1, SW1_14,  SW3_14,  SW2_14}, \
    {1, SW1_13,  SW3_13,  SW2_13}, \
    {1, SW1_12,  SW3_12,  SW2_12}, \
    {1, SW1_11,  SW3_11,  SW2_11}, \
    {1, SW1_10,  SW3_10,  SW2_10}, \
    {1, SW1_9,   SW3_9,   SW2_9 }, \
    {1, SW1_8,   SW3_8,   SW2_8 }, \
    {1, SW1_7,   SW3_7,   SW2_7 }, \
    {1, SW1_6,   SW3_6,   SW2_6 }, \
    {1, SW1_5,   SW3_5,   SW2_5 }, \
    {1, SW1_4,   SW3_4,   SW2_4 }, \
    {1, SW1_3,   SW3_3,   SW2_3 }, \
    {1, SW1_2,   SW3_2,   SW2_2 }, \
\
    {1, SW7_15,  SW9_15,  SW8_15}, \
    {1, SW7_13,  SW9_13,  SW8_13}, \
    {1, SW7_12,  SW9_12,  SW8_12}, \
    {1, SW7_11,  SW9_11,  SW8_11}, \
    {1, SW7_10,  SW9_10,  SW8_10}, \
    {1, SW7_9,   SW9_9,   SW8_9 }, \
    {1, SW7_8,   SW9_8,   SW8_8 }, \
    {1, SW7_7,   SW9_7,   SW8_7 }, \
    {1, SW7_6,   SW9_6,   SW8_6 }, \
    {1, SW7_5,   SW9_5,   SW8_5 }, \
    {1, SW7_4,   SW9_4,   SW8_4 }, \
    {1, SW7_3,   SW9_3,   SW8_3 }, \
    {1, SW7_2,   SW9_2,   SW8_2 }, \
    {1, SW7_1,   SW9_1,   SW8_1 }, \
\
    {1, SW4_15,  SW6_15,  SW5_15}, \
    {1, SW4_14,  SW6_14,  SW5_14}, \
    {1, SW4_13,  SW6_13,  SW5_13}, \
    {1, SW4_12,  SW6_12,  SW5_12}, \
    {1, SW4_9,   SW6_9,   SW5_9 }, \
    {1, SW4_7,   SW6_7,   SW5_7 }, \
    {1, SW4_6,   SW6_6,   SW5_6 }, \
    {1, SW4_5,   SW6_5,   SW5_5 }, \
    {1, SW4_4,   SW6_4,   SW5_4 }, \
    {1, SW4_3,   SW6_3,   SW5_3 }, \
    {1, SW4_2,   SW6_2,   SW5_2 }, \
    {1, SW4_1,   SW6_1,   SW5_1 }  \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION (JIS Layout)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer (JIS)
 * JIS-specific keys: KC_INT3 (Yen), KC_INT1 (Ro), KC_INT4, KC_INT5
 *----------------------------------------------------------------------------*/
#define KC_OSSW_ENABLE

#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,   KC_MUTE, \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_INT3,  KC_BSPC,  KC_PGUP, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_ENT,   KC_PGDN, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,            KC_HOME, \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_INT1,  KC_RSFT,  KC_UP,   \
        KC_LCTL,  KC_LWIN,  KC_LALT,  KC_INT5,                      KC_SPC,             KC_INT4,  KC_RALT,  MO(WIN_FN),KC_RCTL, KC_LEFT,  KC_DOWN,  KC_RGHT)

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer (JIS)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
        _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  RGB_TOG, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______,            KC_END,  \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  GU_TOGG,  _______,  _______,                      _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______)
#define KB_KEYMAP_RESERVE_VAL \
        KEYMAP(\
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______,_______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,            _______, \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______, \
        _______,  _______,  _______,  _______,                      _______,            _______,  _______,  _______,  _______,    _______,  _______,  _______) 
               
/*------------------------------------------------------------------------------
 * 5.3 Mac Base Layer (JIS)
 * Mac JIS keys: KC_LNG1 (Kana), KC_LNG2 (Eisu).
 *----------------------------------------------------------------------------*/
#ifndef KB_WIN_ONLY
#define KB_KEYMAP_MAC_0 \
    KEYMAP( \
        KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_DEL,   KC_MUTE, \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_INT3,  KC_BSPC,  KC_PGUP, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_ENT,   KC_PGDN, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,            KC_HOME, \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_INT1,  KC_RSFT,  KC_UP,   \
        KC_LCTL,  KC_LOPTN, KC_LCMMD, KC_LNG2,                      KC_SPC,             KC_LNG1,  KC_RCMMD, MO(MAC_FN),KC_RCTL, KC_LEFT,  KC_DOWN,  KC_RGHT)

/*------------------------------------------------------------------------------
 * 5.4 Mac FN Layer (JIS)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP( \
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,  RGB_TOG, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,  _______,  _______,            KC_END,  \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,                      _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______)
#endif /* !KB_WIN_ONLY */

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,                         0,                0,       0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,                         0,                0,       0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, XB_MEMU, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       0, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                XB_XBOX, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,    0,       XB_R3,   XB_UP, \
        XB_LT,   0,       0,       0,                         0,                0,       0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT)

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
