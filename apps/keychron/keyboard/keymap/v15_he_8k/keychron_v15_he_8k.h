/**
 * @file keychron_v15_he_8k.h
 * @brief Configuration for Keychron V15 HE 8K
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
#define MULTI_SWITCH_ENABLE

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
#define ZERO_TRAVEL_DEAD_ZONE       100   /* reduced from default 120; 120 ADC > 0.1mm equiv, causes ~0.17mm physical dead zone */
/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             53400
#define SW0_DEFAULT_RANGE           25800
#define SW0_MIN_VALUE               21000
#define SW0_MAX_VALUE               65000
#define SW0_REF_ZERO_VAL            53363
#define SW0_REF_FULL_VAL            27818
#define SW0_FULL_TRAVEL_UNIT        3500
#define SW0_BTM_DEAD_TRAVEL         0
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
#define KB_PRODUCT_ID       0x17F0
#define KB_DEVICE_VER       0x0101
#define KB_PRODUCT_NAME     "Keychron V15 HE 8K"
#define KB_PRODUCT_NAME_LEN 18      /* Character count (not including null) */
/* USB String Descriptor for Product Name (UTF-16LE encoded) */
#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    /* bLength: (KB_PRODUCT_NAME_LEN * 2 + 2) = 38 bytes */ \
    0x26, \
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
    'V', 0x00,                                 /* 'V' */ \
    '1', 0x00,                                 /* '1' */ \
    '5', 0x00,                                 /* '5' */ \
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
#define KB_MATRIX_COLS              22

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
#define KB_WB20144P_DRIVER_COUNT 3   /* Three cascaded WB20144P chips */
/* WB20144P uses SPI1; preserve PA22/PA23 for the profile LEDs. */
#define KB_SPI_AUX_PINS_DISABLE
// #define KB_DIP_LAYER_ENABLE
#define KB_DIP_3POS_FUNC_ENABLE
#define KB_DIP_3POS_DEFAULT_RATE
#define KB_DIP_3POS_RAW_0_STATE 0xFF /* Invalid */
#define KB_DIP_3POS_RAW_1_STATE 3    /* Position 1: 1K */
#define KB_DIP_3POS_RAW_2_STATE 1    /* Position 3: 8K */
#define KB_DIP_3POS_RAW_3_STATE 2    /* Position 2: 2K */
#define KB_PROFILE_SWITCH_ENABLE
#define KB_PROFILE_SWITCH_RAW_0_PROFILE 1    /* Config 1 */
#define KB_PROFILE_SWITCH_RAW_1_PROFILE 2    /* Config 2 */
#define KB_PROFILE_SWITCH_RAW_2_PROFILE 3    /* Config 3 */
#define KB_PROFILE_SWITCH_RAW_3_PROFILE 0xFF /* Invalid */
#define KB_PROFILE_SWITCH_PINS { \
    {IOC_PA19_FUNC_CTL_GPIO_A_19, IOC_PAD_PA19, HPM_GPIO0, GPIO_DO_GPIOA, 19}, \
    {IOC_PA20_FUNC_CTL_GPIO_A_20, IOC_PAD_PA20, HPM_GPIO0, GPIO_DO_GPIOA, 20}  \
}
#define BL_TRIG_KEY KC_HOME

/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8}, \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9}  \
}

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (WB20144P)
 *----------------------------------------------------------------------------*/
#if 0
#define KB_LED_DRIVER_COUNT     2  /* Number of LED driver chips. */
#define KB_DRIVER_CS_PINS  { \
    {IOC_PA24_FUNC_CTL_GPIO_A_24, IOC_PAD_PA24, HPM_GPIO0, GPIO_DO_GPIOA, 24}, \
    {IOC_PA25_FUNC_CTL_GPIO_A_25, IOC_PAD_PA25, HPM_GPIO0, GPIO_DO_GPIOA, 25}  \
}
#define KB_DRIVER_EN_PINS  {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}
#endif

