/**
 * @file keychron_c100_he_8k_uk.h
 * @brief Configuration for Keychron C100 HE 8K (ISO UK Layout)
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
 * Switch Configuration
 *----------------------------------------------------------------------------*/
#define KB_TRAVEL_UNIT_005
#define MULTI_SWITCH_ENABLE
#    define ZERO_TRAVEL_DEAD_ZONE 100

#define SWITCHS_ID_NUM              4
#define SUPPORT_SWITCHS             0b1111000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      8500

/* SW0 - Baibing */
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
#define KB_PRODUCT_ID       0x0498
#define KB_DEVICE_VER       0x0100
#define KB_PRODUCT_NAME     "Keychron C100 HE 8K"
#define KB_PRODUCT_NAME_LEN 19      /* Character count (not including null) */

/* USB String Descriptor for Product Name (UTF-16LE encoded) */
#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    /* bLength: (KB_PRODUCT_NAME_LEN * 2 + 2) = 40 bytes */ \
    0x28, \
    0x03,                                       /* bDescriptorType: String descriptor */ \
    'K', 0x00,                                  /* 'K' */ \
    'e', 0x00,                                  /* 'e' */ \
    'y', 0x00,                                  /* 'y' */ \
    'c', 0x00,                                  /* 'c' */ \
    'h', 0x00,                                  /* 'h' */ \
    'r', 0x00,                                  /* 'r' */ \
    'o', 0x00,                                  /* 'o' */ \
    'n', 0x00,                                  /* 'n' */ \
    ' ', 0x00,                                  /* ' ' */ \
    'C', 0x00,                                  /* 'C' */ \
    '1', 0x00,                                  /* '1' */ \
    '0', 0x00,                                  /* '0' */ \
    '0', 0x00,                                  /* '0' */ \
    ' ', 0x00,                                  /* ' ' */ \
    'H', 0x00,                                  /* 'H' */ \
    'E', 0x00,                                  /* 'E' */ \
    ' ', 0x00,                                  /* ' ' */ \
    '8', 0x00,                                  /* '8' */ \
    'K', 0x00                                   /* 'K' */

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
#define KB_NUM_ENCODERS             1

#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0       /* Encoder push button row */
#define KB_ENCODER_COL_INDEX        19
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
#define KB_SNLED27351_DRIVER
// #define KB_DIP_LAYER_ENABLE
// #define KB_DIP_LAYER_ACTIVE_WIN
#define KB_DIP_3POS_FUNC_ENABLE

/* Additional direct defines */
// #define PROFILE_COMB_KEY
#define KEYBOARD_SHARED_EP
#define BL_TRIG_KEY KC_HOME
#define KB_FACTORY_TEST_EXIT_REQUIRES_FN

/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins (3-position DIP switch)
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA17_FUNC_CTL_GPIO_A_17, IOC_PAD_PA17, HPM_GPIO0, GPIO_DO_GPIOA, 17}, \
    {IOC_PA16_FUNC_CTL_GPIO_A_16, IOC_PAD_PA16, HPM_GPIO0, GPIO_DO_GPIOA, 16}  \
}

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (SNLED27351)
 *----------------------------------------------------------------------------*/
#define KB_LED_DRIVER_COUNT     2  /* Number of LED driver chips. */
#define KB_DRIVER_CS_PINS  { \
    {IOC_PA24_FUNC_CTL_GPIO_A_24, IOC_PAD_PA24, HPM_GPIO0, GPIO_DO_GPIOA, 24}, \
    {IOC_PA25_FUNC_CTL_GPIO_A_25, IOC_PAD_PA25, HPM_GPIO0, GPIO_DO_GPIOA, 25}  \
}
#define KB_DRIVER_EN_PINS  {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

/*------------------------------------------------------------------------------
 * 2.6 Indicator LED Pins (Physical LEDs)
 *----------------------------------------------------------------------------*/
