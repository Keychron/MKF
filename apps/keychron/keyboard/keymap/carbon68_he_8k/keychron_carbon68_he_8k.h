/**
 * @file keychron_carbon68_he_8k.h
 * @brief Configuration for Keychron Carbon 68 HE 8K
 *
 * Configuration Module Order:
 * 1. Product Information (USB Descriptor)
 * 2. Hardware Configuration (MCU, Pins, Drivers)
 * 3. Matrix Configuration (Rows, Cols, Mask)
 * 4. RGB/LED Configuration (LED Count, Positions, Colors)
 * 5. Keymap Configuration (Layouts)
 * 6. Profile Configuration (XInput, etc.)
 * 7. LED Driver Configuration (WB20144P)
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
#define MULTI_SWITCH_ENABLE

#ifdef MULTI_SWITCH_ENABLE
#define SWITCHS_ID_NUM              4
#define SUPPORT_SWITCHS             0b1111000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      7000
#define ZERO_TRAVEL_DEAD_ZONE       80   /* reduced from default 120; 120 ADC > 0.1mm equiv, causes ~0.17mm physical dead zone */

/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             53400
#define SW0_DEFAULT_RANGE           25800
#define SW0_MIN_VALUE               21000
#define SW0_MAX_VALUE               60000
#define SW0_REF_ZERO_VAL            53363
#define SW0_REF_FULL_VAL            27818
#define SW0_FULL_TRAVEL_UNIT        3500
#define SW0_BTM_DEAD_TRAVEL         50
#define SW0_GAME_BTN_DEAD_VAL       1000
#define SW0_NORMAL_BTN_DEAD_VAL     1000
#define SW0_POLYNOMIAL              cy101_curve_polynomial_gaote_1_005RT

/* SW1 - Ciyu Gaming */
#define SW1_ZERO_TRAVEL             54210
#define SW1_DEFAULT_RANGE           18500
#define SW1_MIN_VALUE               23000
#define SW1_MAX_VALUE               62000
#define SW1_REF_ZERO_VAL            54189
#define SW1_REF_FULL_VAL            35750
#define SW1_FULL_TRAVEL_UNIT        3500
#define SW1_BTM_DEAD_TRAVEL         0
#define SW1_GAME_BTN_DEAD_VAL       1500
#define SW1_NORMAL_BTN_DEAD_VAL     1500
#define SW1_POLYNOMIAL              cy101_curve_polynomial_ciyu_005RT

/* SW2 - Wanciwang */
#define SW2_ZERO_TRAVEL             54990
#define SW2_DEFAULT_RANGE           19300
#define SW2_MIN_VALUE               28000
#define SW2_MAX_VALUE               63000
#define SW2_REF_ZERO_VAL            56214
#define SW2_REF_FULL_VAL            36166
#define SW2_FULL_TRAVEL_UNIT        3400
#define SW2_BTM_DEAD_TRAVEL         0
#define SW2_GAME_BTN_DEAD_VAL       1500
#define SW2_NORMAL_BTN_DEAD_VAL     1500
#define SW2_POLYNOMIAL              cy101_curve_polynomial_wanciwang_005RT
/* SW3 - Yulong */
#define SW3_ZERO_TRAVEL             54500
#define SW3_DEFAULT_RANGE           14780
#define SW3_MIN_VALUE               30000
#define SW3_MAX_VALUE               60000
#define SW3_REF_ZERO_VAL            57133
#define SW3_REF_FULL_VAL            42399
#define SW3_FULL_TRAVEL_UNIT        3100
#define SW3_BTM_DEAD_TRAVEL         0
#define SW3_GAME_BTN_DEAD_VAL       1500
#define SW3_NORMAL_BTN_DEAD_VAL     1500
#define SW3_POLYNOMIAL              cy101_curve_polynomial_yulong_005RT
#endif
/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x0472
#define KB_DEVICE_VER       0x0102
#define KB_PRODUCT_NAME     "Keychron Carbon 68 HE 8K"
#define KB_PRODUCT_NAME_LEN 24      /* Character count (not including null) */