/* Active-high profile indicators: profile 1/2/3 -> LED1/2/3. */
#define KB_PROFILE_GPIO_LED_STARTUP_MS 3000U
#define KB_PROFILE_GPIO_LED_PINS { \
    {IOC_PA21_FUNC_CTL_GPIO_A_21, IOC_PAD_PA21, HPM_GPIO0, GPIO_DO_GPIOA, 21}, \
    {IOC_PA22_FUNC_CTL_GPIO_A_22, IOC_PAD_PA22, HPM_GPIO0, GPIO_DO_GPIOA, 22}, \
    {IOC_PA23_FUNC_CTL_GPIO_A_23, IOC_PAD_PA23, HPM_GPIO0, GPIO_DO_GPIOA, 23}  \
}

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
    {IOC_PA13_FUNC_CTL_GPIO_A_13, IOC_PAD_PA13, HPM_GPIO0, GPIO_DO_GPIOA, 13}, \
    {IOC_PA14_FUNC_CTL_GPIO_A_14, IOC_PAD_PA14, HPM_GPIO0, GPIO_DO_GPIOA, 14}  \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/*------------------------------------------------------------------------------
 * 2.8 Hall ADC Pins
 *----------------------------------------------------------------------------*/
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB03, \
    IOC_PAD_PB11, IOC_PAD_PB10, IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB02, \
    IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04  \
}
#define KB_HALL_ADC_PIN_COUNT           14

/*------------------------------------------------------------------------------
 * 2.9 ADC / Key Scan Configuration
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8  /* Number of multiplexer channels scanned. */
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2       /* ADC buffer count */
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2  /* Samples taken per ADC channel. */
#define KB_KEY_SCAN_ADC_ONCE_COUNT      7  /* Channels sampled by each ADC. */
#define KB_KEY_SCAN_ADC16_COUNT         2       /* Number of 16-bit ADC modules */
#define KB_KEY_SCAN_ADC0_CH             {7, 6, 5, 4, 8, 3, 2}       /* ADC0 channels */
#define KB_KEY_SCAN_ADC1_CH             {1, 11, 12, 10, 9, 13, 0}   /* ADC1 channels */
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3  /* Number of multiplexer select GPIOs. */
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x1000U, 0x2000U, 0x4000U}  /* PA12, PA13, PA14 */
#define TRAVEL_MIN_VAR           60      /* Default/fallback ADC minimum change */
#define TRAVEL_MIN_VAR_TOP       60     /* 0.0-1.7 mm */
#define TRAVEL_MIN_VAR_BOTTOM    45      /* >1.7 mm */
#define TRAVEL_MIN_VAR_SPLIT     2500    /* 1.7 mm, configured unit: 0.001 mm */
/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              600  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  64       /* BUFFER_SIZE must be a power of 2 */

/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      600     /* ADC threshold value */
#define KB_EXTRA_DEAD_VAL           500
#define KB_EXTRA_DEAD_VAL_MASK  {  \
        0b0000000000000000000000,  \
        0b0000000010000000000000,  \
        0b0100000010000000000001,  \
        0b0000000001000000000001,  \
        0b0100000000100000000001,  \
        0b0000000000000001000000,  \
}
/* Long key debounce configuration for DEBOUNCE_NONE mode */
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   20       /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b0000000000000000000000,  \
        0b0000000010000000000000,  \
        0b0100000010000000000001,  \
        0b0000000001000000000001,  \
        0b0100000000100000000001,  \
        0b0000000000000001000000,  \
    }
