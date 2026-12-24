/**
 * @file keychron_eX99_he_8k.h
 * @brief Configuration for Keychron eX99 HE 8K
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
// #define MULTI_SWITCH_ENABLE

#define SWITCHS_ID_NUM              1
#define SUPPORT_SWITCHS             0b1000000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      8000

/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             45000
#define SW0_DEFAULT_RANGE           32000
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
#define SW1_REF_FULL_VAL            15700
#define SW1_FULL_TRAVEL_UNIT        335
#define SW1_BTM_DEAD_TRAVEL         15
#define SW1_GAME_BTN_DEAD_VAL       1700
#define SW1_NORMAL_BTN_DEAD_VAL     1700
#define SW1_POLYNOMIAL              tmr_curve_polynomial_ciyupro

/* SW2 - Wanciwang */
#define SW2_ZERO_TRAVEL             46000
#define SW2_DEFAULT_RANGE           30000
#define SW2_MIN_VALUE               8000
#define SW2_MAX_VALUE               50000
#define SW2_REF_ZERO_VAL            46160
#define SW2_REF_FULL_VAL            16710
#define SW2_FULL_TRAVEL_UNIT        336
#define SW2_BTM_DEAD_TRAVEL         16
#define SW2_GAME_BTN_DEAD_VAL       1200
#define SW2_NORMAL_BTN_DEAD_VAL     1200
#define SW2_POLYNOMIAL              tmr_curve_polynomial_wanciwang
/* SW3 - Yulong */
#define SW3_ZERO_TRAVEL             46000
#define SW3_DEFAULT_RANGE           20000
#define SW3_MIN_VALUE               10000
#define SW3_MAX_VALUE               50000
#define SW3_REF_ZERO_VAL            46108
#define SW3_REF_FULL_VAL            25932
#define SW3_FULL_TRAVEL_UNIT        310
#define SW3_BTM_DEAD_TRAVEL         10
#define SW3_GAME_BTN_DEAD_VAL       1100
#define SW3_NORMAL_BTN_DEAD_VAL     1100
#define SW3_POLYNOMIAL              tmr_curve_polynomial_yulong
/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x045C
#define KB_DEVICE_VER       0x0110
#define KB_PRODUCT_NAME     "Keychron eX99 HE 8K"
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
    'e', 0x00,                                 /* 'e' */ \
    'X', 0x00,                                 /* 'X' */ \
    '9', 0x00,                                 /* '9' */ \
    '9', 0x00,                                 /* '9' */ \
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
#define KB_MATRIX_ROWS              6
#define KB_MATRIX_COLS              18
#define BL_TRIG_KEY KC_HOME  
/*------------------------------------------------------------------------------
 * 2.2 Encoder Configuration
 *----------------------------------------------------------------------------*/
#define KB_NUM_ENCODERS             1

#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0       /* Encoder push button row */
#define KB_ENCODER_COL_INDEX        16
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
#define KB_DIP_LAYER_ENABLE
#define KB_DEFAULT_REPORT_RATE      0 /* 8 kHz */
#define KB_WIN_ONLY
#define KB_DIP_3POS_FUNC_ENABLE
#define KB_DIP_2POS_FUNC_ENABLE
#define KB_DIP_SHARED_PROFILE_LAYER
#define KB_DIP_FIXED_1K_8K
// #define PROFILE_COMB_KEY
#define REPORT_RATE_COMB_KEY
#define PROFILE_COUNT 2


#define KB_DIP_SW_PINS {\
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8},  \
}

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (SNLED27351)
 *----------------------------------------------------------------------------*/
#define KB_LED_DRIVER_COUNT     2  /* Number of LED driver chips. */
#define KB_DRIVER_CS_PINS {\
    {IOC_PA31_FUNC_CTL_GPIO_A_31, IOC_PAD_PA31, HPM_GPIO0, GPIO_DO_GPIOA, 31},\
    {IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30}\
}
#define KB_DRIVER_EN_PINS {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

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
    {IOC_PA14_FUNC_CTL_GPIO_A_14, IOC_PAD_PA14, HPM_GPIO0, GPIO_DO_GPIOA, 14},  \
    {IOC_PA15_FUNC_CTL_GPIO_A_15, IOC_PAD_PA15, HPM_GPIO0, GPIO_DO_GPIOA, 15}   \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/*------------------------------------------------------------------------------
 * 2.8 Hall ADC Pins
 *----------------------------------------------------------------------------*/
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB11,IOC_PAD_PB10,\
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04,  \
    IOC_PAD_PB03 \
}
#define KB_HALL_ADC_PIN_COUNT           13