/* USB String Descriptor for Product Name (UTF-16LE encoded) */
#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    /* bLength: (KB_PRODUCT_NAME_LEN * 2 + 2) = 50 bytes */ \
    0x32, \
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
    'a', 0x00,                                 /* 'a' */ \
    'r', 0x00,                                 /* 'r' */ \
    'b', 0x00,                                 /* 'b' */ \
    'o', 0x00,                                 /* 'o' */ \
    'n', 0x00,                                 /* 'n' */ \
    ' ', 0x00,                                 /* ' ' */ \
    '6', 0x00,                                 /* '6' */ \
    '8', 0x00,                                 /* '8' */ \
    ' ', 0x00,                                 /* ' ' */ \
    'H', 0x00,                                 /* 'H' */ \
    'E', 0x00,                                 /* 'E' */ \
    ' ', 0x00,                                 /* ' ' */ \
    '8', 0x00,                                 /* '8' */ \
    'K', 0x00                                  /* 'K' */

/*##############################################################################
 * 2. HARDWARE CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 2.1 Matrix Dimensions
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_ROWS              5
#define KB_MATRIX_COLS              15
#define BL_TRIG_KEY KC_END
#define KB_FACTORY_TEST_EXIT_REQUIRES_FN
/*------------------------------------------------------------------------------
 * 2.2 Encoder Configuration
 *----------------------------------------------------------------------------*/
#define KB_NUM_ENCODERS             0

#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0       /* Encoder push button row */
#define KB_ENCODER_COL_INDEX        13
#define KB_ENCODER_RESOLUTIONS      { 4 }
#define KB_ENCODER_ADDR             (1 << KB_ENCODER_COL_INDEX)

/* Encoder GPIO Pins */
#define KB_ENCODER_SW_PAD           IOC_PAD_PA18    /* Button/Switch */
#define KB_ENCODER_SW_FUNC          IOC_PA18_FUNC_CTL_GPIO_A_18
#define KB_ENCODER_SW_PIN           18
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
#define KB_WB20144P_DRIVER
#define KB_WB20144P_DRIVER_COUNT 2   /* Two WB20144P chips in cascade */
#define KB_DIP_LAYER_ENABLE
#define KB_DIP_LAYER_ACTIVE_WIN
// #define KB_DIP_3POS_FUNC_ENABLE  /* The three-position mode requires three DIP inputs. */
#define PROFILE_COMB_KEY
#define REPORT_RATE_COMB_KEY

/* This five-row matrix has no function-key row, so the combo coordinates differ from the Q1. */
/* Profile combo: FN + P + Z/X/C */
#define PROF_TRIG_KEY_ROW   1       /* P: row 1, column 10. */
#define PROF_TRIG_KEY_COL   10
#define PROF_1_KEY_ROW      3       /* Z: row 3, column 2. */
#define PROF_1_KEY_COL      2
#define PROF_2_KEY_ROW      3       /* X: row 3, column 3. */
#define PROF_2_KEY_COL      3
#define PROF_3_KEY_ROW      3       /* C: row 3, column 4. */
#define PROF_3_KEY_COL      4
/* Report rate combo: FN + K + Z/X/C */
#define RATE_TRIG_KEY_ROW   2       /* K: row 2, column 8. */
#define RATE_TRIG_KEY_COL   8
#define RATE_1_KEY_ROW      3       /* Z: row 3, column 2. */
#define RATE_1_KEY_COL      2
#define RATE_2_KEY_ROW      3       /* X: row 3, column 3. */
#define RATE_2_KEY_COL      3
#define RATE_3_KEY_ROW      3       /* C: row 3, column 4. */
#define RATE_3_KEY_COL      4
#define J_KEY_ROW   2
#define Z_KEY_ROW   3
/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA15_FUNC_CTL_GPIO_A_15, IOC_PAD_PA15, HPM_GPIO0, GPIO_DO_GPIOA, 15},   \
}
/* Disabled DIP entries:
    {IOC_PY02_FUNC_CTL_GPIO_Y_02, IOC_PAD_PY02, HPM_GPIO0, GPIO_DO_GPIOY, 02},
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9}
} */

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (WB20144P)
 *----------------------------------------------------------------------------*/
// #define KB_LED_DRIVER_COUNT     2      /* Legacy driver count */
// #define KB_DRIVER_CS_PINS  { \
//     {IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30}, \
// }
// #define KB_DRIVER_EN_PINS  {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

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
    {IOC_PA11_FUNC_CTL_GPIO_A_11, IOC_PAD_PA11, HPM_GPIO0, GPIO_DO_GPIOA, 11}, \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9},  \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8}   \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/*------------------------------------------------------------------------------
 * 2.8 Hall ADC Pins
 *----------------------------------------------------------------------------*/
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB11,IOC_PAD_PB10,\
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06\
}
#define KB_HALL_ADC_PIN_COUNT           10