/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b011110001111111111111,  \
        0b111111111111111111111,  \
        0b111111111111111111111,  \
        0b011100001111111111111,  \
        0b111101010111111111101,  \
        0b001111111110001000111,  \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
      {{0,   14,  28,  42,  56,  70,  84,  98,  1,   15,  29,  43,  57,  255, 255,255, 4,  18, 32, 46,}, \
       {2,   16,  30,  44,  58,  72,  86, 100,  3,   17,  31,  45,  59,  73,  87, 101, 9,  60, 74, 88, 102,}, \
       {5,   19,  33,  47,  61,  75,  89, 103,  6,   20,  34,  48,  62,  76,  90, 104, 23, 37, 51, 65, 79, }, \
       {7,   21,  35,  49,  63,  77,  91, 105,  8,   22,  36,  50,  64,  255, 255, 255, 255, 78, 92, 106, 255, }, \
       {10,  255, 38,  52,  66,  11,  25,  39,  53,  67,  81,  12,  255, 26,  255, 40,  255, 54, 68, 82, 96,  }, \
       {80,  94,  108, 255, 255, 255, 95,  255, 255, 255, 109, 13,  27,  41,  55, 69, 83, 97, 111, 255, 255, }}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     105

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              76
#define KB_RGB_X_INDEX              77
#define KB_RGB_C_INDEX              78
#define NUM_LOCK_INDEX              34
#define CAPS_LOCK_INDEX             59
#define RGB_WIN_LOCK_INDEX          93
#define RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL 13
#define RGB_MATRIX_VAL_STEP 15
/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (US Layout)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016,\
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120,\
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,\
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,                         K314, K315, K316,      \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410,       K411,       K412,       K413, K414, K415, K416,\
    K500, K501, K502,                   K503,                   K504, K505, K506, K507, K508, K509, K510, K511, K512             \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, XXXX, XXXX, XXXX ,K013, K014, K015, K016}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, XXXX, XXXX, XXXX, K314, K315, K316, XXXX}, \
   {K400, XXXX, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, XXXX, K411, XXXX, K412, XXXX, K413, K414, K415, K416}, \
   {K500, K501, K502, XXXX, XXXX, XXXX, K503, XXXX, XXXX, XXXX, K504, K505, K506, K507, K508, K509, K510, K511, K512, XXXX, XXXX}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (US Layout)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012,       K013, K014, K015, K016,        \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120,        \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,        \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,                         K314, K315, K316,              \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410,       K411,       K412,       K413, K414, K415, K416,        \
    K500, K501, K502,                   K503,                   K504, K505, K506, K507, K508, K509, K510, K511, K512                      \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, NLED, NLED, NLED, K013, K014, K015, K016, NLED}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120, NLED}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220, NLED}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, NLED, NLED, NLED, K314, K315, K316, NLED, NLED}, \
   {K400, NLED, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, NLED, K411, NLED, K412, NLED, K413, K414, K415, K416, NLED}, \
   {K500, K501, K502, NLED, NLED, NLED, K503, NLED, NLED, NLED, K504, K505, K506, K507, K508, K509, K510, K511, K512, NLED, NLED, NLED}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
     0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,                      13,  14,  15,  16, \
    17,  18,  19,   20,  21,  22,  23,  24,  25,  26, 27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,\
    38,  39,  40,   41,  42,  43,  44,  45,  46,  47, 48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,\
    59,  60,  61,   62,  63,  64,  65,  66,  67,  68, 69,  70,       71,                 72,  73,  74,\
    75,       76,   77,  78,  79,  80,  81,  82,  83, 84,  85,       86,       87,       88,  89,  90,  91, \
    92,  93,  94,                  95,            96,  97, 98,  99,      100, 101, 102,  103, 104

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {0, 0},          {21, 0}, {31, 0}, {42, 0}, {52, 0}, {57, 0}, {68, 0}, {78, 0}, {89, 0}, {102, 0}, {112, 0}, {123, 0}, {133, 0},                                         {193, 0}, {203, 0}, {214, 0}, {224, 0}, \
    {0,15}, {10,15}, {21,15}, {31,15}, {42,15}, {52,15}, {63,15}, {73,15}, {83,15}, {94,15},  {104,15}, {115,15}, {125,15}, {141,15}, {159,15}, {169,15}, {180,15}, {193,15}, {203,15}, {214,15}, {224,15}, \
    {3,27}, {16,27}, {26,27}, {36,27}, {47,27}, {57,27}, {68,27}, {78,27}, {89,27}, {99,27},  {109,27}, {120,27}, {130,27}, {143,27}, {159,27}, {169,27}, {180,27}, {193,27}, {203,27}, {214,27}, {224,34}, \
    {4,40}, {18,40}, {29,40}, {39,40}, {50,40}, {60,40}, {70,40}, {81,40}, {91,40}, {102,40}, {112,40}, {123,40}, {139,40},                               {193,40}, {203,40}, {214,40}, \
    {7,52},          {23,52}, {34,52}, {44,52}, {55,52}, {65,52}, {76,52}, {86,52}, {96,52},  {107,52}, {117,52},           {137,52},           {169,52},           {193,52}, {203,52}, {214,52}, {224,58}, \
    {1,64}, {14,64}, {27,64},                           {66,64},                             {105,64}, {119,64}, {132,64}, {145,64}, {159,64}, {169,64}, {180,64}, {198,64}, {214,64} \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,                              0x04, 0x04, 0x04, 0x04,  \
    0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,                         0x04, 0x04, 0x04, \
    0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04,       0x04,       0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04,                   0x04,                   0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW,                                        DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_RED,                         DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_YLW,         DC_YLW,         DC_YLW, DC_YLW, DC_YLW, DC_RED, \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,                                       0,     0,     0,     0, \
    0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,     0,     0,     0, \
    0,        0,       1,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,     0,     0,     0, \
    0,        1,       1,      1,      0,      0,      0,      0,      0,      0,       0,      0,             0,                               0,     0,     0, \
    0,                 0,      0,      0,      0,      0,      0,      0,      0,       0,      0,             0,               0,              0,     0,     0,     0, \
    0,        0,       0,                              0,                               0,      0,     0,      0,       0,      0,       0,     0,     0 \
}