/*------------------------------------------------------------------------------    
 * 2.9 ADC / Key Scan Configuration
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8  /* Number of multiplexer channels scanned. */
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2       /* ADC buffer count */
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2  /* Samples taken per ADC channel. */
#define KB_KEY_SCAN_ADC_ONCE_COUNT      7  /* Channels sampled by each ADC. */
#define KB_KEY_SCAN_ADC16_COUNT         2       /* Number of 16-bit ADC modules */
#define KB_KEY_SCAN_ADC0_CH             {7, 6, 5, 4, 3, 2,1}       /* ADC0 channels */
#define KB_KEY_SCAN_ADC1_CH             {11, 10, 9, 13, 0,8}   /* ADC1 channels */
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3  /* Number of multiplexer select GPIOs. */
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x1000U, 0x4000U, 0x8000U}  /* PA12, PA14, PA15 */

/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              550  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  32       /* BUFFER_SIZE must be a power of 2 */
#define TRAVEL_MIN_VAR_TOP          60    /* segment 1: travel 0-500 (unit 0.001 mm) */
#define TRAVEL_MIN_VAR_MID          50    /* segment 2: travel 501-2500 */
#define TRAVEL_MIN_VAR_BOTTOM       40    /* segment 3: travel 2501-3500 */
#define TRAVEL_MIN_VAR_SPLIT        500   /* boundary 1: 0.5 mm */
#define TRAVEL_MIN_VAR_SPLIT2       2500  /* boundary 2: 2.5 mm */
/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      600     /* ADC threshold value */

/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b001111111111111111,  \
        0b111111111111111111,  \
        0b111111111111111111,  \
        0b001111111111111111,  \
        0b111111111111111101,  \
        0b111111110001000111,  \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
    {{0,       14,  28,  42,  56,  70,  84,  98,  1,   15,  29,  43,  57,  71,  85, 99}, \
    {2,   16,  30,  44,  58,  72,  86, 100,  3,   17,  31,  45,  59,  73,  87,  101, 54,40}, \
    {4,   18,  32,  46,  60,  74,  88, 102,  5,   19,  33,  47,  61,  75,  89,  103,12,26}, \
    {6,   20,  34,  48,  62,  76,  90, 104,  7,   21,  35,  49,  63,  77,  91,  105}, \
    {8,  255,  36,  50,  64,  9,   23,  37,  51,  65,  79,  93,  107, 11,  25,  39,  53, 67}, \
    {78,  92, 106,  255,  255, 255, 10,  255, 255, 255, 24,  38,  52,  66,  80, 94, 81,  95}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     97

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX 69
#define KB_RGB_X_INDEX 70
#define KB_RGB_C_INDEX 71
#define NUM_LOCK_INDEX 30
#define CAPS_LOCK_INDEX 52
#define RGB_WIN_LOCK_INDEX 87
#define RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL 13
#define RGB_MATRIX_VAL_STEP 15
/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (6 rows by 18 columns)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                              \
   K000,       K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016,\
   K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, \
   K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217,  \
   K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313, K314, K315,      \
   K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, K414, K415, K416, \
   K500, K501, K502,                   K504,                   K505, K506, K507, K508, K509, K510, K511, K512\
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313, K314, K315}, \
   {K400, XXXX, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, K414, K415, K416}, \
   {K500, K501, K502, XXXX, XXXX, XXXX, K504, XXXX, XXXX, XXXX, K505, K506, K507, K508, K509, K510, K511, K512}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (6 rows by 18 columns)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                              \
   K000,       K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015,\
   K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, \
   K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217,  \
   K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313, K314, K315,      \
   K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, K414, K415, K416, \
   K500, K501, K502,                   K504,                   K505, K506, K507, K508, K509, K510, K511, K512\
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, NLED}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, K313, K314, K315}, \
   {K400, NLED, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, K414, K415, K416}, \
   {K500, K501, K502, NLED, NLED, NLED, K504, NLED, NLED, NLED, K505, K506, K507, K508, K509, K510, K511, K512}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
         0,        1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13, 14,  15,  \
         16,  17,  18,  19, 20,  21,  22,  23,  24,   25, 26,  27,  28,  29,  30,  31,  32,  33,\
         34,  35,  36,  37, 38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,\
         52,  53,  54,  55, 56,  57,  58,  59,  60,  61,  62,  63,  64,       65,  66,  67,  \
         68,       69,  70, 71,  72,  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,  84,  \
         85,  86,  87,                88,                 89,  90,  91,  92,  93,  94,  95,  96  \

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {3, 0},            {27, 0},  {39, 0},  {51, 0},  {63, 0},  {81, 0},  {93, 0},  {105, 0}, {117, 0},             {135, 0},  {147, 0},   {159, 0},   {171, 0},   {182, 0},  {194, 0},   {206, 0},\
    {3, 12}, {15, 12}, {27, 12}, {39, 12}, {51, 12}, {63, 12}, {75, 12}, {87, 12}, {99, 12}, {111, 12}, {123, 12}, {135, 12}, {147, 12},  {165, 12},              {188, 12},  {200, 12},  {212, 12},  {224, 12}, \
    {5, 24}, {21, 24}, {33, 24}, {45, 24}, {57, 24}, {69, 24}, {81, 24}, {93, 24}, {105, 24},{117, 24}, {129, 24}, {141, 24}, {153, 24},  {169, 24}, {188, 24},  {200, 24},  {212, 24},  {224, 30},\
    {6, 36}, {24, 36}, {36, 36}, {48, 36}, {60, 36}, {72, 36}, {84, 36}, {96, 36}, {108, 36},{120, 36}, {132, 36}, {144, 36},             {163, 36}, {188, 36},  {200, 36},  {212, 36}, \
    {10, 48},          {30, 48}, {42, 48}, {54, 48}, {66, 48}, {78, 48}, {90, 48}, {102, 48},{114, 48}, {126, 48}, {138, 48}, {156, 48},             {175, 48}, {188, 48},  {200, 48},  {212, 48},  {224, 54}, \
    {6, 60}, {18, 60}, {33, 60},                               {79, 60},                                {125, 60}, {137, 60}, {149, 60},  {163, 60}, {175, 60},  {187, 60},  {200, 60},  {212, 48}\
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
        0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
        0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04, 0x04, 0x04, \
        0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,\
        0x04, 0x04, 0x04,                   0x04,                   0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
        DC_RED,         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW,\
        DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
        DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
        DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED,         DC_YLW, DC_YLW, DC_YLW,\
        DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_RED,\
        DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW\
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
        0,                 0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,\
        0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,\
        0,        0,       1,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,\
        0,        1,       1,      1,      0,      0,      0,      0,      0,      0,       0,      0,     0,               0,      0,       0,\
        0,                 0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,\
        0,        0,       0,                              0,                               0,      0,     0,      0,       0,      0,       0,     0\
}