/*------------------------------------------------------------------------------    
 * 2.9 ADC / Key Scan Configuration
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8  /* Number of multiplexer channels scanned. */
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2       /* ADC buffer count */
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2  /* Samples taken per ADC channel. */
#define KB_KEY_SCAN_ADC_ONCE_COUNT      5  /* Channels sampled by each ADC. */
#define KB_KEY_SCAN_ADC16_COUNT         2       /* Number of 16-bit ADC modules */
#define KB_KEY_SCAN_ADC0_CH             {7, 6, 5, 4, 3}       /* ADC0 channels */
#define KB_KEY_SCAN_ADC1_CH             {2, 1, 11, 10, 9}   /* ADC1 channels */
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3  /* Number of multiplexer select GPIOs. */
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x0800U, 0x0200U, 0x0100U}  /* PA11, PA09, PA08 */
/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              420  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  64       /* BUFFER_SIZE must be a power of 2 */

#define TRAVEL_MIN_VAR_TOP       70      /* segment 1: travel 0-300 (unit 0.001 mm); 150-241 counts/0.1mm -> 23-37 um dead band */
#define TRAVEL_MIN_VAR_MID       60      /* segment 2: travel 301-2500; 241-900 counts/0.1mm -> 5.6-21 um */
#define TRAVEL_MIN_VAR_BOTTOM    47      /* segment 3: travel 2501+; 971-2016 counts/0.1mm -> 2.2-4.6 um */
#define TRAVEL_MIN_VAR_SPLIT     300     /* boundary 1: 0.3 mm (measured weak-sensitivity zone ends here) */
#define TRAVEL_MIN_VAR_SPLIT2    2500    /* boundary 2: 2.5 mm */
/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          4
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      500     /* ADC threshold value */

/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b111111111111111, \
        0b111111111111111, \
        0b101111111111111, \
        0b111111111111101, \
        0b111111001000111, \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
      {{0,  10,  20,  30,  40,  50,  60,  70,  1,   11,  21,  31,  41,  51,  61}, \
       {2,  12,  22,  32,  42,  52,  62,  72,  3,   13,  23,  33,  43,  53,  63}, \
       {4,  14,  24,  34,  44,  54,  64,  74,  5,   15,  25,  35,  45,  xx,  65}, \
       {6,  xx,  26,  36,  46,  56,  66,  76,  7,   17,  27,  37,  47,  57,  67}, \
       {8,  18,  28,  xx,  xx,  xx,  68,  xx,  xx,   9,  19,  29,  39,  49,  69}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     68

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX 45
#define KB_RGB_X_INDEX 46
#define KB_RGB_C_INDEX 47
#define CAPS_LOCK_INDEX 30
#define RGB_WIN_LOCK_INDEX 59

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (5 rows by 15 columns)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                              \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,     \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,     \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,       K213,     \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313,     \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409      \
) {                                                                                                 \
    {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,},    \
    {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,},    \
    {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, XXXX, K213,},    \
    {K300, XXXX, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313,},    \
    {K400, K401, K402, XXXX, XXXX, XXXX, K403, XXXX, XXXX, K404, K405, K406, K407, K408, K409,},    \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (5 rows by 15 columns)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                              \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,     \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,     \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,       K213,     \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313,     \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409      \
) {                                                                                                 \
    {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,},    \
    {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,},    \
    {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, NLED, K213,},    \
    {K300, NLED, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313,},    \
    {K400, K401, K402, NLED, NLED, NLED, K403, NLED, NLED, K404, K405, K406, K407, K408, K409,},    \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
        0,   1,  2,   3,   4,   5,  6,   7,   8,  9, 10, 11,  12, 13, 14,\
        15, 16, 17, 18,  19,  20,  21, 22,  23,  24, 25, 26, 27,  28, 29,\
        30, 31, 32, 33,  34,  35,  36, 37,  38,  39, 40, 41, 42,      43,\
        44,     45, 46,  47,  48,  49, 50,  51,  52, 53, 54, 55,  56, 57,\    
        58, 59, 60 ,                61,           62, 63, 64, 65,  66, 67\

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
        {3,  0}, {17,   0}, {31,   0}, {45,   0}, {59,   0}, {73,   0}, {87,   0}, {101,   0},  {115,   0}, {129,   0}, {143,   0}, {157,   0}, {171,   0}, {204,   0}, {224,   0},\
        {5, 12}, {24,  12}, {38,  12}, {52,  12}, {66,  12}, {80,  12}, {94,  12}, {108,  12},  {122,  12}, {135,  12}, {150,  12}, {164,  12}, {175,  12}, {205,  12}, {224,  12},\
        {6, 24}, {25,  24}, {39,  24}, {53,  24}, {67,  24}, {81,  24}, {95,  24}, {109,  24},  {123,  24}, {137,  24}, {151,  24}, {165,  24},             {204,  24}, {224,  24},\
        {4, 36},            {32,  36}, {46,  36}, {60,  36}, {74,  36}, {88,  36}, {102,  36},  {116,  36}, {130,  36}, {144,  36}, {158,  36}, {176,  36}, {211,  36}, {224,  36},\
        {4, 48}, {18,  48}, {39,  48},                                  {93,  48},                          {141,  48}, {155,  48}, {169,  48}, {196,  48}, {211,  48}, {224,  48},\
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x05, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x05,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04, \
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04,\
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
        DC_RED, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW,\
        DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW,\
        DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED,         DC_YLW,\
        DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW,\
        DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                 DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW\
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
        0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,\
        0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,\
        0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,            0,\
        0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,\
        0,     0,     0,                          0,                   0,     0,     0,     0,     0,     0 \
}