/*------------------------------------------------------------------------------
 * 4.9 WB20144P LED Driver Mapping (105 LEDs)
 * Format: {driver_index, R_address, G_address, B_address}
 *----------------------------------------------------------------------------*/
#define WB20144P_CURRENT_GAIN 0x12
#define KB_WB20144P_LEDS { \
    {2, GRID7_SEG16,   GRID9_SEG16,   GRID8_SEG16},\
    {2, GRID7_SEG15,   GRID9_SEG15,   GRID8_SEG15},\
    {2, GRID7_SEG14,   GRID9_SEG14,   GRID8_SEG14},\
    {2, GRID7_SEG13,   GRID9_SEG13,   GRID8_SEG13},\
    {2, GRID7_SEG12,   GRID9_SEG12,   GRID8_SEG12},\
    {2, GRID7_SEG11,   GRID9_SEG11,   GRID8_SEG11},\
    {2, GRID7_SEG10,   GRID9_SEG10,   GRID8_SEG10},\
    {2, GRID7_SEG9,    GRID9_SEG9,    GRID8_SEG9},\
    {2, GRID7_SEG8,    GRID9_SEG8,    GRID8_SEG8},\
    {2, GRID7_SEG7,    GRID9_SEG7,    GRID8_SEG7},\
    {2, GRID7_SEG6,    GRID9_SEG6,    GRID8_SEG6},\
    {2, GRID7_SEG5,    GRID9_SEG5,    GRID8_SEG5},\
    {2, GRID7_SEG4,    GRID9_SEG4,    GRID8_SEG4},\
\
    {0, GRID9_SEG4,    GRID7_SEG4,    GRID8_SEG4},\
    {0, GRID9_SEG3,    GRID7_SEG3,    GRID8_SEG3},\
    {0, GRID9_SEG2,    GRID7_SEG2,    GRID8_SEG2},\
    {0, GRID9_SEG1,    GRID7_SEG1,    GRID8_SEG1},\
\
    {2, GRID4_SEG16,   GRID6_SEG16,   GRID5_SEG16},\
    {2, GRID4_SEG15,   GRID6_SEG15,   GRID5_SEG15},\
    {2, GRID4_SEG14,   GRID6_SEG14,   GRID5_SEG14},\
    {2, GRID4_SEG13,   GRID6_SEG13,   GRID5_SEG13},\
    {2, GRID4_SEG12,   GRID6_SEG12,   GRID5_SEG12},\
    {2, GRID4_SEG11,   GRID6_SEG11,   GRID5_SEG11},\
    {2, GRID4_SEG10,   GRID6_SEG10,   GRID5_SEG10},\
    {2, GRID4_SEG9,    GRID6_SEG9,    GRID5_SEG9},\
    {2, GRID4_SEG8,    GRID6_SEG8,    GRID5_SEG8},\
    {2, GRID4_SEG7,    GRID6_SEG7,    GRID5_SEG7},\
    {2, GRID4_SEG6,    GRID6_SEG6,    GRID5_SEG6},\
    {2, GRID4_SEG5,    GRID6_SEG5,    GRID5_SEG5},\
    {2, GRID4_SEG4,    GRID6_SEG4,    GRID5_SEG4},\
    {2, GRID4_SEG3,    GRID6_SEG3,    GRID5_SEG3},\
    {2, GRID4_SEG2,    GRID6_SEG2,    GRID5_SEG2},\
    {2, GRID4_SEG1,    GRID6_SEG1,    GRID5_SEG1},\
    {1, GRID7_SEG2,    GRID9_SEG2,    GRID8_SEG2},\
\
    {0, GRID9_SEG8,    GRID7_SEG8,    GRID8_SEG8},\
    {0, GRID9_SEG7,    GRID7_SEG7,    GRID8_SEG7},\
    {0, GRID9_SEG6,    GRID7_SEG6,    GRID8_SEG6},\
    {0, GRID9_SEG5,    GRID7_SEG5,    GRID8_SEG5},\