/*------------------------------------------------------------------------------
 * 4.9 SNLED27351 LED Driver Mapping (97 LEDs)
 * Format: {driver_index, R_address, G_address, B_address}
 *----------------------------------------------------------------------------*/

#define KB_SNLED27351_LEDS { \
    {0, SW4_16,  SW6_16,  SW5_16}, \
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
    {1, SW10_4,  SW12_4,  SW11_4}, \
\
    {0, SW1_16,  SW3_16,  SW2_16}, \
    {0, SW1_15,  SW3_15,  SW2_15}, \
    {0, SW1_14,  SW3_14,  SW2_14}, \
    {0, SW1_13,  SW3_13,  SW2_13}, \
    {0, SW1_12,  SW3_12,  SW2_12}, \
    {0, SW1_11,  SW3_11,  SW2_11}, \
    {0, SW1_10,  SW3_10,  SW2_10}, \
    {0, SW1_9,   SW3_9,   SW2_9}, \
    {0, SW1_8,   SW3_8,   SW2_8}, \
    {0, SW1_7,   SW3_7,   SW2_7}, \
    {0, SW1_6,   SW3_6,   SW2_6}, \
    {0, SW1_5,   SW3_5,   SW2_5}, \
    {0, SW1_4,   SW3_4,   SW2_4}, \
    {0, SW1_3,   SW3_3,   SW2_3}, \
    {0, SW1_2,   SW3_2,   SW2_2}, \
    {0, SW1_1,   SW3_1,   SW2_1}, \
    {1, SW10_3,  SW12_3,  SW11_3}, \
    {1, SW10_5,  SW12_5,  SW11_5}, \
    \
    {0, SW7_16,  SW9_16,  SW8_16}, \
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
    {1, SW10_2,  SW12_2,  SW11_2}, \
    {1, SW10_6,  SW12_6,  SW11_6}, \
    \
    {1, SW1_16,  SW3_16,  SW2_16}, \
    {1, SW1_15,  SW3_15,  SW2_15}, \
    {1, SW1_14,  SW3_14,  SW2_14}, \
    {1, SW1_13,  SW3_13,  SW2_13}, \
    {1, SW1_12,  SW3_12,  SW2_12}, \
    {1, SW1_11,  SW3_11,  SW2_11}, \
    {1, SW1_10,  SW3_10,  SW2_10}, \
    {1, SW1_9,   SW3_9,   SW2_9}, \
    {1, SW1_8,   SW3_8,   SW2_8}, \
    {1, SW1_7,   SW3_7,   SW2_7}, \
    {1, SW1_6,   SW3_6,   SW2_6}, \
    {1, SW1_5,   SW3_5,   SW2_5}, \
    {1, SW1_4,   SW3_4,   SW2_4}, \
    {1, SW1_3,   SW3_3,   SW2_3}, \
    {1, SW1_2,   SW3_2,   SW2_2}, \
    {1, SW1_1,   SW3_1,   SW2_1}, \