/*------------------------------------------------------------------------------
 * 4.9 WB20144P LED Driver Mapping (68 LEDs)
 * Format: {driver, R, G, B}  with R/G/B = GRID_row * 16 + SEG_col
 *         written via the GRIDx_SEGy helpers from wb20144p.h.
 *----------------------------------------------------------------------------*/
#define KB_WB20144P_LEDS { \
    /* Row 0 – L→R: Esc 1 2 3 4 5 6 7 8 9 0 - = Bkspc */ \
    {1, GRID7_SEG16, GRID9_SEG16, GRID8_SEG16},\
    {1, GRID7_SEG15, GRID9_SEG15, GRID8_SEG15},\
    {1, GRID7_SEG14, GRID9_SEG14, GRID8_SEG14},\
    {1, GRID7_SEG13, GRID9_SEG13, GRID8_SEG13},\
    {1, GRID7_SEG12, GRID9_SEG12, GRID8_SEG12},\
    {1, GRID7_SEG11, GRID9_SEG11, GRID8_SEG11},\
    {1, GRID7_SEG10, GRID9_SEG10, GRID8_SEG10},\
    {1, GRID7_SEG9,  GRID9_SEG9,  GRID8_SEG9 },\
    {1, GRID7_SEG8,  GRID9_SEG8,  GRID8_SEG8 },\
    {1, GRID7_SEG7,  GRID9_SEG7,  GRID8_SEG7 },\
    {1, GRID7_SEG6,  GRID9_SEG6,  GRID8_SEG6 },\
    {1, GRID7_SEG5,  GRID9_SEG5,  GRID8_SEG5 },\
    {1, GRID7_SEG4,  GRID9_SEG4,  GRID8_SEG4 },\
    {1, GRID7_SEG3,  GRID9_SEG3,  GRID8_SEG3 },\
    {1, GRID7_SEG2,  GRID9_SEG2,  GRID8_SEG2 },\
    /* Row 1 – R→L: \ ] [ P O I U Y T R E W Q Tab */ \
    {1, GRID4_SEG16, GRID6_SEG16, GRID5_SEG16},\
    {1, GRID4_SEG15, GRID6_SEG15, GRID5_SEG15},\
    {1, GRID4_SEG14, GRID6_SEG14, GRID5_SEG14},\
    {1, GRID4_SEG13, GRID6_SEG13, GRID5_SEG13},\
    {1, GRID4_SEG12, GRID6_SEG12, GRID5_SEG12},\
    {1, GRID4_SEG11, GRID6_SEG11, GRID5_SEG11},\
    {1, GRID4_SEG10, GRID6_SEG10, GRID5_SEG10},\
    {1, GRID4_SEG9,  GRID6_SEG9,  GRID5_SEG9 },\
    {1, GRID4_SEG8,  GRID6_SEG8,  GRID5_SEG8 },\
    {1, GRID4_SEG7,  GRID6_SEG7,  GRID5_SEG7 },\
    {1, GRID4_SEG6,  GRID6_SEG6,  GRID5_SEG6 },\
    {1, GRID4_SEG5,  GRID6_SEG5,  GRID5_SEG5 },\
    {1, GRID4_SEG4,  GRID6_SEG4,  GRID5_SEG4 },\
    {1, GRID4_SEG3,  GRID6_SEG3,  GRID5_SEG3 },\
    {1, GRID4_SEG2,  GRID6_SEG2,  GRID5_SEG2 },\
    /* Row 2 – L→R: Caps A S D F G H J K L ; ' Enter */ \
    {0, GRID7_SEG16, GRID9_SEG16, GRID8_SEG16},\
    {0, GRID7_SEG15, GRID9_SEG15, GRID8_SEG15},\
    {0, GRID7_SEG14, GRID9_SEG14, GRID8_SEG14},\
    {0, GRID7_SEG13, GRID9_SEG13, GRID8_SEG13},\
    {0, GRID7_SEG12, GRID9_SEG12, GRID8_SEG12},\
    {0, GRID7_SEG11, GRID9_SEG11, GRID8_SEG11},\
    {0, GRID7_SEG10, GRID9_SEG10, GRID8_SEG10},\
    {0, GRID7_SEG9,  GRID9_SEG9,  GRID8_SEG9 },\
    {0, GRID7_SEG8,  GRID9_SEG8,  GRID8_SEG8 },\
    {0, GRID7_SEG7,  GRID9_SEG7,  GRID8_SEG7 },\
    {0, GRID7_SEG6,  GRID9_SEG6,  GRID8_SEG6 },\
    {0, GRID7_SEG5,  GRID9_SEG5,  GRID8_SEG5 },\
    {0, GRID7_SEG4,  GRID9_SEG4,  GRID8_SEG4 },\
    {0, GRID7_SEG2,  GRID9_SEG2,  GRID8_SEG2 },\
    /* Row 3 – R→L: RShift / . , M N B V C X Z LShift (col1,11=no key) */ \
    {0, GRID4_SEG16, GRID6_SEG16, GRID5_SEG16},\
    {0, GRID4_SEG14, GRID6_SEG14, GRID5_SEG14},\
    {0, GRID4_SEG13, GRID6_SEG13, GRID5_SEG13},\
    {0, GRID4_SEG12, GRID6_SEG12, GRID5_SEG12},\
    {0, GRID4_SEG11, GRID6_SEG11, GRID5_SEG11},\
    {0, GRID4_SEG10, GRID6_SEG10, GRID5_SEG10},\
    {0, GRID4_SEG9,  GRID6_SEG9,  GRID5_SEG9 },\
    {0, GRID4_SEG8,  GRID6_SEG8,  GRID5_SEG8 },\
    {0, GRID4_SEG7,  GRID6_SEG7,  GRID5_SEG7 },\
    {0, GRID4_SEG6,  GRID6_SEG6,  GRID5_SEG6 },\
    {0, GRID4_SEG5,  GRID6_SEG5,  GRID5_SEG5 },\
    {0, GRID4_SEG4,  GRID6_SEG4,  GRID5_SEG4 },\
    {0, GRID4_SEG3,  GRID6_SEG3,  GRID5_SEG3 },\
    {0, GRID4_SEG2,  GRID6_SEG2,  GRID5_SEG2 },\
    /* Row 4 – L→R: LShift Fn Space Bkspc (col0,1,3,4,5,7,8=no key) */ \
    {0, GRID1_SEG16, GRID3_SEG16, GRID2_SEG16},\
    {0, GRID1_SEG15, GRID3_SEG15, GRID2_SEG15},\
    {0, GRID1_SEG14, GRID3_SEG14, GRID2_SEG14},\
    {0, GRID1_SEG10, GRID3_SEG10, GRID2_SEG10},\
    {0, GRID1_SEG7,  GRID3_SEG7,  GRID2_SEG7 },\
    {0, GRID1_SEG6,  GRID3_SEG6,  GRID2_SEG6 },\
    {0, GRID1_SEG5,  GRID3_SEG5,  GRID2_SEG5 },\
    {0, GRID1_SEG4,  GRID3_SEG4,  GRID2_SEG4 },\
    {0, GRID1_SEG3,  GRID3_SEG3,  GRID2_SEG3 },\
    {0, GRID1_SEG2,  GRID3_SEG2,  GRID2_SEG2 },\
}
/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
               KC_ESC ,  KC_1   ,   KC_2   ,  KC_3   ,  KC_4   ,  KC_5   ,  KC_6    , KC_7   ,  KC_8   ,  KC_9   ,  KC_0   ,     KC_MINS,  KC_EQL ,   KC_BSPC,   KC_DEL,  \
               KC_TAB,   KC_Q   ,   KC_W   ,  KC_E   ,  KC_R   ,  KC_T   ,  KC_Y    , KC_U   ,  KC_I   ,  KC_O   ,  KC_P   ,     KC_LBRC,  KC_RBRC,   KC_NUHS ,   KC_END,  \
               KC_CAPS,  KC_A   ,   KC_S   ,  KC_D   ,  KC_F   ,  KC_G   ,  KC_H    , KC_J   ,  KC_K   ,  KC_L   ,  KC_SCLN,     KC_QUOT,  KC_ENT,              KC_PGUP, \
               KC_LSFT,  KC_Z   ,  KC_X   ,  KC_C   ,  KC_V   ,  KC_B    , KC_N   ,  KC_M   ,  KC_COMM,  KC_DOT ,     KC_SLSH,  KC_RSFT,   KC_UP  ,   KC_PGDN, \
               KC_LCTL,  KC_LWIN,   KC_LALT,                                KC_SPACE,                     KC_RALT,  MO(WIN_FN),  KC_RCTL,  KC_LEFT,   KC_DOWN,   KC_RIGHT \
               ) 

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
               KC_GRV ,  KC_F1  ,  KC_F2  ,  KC_F3  ,  KC_F4  ,  KC_F5  ,  KC_F6  ,  KC_F7  ,  KC_F8  ,  KC_F9  ,   KC_F10 ,  KC_F11 ,  KC_F12 ,    _______,  _______, \
               RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,   _______,  _______,  _______,    _______,  KC_HOME, \
               _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,   _______,  _______,              _______,  _______, \
               _______,              _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,   _______,  _______,  _______,    _______,  _______, \
               _______,  _______,  _______,                                _______,                      _______,   _______,  _______,  _______,    _______,  _______  \
               )