/* Caps Lock */
#define KB_LED_CAPS_LOCK_IO_MODE    IOC_PA09_FUNC_CTL_GPIO_A_09
#define KB_LED_CAPS_LOCK_PAD        IOC_PAD_PA09
#define KB_LED_CAPS_LOCK_PORT       GPIO_DO_GPIOA
#define KB_LED_CAPS_LOCK_PIN        9

/* Win Lock */
#define KB_LED_WIN_LOCK_IO_MODE     IOC_PA11_FUNC_CTL_GPIO_A_11
#define KB_LED_WIN_LOCK_PAD         IOC_PAD_PA11
#define KB_LED_WIN_LOCK_PORT        GPIO_DO_GPIOA
#define KB_LED_WIN_LOCK_PIN         11

/* Num Lock */
#define KB_LED_NUM_LOCK_IO_MODE     IOC_PA10_FUNC_CTL_GPIO_A_10
#define KB_LED_NUM_LOCK_PAD         IOC_PAD_PA10
#define KB_LED_NUM_LOCK_PORT        GPIO_DO_GPIOA
#define KB_LED_NUM_LOCK_PIN         10

/* Power-on indicator enable (for physical LEDs) */
#define KB_POWER_ON_INDICATOR_ENABLE

/* Red RGB flash feedback when Win-lock is toggled by 3s long-press */
#define WIN_LOCK_RED_FLASH_ENABLE
/* Hold the Win-lock indicator until the power-on LED startup finishes */
#define WIN_LOCK_WAIT_LED_START_ENABLE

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
#define TRAVEL_MIN_VAR_BOTTOM    50      /* >1.7 mm */
#define TRAVEL_MIN_VAR_SPLIT     2500    /* 1.7 mm, configured unit: 0.001 mm */
/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (4000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              600  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  32       /* BUFFER_SIZE must be a power of 2 */

/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      600     /* ADC threshold value */

/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   30
  /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b000000000000000000000,  \
        0b000000000000000000000,  \
        0b000000000000000000000,  \
        0b000000000000000000000,  \
        0b000000000000000000000,  \
        0b000000000000001000000,  \
}
/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 *     22 bits per row (MSB=col21 ... LSB=col0)
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b001111111111111111111,  \
        0b111111111111111111111,  \
        0b111111111111111111111,  \
        0b011100001111111111111,  \
        0b111101010111111111111,  \
        0b001111111110001000111,  \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping (matrix position -> LED index)
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
      {{0,   14,  28,  42,  56,  70,  84,  98,  1,   15,  29,  43,  57,  71,  85,  99,  4,   18,  32,  255, 255}, \
       {2,   16,  30,  44,  58,  72,  86, 100,  3,   17,  31,  45,  59,  73,  87,  46,  60,  74,  88,  102,   9}, \
       {5,   19,  33,  47,  61,  75,  89, 103,  6,   20,  34,  48,  62,  76,  90, 104,  23,  37,  51,   65,  79}, \
       {7,   21,  35,  49,  63,  77,  91, 105,  8,   22,  36,  50,  64, 255, 255, 255, 255,  78,  92,  106, 255}, \
       {10,  24,  38,  52,  66,  11,  25,  39,  53,  67,  12,  26, 255,  40, 255,  54, 255,  68,  82,   96,  93}, \
       {80,  94, 108, 255, 255, 255,  81, 255, 255, 255,  95,  13,  27,  41,  55,  69,  83,  97, 111,  255, 255}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     108

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              79
#define KB_RGB_X_INDEX              80
#define KB_RGB_C_INDEX              81

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (Full-size ISO UK Layout, 6x22 matrix)
 *     Row 0: ESC, F1-F12, PSCR, CTANA, RGB, F13-F15, MUTE(encoder), empty x2
 *     Row 1-2: Full numpad row (21 keys + XXXX)
 *     Row 3: CapsLock row (16 keys + XXXX x6)
 *     Row 4: Shift row (18 keys)
 *     Row 5: Ctrl row (13 keys)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012,       K013, K014, K015, K016, K017, K018, K019, \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120,\
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,\
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,                         K314, K315, K316,      \
    K400, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411,      K412,       K413,       K414, K415, K416, K417,\
    K500, K501, K502,                   K503,                   K504, K505, K506, K507, K508, K509, K510, K511, K512             \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016, K017, K018, K019,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, XXXX, XXXX, XXXX, K314, K315, K316, XXXX,}, \
   {K400, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411,XXXX, K412, XXXX, K413, XXXX, K414, K415, K416, K417,}, \
   {K500, K501, K502, XXXX, XXXX, XXXX, K503, XXXX, XXXX, XXXX, K504, K505, K506, K507, K508, K509, K510, K511, K512, XXXX, XXXX,}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (Full-size ISO UK Layout)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012,       K013, K014, K015, K016, K017, K018,        \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120,  \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,   \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,                         K314, K315, K316,    \
    K400, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411,      K412,       K413,       K414, K415, K416, K417,   \
    K500, K501, K502,                   K503,                   K504, K505, K506, K507, K508, K509, K510, K511, K512       \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016, K017, K018, NLED,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, K119, K120, }, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, K219, K220,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, NLED, NLED, NLED, K314, K315, K316, NLED,}, \
   {K400, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, NLED, K412, NLED, K413, NLED, K414, K415, K416, K417,}, \
   {K500, K501, K502, NLED, NLED, NLED, K503, NLED, NLED, NLED, K504, K505, K506, K507, K508, K509, K510, K511, K512, NLED, NLED,}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping (108 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
         0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,       13, 14,  15,  16,  17,  18,\ 
        19,  20,  21,  22,  23,  24,   25, 26,  27,  28,  29,  30,  31,  32,  33,  34, 35,  36,  37,  38,  39,\
        40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55, 56,  57,  58,  59,  60,\
        61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,                     75,  76,\
        77,  78,       79,  80,  81,  82,  83,  84,  85,  86,  87,  88,       89,      90,       91,  92,  93,\
        94,  95,  96,  97,                 98,                 99,  100, 101,102, 103,104, 105, 106,107

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions (108 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
        {0, 0}, {21, 0}, {31, 0}, {42, 0}, {52, 0}, {68, 0}, {78, 0}, {88, 0}, {99, 0}, {115, 0}, {125, 0}, {135, 0}, {145, 0}, {159, 0},           {169,0}, {180, 0}, {193, 0}, {203, 0}, {214, 0},\
        {0,15}, {10,15}, {21,15}, {31,15}, {42,15}, {52,15}, {63,15}, {73,15}, {83,15}, { 94,15}, {104,15}, {115,15}, {125,15}, {141,15}, {159,15}, {169,15}, {180,15}, {193,15}, {203,15}, {214,15}, {224,15}, \
        {3,27}, {16,27}, {26,27}, {36,27}, {47,27}, {57,27}, {68,27}, {78,27}, {89,27}, { 99,27}, {109,27}, {120,27}, {130,27}, {143,27}, {159,27}, {169,27}, {180,27}, {193,27}, {203,27}, {214,27}, {224,34},\
        {4,40}, {18,40}, {29,40}, {39,40}, {50,40}, {60,40}, {70,40}, {81,40}, {91,40}, {102,40}, {112,40}, {123,40}, {139,40},                                         {193,40}, {203,40}, {214,40}, \
        {7,52}, {10,52}, {23,52}, {34,52}, {44,52}, {55,52}, {65,52}, {76,52}, {86,52}, { 96,52}, {107,52}, {117,52},           {137,52},           {169,52},           {193,52}, {203,52}, {214,52}, {224,58},\
        {1,64}, {14,64}, {27,64},                            {66,64},                             {105,64}, {119,64}, {132,64}, {145,64}, {159,64}, {169,64}, {180,64}, {198,64}, {214,64} \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags (108 LEDs)
 *     0x04 = LED_FLAG_KEYLIGHT, 0x05 = LED_FLAG_KEYLIGHT | LED_FLAG_MODIFIER
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04, 0x04, 0x04, 0x04, 0x04, \
    0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,                         0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04,       0x04,       0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04,                   0x04,                   0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors (108 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    /* Row 0 (0-18) */ \
    DC_RED, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW,         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    /* Row 1 (19-39) */ \
    DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    /* Row 2 (40-60) */ \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    /* Row 3 */ \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_BLU,                         DC_YLW, DC_YLW, DC_YLW, \
    /* Row 4 */ \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_YLW,         DC_YLW,         DC_YLW, DC_YLW, DC_YLW, DC_RED, \
    /* Row 5 */ \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region (108 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    /* Row 0 (0-18) */ \
    0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,               0,      0,       0,     0,     0,     0, \
    /* Row 1 (19-39) */ \
    0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,     0,     0,     0, \
    /* Row 2 (40-60) */ \
    0,        0,       1,      0,      0,      0,      0,      0,      0,      0,       0,      0,     0,      0,       0,      0,       0,     0,     0,     0,     0, \
    /* Row 3 */ \
    0,        1,       1,      1,      0,      0,      0,      0,      0,      0,       0,      0,             0,                               0,     0,     0, \
    /* Row 4 */ \
    0,        0,       0,      0,      0,      0,      0,      0,      0,      0,       0,      0,             0,               0,              0,     0,     0,     0, \
    /* Row 5 */ \
    0,        0,       0,                              0,                               0,      0,     0,      0,       0,      0,       0,     0,     0 \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/
#define KC_OSSW_ENABLE

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,                 KC_PSCR,  KC_SCRL,  KC_PAUS,  KC_CALC,   KC_VOLD,   KC_VOLU,   KC_MUTE, \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,     KC_BSPC,    KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_ENT,     KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,                                               KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,              KC_UP,              KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
        KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                                 KC_RALT,  KC_RWIN, MO(WIN_FN), KC_RCTL,    KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
        _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,                _______, _______,  _______,  _______,  _______,  _______, RGB_TOG, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______,                                              _______,  _______,  _______,           \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,  _______, \
        _______,  GU_TOGG,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.3 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
    KEYMAP( \
        KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,                KC_SNAP,  _______,  _______,  _______,  KC_VOLD,  KC_VOLU, KC_MUTE, \
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,     KC_BSPC,    KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_ENT,     KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,                                               KC_P4,    KC_P5,    KC_P6,             \
        KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,              KC_UP,              KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, KC_ROPTN, MO(MAC_FN), KC_RCTL,    KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT)

/*------------------------------------------------------------------------------
 * 5.4 Mac FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP( \
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,                 _______,  _______,  _______,  _______,  _______,  _______, RGB_TOG, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        KC_OSSW,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,  _______,  _______,                                              _______,  _______,  _______,           \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,  _______, \
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.5 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                _______,  _______,  _______,  _______,  _______,  _______, _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                                              _______,  _______,  _______,           \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,              _______,            _______,  _______,  _______,  _______, \
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______)

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                          0,       0,       0,           \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,                0,                0,       0,       0,       0, \
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                                          0,       0,       0,           \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,                0,                0,       0,       0,       0, \
        0,       0,       0,                                  0,                                  0,       0,       0,       0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,       0,       0,       0,       0,       0, \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_MEMU, XB_XBOX, 0,       0,       0,       0, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                                          0,       0,       0,           \
        XB_L3,   0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,           XB_UP,              0,       0,       0,       0, \
        XB_LT,   0,       0,                                  0,                                  0,       0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT, 0,       0)

/*##############################################################################
 * 7. LED DRIVER CONFIGURATION (SNLED27351, 108 LEDs)
 *    Format: {driver_index, R_address, G_address, B_address}
 *############################################################################*/
#    define SNLED27351_CURRENT_TUNE \
        { 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30 }
#define KB_SNLED27351_LEDS { \
    /* Row 0: ESC to F12, Print Screen area (0-18, 19 LEDs) */ \
    {0, SW1_16,  SW3_16,  SW2_16}, \
    {0, SW1_14,  SW3_14,  SW2_14}, \
    {0, SW1_13,  SW3_13,  SW2_13}, \
    {0, SW1_12,  SW3_12,  SW2_12}, \
    {0, SW1_11,  SW3_11,  SW2_11}, \
    {0, SW1_10,  SW3_10,  SW2_10}, \
    {0, SW1_9,   SW3_9,   SW2_9},  \
    {0, SW1_8,   SW3_8,   SW2_8},  \
    {0, SW1_7,   SW3_7,   SW2_7},  \
    {0, SW1_6,   SW3_6,   SW2_6},  \
    {0, SW1_5,   SW3_5,   SW2_5},  \
    {0, SW1_4,   SW3_4,   SW2_4},  \
    {0, SW1_3,   SW3_3,   SW2_3},  \
    {0, SW1_2,   SW3_2,   SW2_2},  \
    {0, SW1_1,   SW3_1,   SW2_1},  \
    {1, SW7_1,   SW9_1,   SW8_1},  \
    {0, SW10_1,  SW12_1,  SW11_1}, \
    {0, SW10_2,  SW12_2,  SW11_2}, \
    {0, SW10_3,  SW12_3,  SW11_3}, \
 \
    /* Row 1: Number row (19-39, 21 LEDs) */ \
    {0, SW4_16,  SW6_16,  SW5_16}, \
    {0, SW4_15,  SW6_15,  SW5_15}, \
    {0, SW4_14,  SW6_14,  SW5_14}, \
    {0, SW4_13,  SW6_13,  SW5_13}, \
    {0, SW4_12,  SW6_12,  SW5_12}, \
    {0, SW4_11,  SW6_11,  SW5_11}, \
    {0, SW4_10,  SW6_10,  SW5_10}, \
    {0, SW4_9,   SW6_9,   SW5_9},  \
    {0, SW4_8,   SW6_8,   SW5_8},  \
    {0, SW4_7,   SW6_7,   SW5_7},  \
    {0, SW4_6,   SW6_6,   SW5_6},  \
    {0, SW4_5,   SW6_5,   SW5_5},  \
    {0, SW4_4,   SW6_4,   SW5_4},  \
    {0, SW4_3,   SW6_3,   SW5_3},  \
    {0, SW4_2,   SW6_2,   SW5_2},  \
    {0, SW4_1,   SW6_1,   SW5_1},  \
    {1, SW1_2,   SW3_2,   SW2_2},  \
    {0, SW10_4,  SW12_4,  SW11_4}, \
    {0, SW10_5,  SW12_5,  SW11_5}, \
    {0, SW10_6,  SW12_6,  SW11_6}, \
    {0, SW10_7,  SW12_7,  SW11_7}, \
 \
    /* Row 2: QWERTY row (40-60, 21 LEDs) */ \
    {0, SW7_16,  SW9_16,  SW8_16}, \
    {0, SW7_15,  SW9_15,  SW8_15}, \
    {0, SW7_14,  SW9_14,  SW8_14}, \
    {0, SW7_13,  SW9_13,  SW8_13}, \
    {0, SW7_12,  SW9_12,  SW8_12}, \
    {0, SW7_11,  SW9_11,  SW8_11}, \
    {0, SW7_10,  SW9_10,  SW8_10}, \
    {0, SW7_9,   SW9_9,   SW8_9},  \
    {0, SW7_8,   SW9_8,   SW8_8},  \
    {0, SW7_7,   SW9_7,   SW8_7},  \
    {0, SW7_6,   SW9_6,   SW8_6},  \
    {0, SW7_5,   SW9_5,   SW8_5},  \
    {0, SW7_4,   SW9_4,   SW8_4},  \
    {0, SW7_3,   SW9_3,   SW8_3},  \
    {0, SW7_2,   SW9_2,   SW8_2},  \
    {0, SW7_1,   SW9_1,   SW8_1},  \
    {1, SW1_1,   SW3_1,   SW2_1},  \
    {0, SW10_8,  SW12_8,  SW11_8}, \
    {0, SW10_9,  SW12_9,  SW11_9}, \
    {0, SW10_10, SW12_10, SW11_10}, \
    {0, SW10_11, SW12_11, SW11_11}, \
 \
    /* Row 3: Home row - ASDF */ \
    {1, SW1_16,  SW3_16,  SW2_16}, \
    {1, SW1_15,  SW3_15,  SW2_15}, \
    {1, SW1_14,  SW3_14,  SW2_14}, \
    {1, SW1_13,  SW3_13,  SW2_13}, \
    {1, SW1_12,  SW3_12,  SW2_12}, \
    {1, SW1_11,  SW3_11,  SW2_11}, \
    {1, SW1_10,  SW3_10,  SW2_10}, \
    {1, SW1_9,   SW3_9,   SW2_9},  \
    {1, SW1_8,   SW3_8,   SW2_8},  \
    {1, SW1_7,   SW3_7,   SW2_7},  \
    {1, SW1_6,   SW3_6,   SW2_6},  \
    {1, SW1_5,   SW3_5,   SW2_5},  \
    {1, SW1_3,   SW3_3,   SW2_3},  \
    {1, SW10_9,  SW12_9,  SW11_9}, \
    {1, SW10_8,  SW12_8,  SW11_8}, \
    {1, SW10_7,  SW12_7,  SW11_7}, \
 \
    /* Row 4: Shift row - ZXCV */ \
    {1, SW7_16,  SW9_16,  SW8_16}, \
    {1, SW7_15,  SW9_15,  SW8_15}, \
    {1, SW7_14,  SW9_14,  SW8_14}, \
    {1, SW7_13,  SW9_13,  SW8_13}, \
    {1, SW7_12,  SW9_12,  SW8_12}, \
    {1, SW7_11,  SW9_11,  SW8_11}, \
    {1, SW7_10,  SW9_10,  SW8_10}, \
    {1, SW7_9,   SW9_9,   SW8_9},  \
    {1, SW7_8,   SW9_8,   SW8_8},  \
    {1, SW7_7,   SW9_7,   SW8_7},  \
    {1, SW7_6,   SW9_6,   SW8_6},  \
    {1, SW7_5,   SW9_5,   SW8_5},  \
    {1, SW7_3,   SW9_3,   SW8_3},  \
    {1, SW7_2,   SW9_2,   SW8_2},  \
    {1, SW10_6,  SW12_6,  SW11_6}, \
    {1, SW10_5,  SW12_5,  SW11_5}, \
    {1, SW10_4,  SW12_4,  SW11_4}, \
    {1, SW10_3,  SW12_3,  SW11_3}, \
 \
    /* Row 5: Bottom row - Ctrl, Win, Alt, Space */ \
    {1, SW4_16,  SW6_16,  SW5_16}, \
    {1, SW4_15,  SW6_15,  SW5_15}, \
    {1, SW4_14,  SW6_14,  SW5_14}, \
    {1, SW4_10,  SW6_10,  SW5_10}, \
    {1, SW4_7,   SW6_7,   SW5_7},  \
    {1, SW4_6,   SW6_6,   SW5_6},  \
    {1, SW4_5,   SW6_5,   SW5_5},  \
    {1, SW4_4,   SW6_4,   SW5_4},  \
    {1, SW4_3,   SW6_3,   SW5_3},  \
    {1, SW4_2,   SW6_2,   SW5_2},  \
    {1, SW4_1,   SW6_1,   SW5_1},  \
    {1, SW10_2,  SW12_2,  SW11_2}, \
    {1, SW10_1,  SW12_1,  SW11_1}  \
}

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