\
    {1, SW7_16,  SW9_16,  SW8_16}, \
    {1, SW7_14,  SW9_14,  SW8_14}, \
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
    {1, SW10_1,  SW12_1,  SW11_1}, \
    {1, SW10_7,  SW12_7,  SW11_7}, \
    \
    {1, SW4_16,  SW6_16,  SW5_16}, \
    {1, SW4_15,  SW6_15,  SW5_15}, \
    {1, SW4_14,  SW6_14,  SW5_14}, \
    {1, SW4_10,  SW6_10,  SW5_10}, \
    {1, SW4_8,   SW6_8,   SW5_8 }, \
    {1, SW4_7,   SW6_7,   SW5_7 }, \
    {1, SW4_6,   SW6_6,   SW5_6 }, \
    {1, SW4_5,   SW6_5,   SW5_5 }, \
    {1, SW4_4,   SW6_4,   SW5_4 }, \
    {1, SW4_3,   SW6_3,   SW5_3 }, \
    {1, SW4_2,   SW6_2,   SW5_2 }, \
    {1, SW4_1,   SW6_1,   SW5_1 }, \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
        KC_ESC,             KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,     KC_DEL,   KC_HOME,  KC_END,   KC_MUTE,\
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,    KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,\
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,    KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,               KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,      KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
        KC_LCTL,  KC_LALT,  KC_LWIN,                                KC_SPC,                                 KC_RALT,  MO(WIN_FN),KC_RCTL, KC_LEFT,    KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
        _______,            KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,    _______,   _______, _______,   RGB_TOG,\
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,    _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______, \
        _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  WIN_LCHR, _______,  _______,  _______,                _______,  _______,  _______,           \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,     _______,  _______,   _______,  _______, \
        _______,  _______,  GU_TOGG,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.3 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
    KEYMAP( \
        KC_ESC,             KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,    KC_SNAP,    KC_SIRI,  RGB_MOD,  KC_F13,   KC_F14,   KC_F15,   KC_F16,                                    \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,    KC_INS,     KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_BSLS,    KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,                                               KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,              KC_UP,              KC_P1,    KC_P2,    KC_P3,    KC_PENT,         \
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, KC_ROPTN, MO(MAC_FN), KC_RCTL,    KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.4 Mac FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP( \
        _______,             KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,        _______,  _______, RGB_TOG,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,   _______,  _______,  _______,  _______,  _______,  _______, \
       RGB_TOG,   RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,   _______,\
       _______,   RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                                               _______,  _______,  _______,           \
       _______,             _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,    _______, \
       _______,   _______,  _______,                                 _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______ )

/*------------------------------------------------------------------------------
 * 5.5 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
        _______,             _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,   _______,   _______,     _______,   _______,  _______,   _______,\
        _______,   _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,  _______,   _______,    _______,   _______,  _______,  _______,\
        _______,   _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,  _______,  _______,    _______,    _______,    _______,    _______, \
        _______,  _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,  _______,  _______,               _______,    _______,    _______,             \
        _______,            _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,  _______,   _______,  _______,  _______,      _______,    _______,    _______,    _______, \
        _______,  _______,  _______,                                _______,                                 _______,  _______,_______, _______,    _______,  _______,  _______,    _______)

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
        KEYMAP(\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,         0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,   \
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,         0,      0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
        KEYMAP(\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,         0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,   \
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,         0,      0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
        KEYMAP(\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,         0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,   \
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,         0,      0),
/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