\
    {2, GRID1_SEG16,   GRID3_SEG16,   GRID2_SEG16},\
    {2, GRID1_SEG15,   GRID3_SEG15,   GRID2_SEG15},\
    {2, GRID1_SEG14,   GRID3_SEG14,   GRID2_SEG14},\
    {2, GRID1_SEG13,   GRID3_SEG13,   GRID2_SEG13},\
    {2, GRID1_SEG12,   GRID3_SEG12,   GRID2_SEG12},\
    {2, GRID1_SEG11,   GRID3_SEG11,   GRID2_SEG11},\
    {2, GRID1_SEG10,   GRID3_SEG10,   GRID2_SEG10},\
    {2, GRID1_SEG9,    GRID3_SEG9,    GRID2_SEG9},\
    {2, GRID1_SEG8,    GRID3_SEG8,    GRID2_SEG8},\
    {2, GRID1_SEG7,    GRID3_SEG7,    GRID2_SEG7},\
    {2, GRID1_SEG6,    GRID3_SEG6,    GRID2_SEG6},\
    {2, GRID1_SEG5,    GRID3_SEG5,    GRID2_SEG5},\
    {2, GRID1_SEG4,    GRID3_SEG4,    GRID2_SEG4},\
    {2, GRID1_SEG3,    GRID3_SEG3,    GRID2_SEG3},\
    {2, GRID1_SEG2,    GRID3_SEG2,    GRID2_SEG2},\
    {2, GRID1_SEG1,    GRID3_SEG1,    GRID2_SEG1},\
    {1, GRID7_SEG1,    GRID9_SEG1,    GRID8_SEG1},\
\
    {0, GRID6_SEG4,    GRID4_SEG4,    GRID5_SEG4},\
    {0, GRID6_SEG3,    GRID4_SEG3,    GRID5_SEG3},\
    {0, GRID6_SEG2,    GRID4_SEG2,    GRID5_SEG2},\
    {0, GRID6_SEG1,    GRID4_SEG1,    GRID5_SEG1},\
\
    {1, GRID7_SEG16,   GRID9_SEG16,   GRID8_SEG16},\
    {1, GRID7_SEG15,   GRID9_SEG15,   GRID8_SEG15},\
    {1, GRID7_SEG14,   GRID9_SEG14,   GRID8_SEG14},\
    {1, GRID7_SEG13,   GRID9_SEG13,   GRID8_SEG13},\
    {1, GRID7_SEG12,   GRID9_SEG12,   GRID8_SEG12},\
    {1, GRID7_SEG11,   GRID9_SEG11,   GRID8_SEG11},\
    {1, GRID7_SEG10,   GRID9_SEG10,   GRID8_SEG10},\
    {1, GRID7_SEG9,    GRID9_SEG9,    GRID8_SEG9},\
    {1, GRID7_SEG8,    GRID9_SEG8,    GRID8_SEG8},\
    {1, GRID7_SEG7,    GRID9_SEG7,    GRID8_SEG7},\
    {1, GRID7_SEG6,    GRID9_SEG6,    GRID8_SEG6},\
    {1, GRID7_SEG5,    GRID9_SEG5,    GRID8_SEG5},\
    {1, GRID7_SEG3,    GRID9_SEG3,    GRID8_SEG3},\
\
    {0, GRID6_SEG8,    GRID4_SEG8,    GRID5_SEG8},\
    {0, GRID6_SEG7,    GRID4_SEG7,    GRID5_SEG7},\
    {0, GRID6_SEG6,    GRID4_SEG6,    GRID5_SEG6},\
\
    {1, GRID4_SEG16,   GRID6_SEG16,   GRID5_SEG16},\
    {1, GRID4_SEG14,   GRID6_SEG14,   GRID5_SEG14},\
    {1, GRID4_SEG13,   GRID6_SEG13,   GRID5_SEG13},\
    {1, GRID4_SEG12,   GRID6_SEG12,   GRID5_SEG12},\
    {1, GRID4_SEG11,   GRID6_SEG11,   GRID5_SEG11},\
    {1, GRID4_SEG10,   GRID6_SEG10,   GRID5_SEG10},\
    {1, GRID4_SEG9,    GRID6_SEG9,    GRID5_SEG9},\
    {1, GRID4_SEG8,    GRID6_SEG8,    GRID5_SEG8},\
    {1, GRID4_SEG7,    GRID6_SEG7,    GRID5_SEG7},\
    {1, GRID4_SEG6,    GRID6_SEG6,    GRID5_SEG6},\
    {1, GRID4_SEG5,    GRID6_SEG5,    GRID5_SEG5},\
    {1, GRID4_SEG3,    GRID6_SEG3,    GRID5_SEG3},\
    {1, GRID4_SEG2,    GRID6_SEG2,    GRID5_SEG2},\
    {0, GRID3_SEG4,    GRID1_SEG4,    GRID2_SEG4},\
    {0, GRID3_SEG3,    GRID1_SEG3,    GRID2_SEG3},\
    {0, GRID3_SEG2,    GRID1_SEG2,    GRID2_SEG2},\
    {0, GRID3_SEG1,    GRID1_SEG1,    GRID2_SEG1},\