/*------------------------------------------------------------------------------
 * 5.3 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
    KEYMAP( \
               KC_ESC ,  KC_1   ,   KC_2   ,  KC_3   ,  KC_4   ,  KC_5   ,  KC_6    , KC_7   ,  KC_8   ,  KC_9   ,  KC_0   ,     KC_MINS,  KC_EQL ,   KC_BSPC,   KC_DEL,  \
               KC_TAB,   KC_Q   ,   KC_W   ,  KC_E   ,  KC_R   ,  KC_T   ,  KC_Y    , KC_U   ,  KC_I   ,  KC_O   ,  KC_P   ,     KC_LBRC,  KC_RBRC,   KC_NUHS ,   KC_END,  \
               KC_CAPS,  KC_A   ,   KC_S   ,  KC_D   ,  KC_F   ,  KC_G   ,  KC_H    , KC_J   ,  KC_K   ,  KC_L   ,  KC_SCLN,     KC_QUOT,  KC_ENT,              KC_PGUP, \
               KC_LSFT,              KC_Z   ,  KC_X   ,  KC_C   ,  KC_V   ,  KC_B    , KC_N   ,  KC_M   ,  KC_COMM,  KC_DOT ,     KC_SLSH,  KC_RSFT,   KC_UP  ,   KC_PGDN, \
               KC_LCTL,  KC_LOPTN,  KC_LCMMD,                               KC_SPC,                       KC_RCMMD, MO(MAC_FN),  KC_RCTL,  KC_LEFT,   KC_DOWN,   KC_RGHT  \
               )

/*------------------------------------------------------------------------------
 * 5.4 Mac FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP( \
               KC_GRV ,  KC_F1  ,  KC_F2  ,  KC_F3  ,  KC_F4  ,  KC_F5  ,  KC_F6  ,  KC_F7  ,  KC_F8  ,  KC_F9  ,   KC_F10 ,  KC_F11 ,  KC_F12 ,    _______,  _______, \
               RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,   _______,  _______,  _______,    _______,  KC_HOME, \
               _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,   _______,  _______,              _______,  _______, \
               _______,             _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,   _______,  _______,  _______,    _______,  _______, \
               _______,  _______,  _______,                                _______,                      _______,   _______,  _______,  _______,    _______,  _______  )

/*------------------------------------------------------------------------------
 * 5.5 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
               _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,    _______,  _______, \
               _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,    _______,  _______, \
               _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,              _______,  _______, \
               _______,             _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,   _______,  _______,  _______,    _______,  _______, \
               _______,  _______,  _______,                                _______,                      _______,   _______,  _______,  _______,    _______,  _______  )

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
        KEYMAP(\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
        KEYMAP(\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),


/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
        KEYMAP(\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,\
        XB_VIEW, 0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       XB_MEMU,\
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                XB_XBOX,\
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,    XB_R3,   XB_UP,   0,\
        XB_LT,   0,       0,                                  0,                         0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT)

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