\
    {1, GRID1_SEG16,   GRID3_SEG16,   GRID2_SEG16},\
    {1, GRID1_SEG15,   GRID3_SEG15,   GRID2_SEG15},\
    {1, GRID1_SEG14,   GRID3_SEG14,   GRID2_SEG14},\
    {1, GRID1_SEG10,   GRID3_SEG10,   GRID2_SEG10},\
    {1, GRID1_SEG7,    GRID3_SEG7,    GRID2_SEG7},\
    {1, GRID1_SEG6,    GRID3_SEG6,    GRID2_SEG6},\
    {1, GRID1_SEG5,    GRID3_SEG5,    GRID2_SEG5},\
    {1, GRID1_SEG4,    GRID3_SEG4,    GRID2_SEG4},\
    {1, GRID1_SEG3,    GRID3_SEG3,    GRID2_SEG3},\
    {1, GRID1_SEG2,    GRID3_SEG2,    GRID2_SEG2},\
    {1, GRID1_SEG1,    GRID3_SEG1,    GRID2_SEG1},\
    {0, GRID3_SEG8,    GRID1_SEG8,    GRID2_SEG8},\
    {0, GRID3_SEG7,    GRID1_SEG7,    GRID2_SEG7},\
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer (US)
 *----------------------------------------------------------------------------*/
#define KC_OSSW_ENABLE
#define KB_DEFAULT_OS_MAC
#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,                                                KC_F13,   KC_F14,   KC_F15,   KC_F16,  \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,     KC_BSPC,    KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_BSLS,    KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,              KC_ENT,                                   KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,              KC_UP,              KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
        KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                                 KC_RALT,  KC_RWIN,  MO(WIN_FN), KC_RCTL,    KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,              KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer (US)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
        _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,                                              _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,              _______,                                  _______,  _______,  _______,           \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,   _______, \
        _______,  GU_TOGG,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,            _______)

/*------------------------------------------------------------------------------
 * 5.3 Mac Base Layer (US)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
    KEYMAP( \
        KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,                                              KC_F13,   KC_F14,   KC_F15,   KC_F16,  \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,     KC_BSPC,    KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_BSLS,    KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,              KC_ENT,                                   KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,              KC_UP,              KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, KC_ROPTN, MO(MAC_FN), KC_RCTL,    KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,              KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.4 Mac FN Layer (US)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP( \
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,                                              _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,   _______,\
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,  _______,              _______,                                  _______,  _______,  _______,           \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,    _______, \
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,            _______ )

/*------------------------------------------------------------------------------
 * 5.5 Reserve Layer (US)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
        KEYMAP( \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                                            _______,  _______,  _______,  _______, \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,   _______, \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,                                  _______,  _______,  _______,           \
                _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,    _______, \
                _______,  _______,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,            _______ )

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                             0,      0,      0,    0,      \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0,      0,    0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0,      0,    0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                             0,      0,      0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,                0,                  0,      0,      0,    0,\
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,         0,       0,      0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                             0,      0,      0,    0,      \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0,      0,    0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0,      0,    0,\
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                             0,      0,      0,\
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,                0,                  0,      0,      0,    0,\
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,         0,       0,      0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                             0,      0,      0,    0,      \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_MEMU,   XB_XBOX, 0,      0,      0,    0, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       0,       0,         0,       0,      0,      0,    0, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                                             0,      0,      0, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,            XB_UP,              0,      0,      0,    0, \
        XB_LT,   0,       0,                                  0,                                  0,       0,       0,       XB_RT,   XB_LEFT, XB_DOWN,   XB_RGHT, 0,      0)

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
