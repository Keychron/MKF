/**
 * @file keychron_q2_he_8k_us.h
 * @brief Configuration for Keychron Q2 HE 8K (ANSI US Layout - 65%)
 *
 * Configuration Module Order:
 * 1. Product Information (USB Descriptor)
 * 2. Hardware Configuration (MCU, Pins, Drivers)
 * 3. Matrix Configuration (Rows, Cols, Mask)
 * 4. RGB/LED Configuration (LED Count, Positions, Colors)
 * 5. Keymap Configuration (Layouts)
 * 6. Profile Configuration (XInput, etc.)
 * 7. LED Driver Configuration (SN3734)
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
#define CALIB_COMPENSATION_VAL      8000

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
#endif

/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x1020
#define KB_DEVICE_VER       0x0110
#define KB_PRODUCT_NAME     "Keychron Q2 HE 8K"
#define KB_PRODUCT_NAME_LEN 17      /* Character count (not including null) */
#define VIA_FIRMWARE_VERSION 0x00000002

/* USB String Descriptor for Product Name (UTF-16LE encoded) */
#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    /* bLength: (KB_PRODUCT_NAME_LEN * 2 + 2) = 36 bytes */ \
    0x24, \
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
    'Q', 0x00,                                 /* 'Q' */ \
    '2', 0x00,                                 /* '2' */ \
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
#define KB_MATRIX_COLS              16      /* 5 rows by 16 columns, including the encoder button */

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
#define KB_SN3734_DRIVER
#define KB_DIP_LAYER_ENABLE
#define KB_DIP_3POS_FUNC_ENABLE
#define J_KEY_ROW   2
#define Z_KEY_ROW   3
/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA13_FUNC_CTL_GPIO_A_13, IOC_PAD_PA13, HPM_GPIO0, GPIO_DO_GPIOA, 13}, \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8},  \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9}   \
}

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (SN3734)
 *----------------------------------------------------------------------------*/
#define KB_LED_DRIVER_COUNT     1  /* Number of LED driver chips. */
/* SN3734 CS and EN pins */
#define KB_DRIVER_CS_PINS  {{IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30}}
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
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06  \
}
#define KB_HALL_ADC_PIN_COUNT           10  /* Number of Hall ADC input pins. */

/*------------------------------------------------------------------------------
 * 2.9 ADC / Key Scan Configuration
 *----------------------------------------------------------------------------*/
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8  /* Number of multiplexer channels scanned. */
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2       /* ADC buffer count */
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2  /* Samples taken per ADC channel. */
#define KB_KEY_SCAN_ADC_ONCE_COUNT      5  /* Channels sampled by each ADC. */
#define KB_KEY_SCAN_ADC16_COUNT         2       /* Number of 16-bit ADC modules */
#define KB_KEY_SCAN_ADC0_CH             {5, 4, 3, 2, 1}         /* ADC0 channels */
#define KB_KEY_SCAN_ADC1_CH             {11, 10, 9, 13, 0}      /* ADC1 channels */
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3  /* Number of multiplexer select GPIOs. */
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x1000U, 0x4000U, 0x8000U}  /* PA12, PA14, PA15 */
#define TRAVEL_MIN_VAR_TOP       70      /* segment 1: travel 0-500    (unit 0.001 mm) */
#define TRAVEL_MIN_VAR_MID       60      /* segment 2: travel 501-2500 */
#define TRAVEL_MIN_VAR_BOTTOM    35      /* segment 3: travel 2501-3500 */
#define TRAVEL_MIN_VAR_SPLIT     500     /* boundary 1: 0.5 mm */
#define TRAVEL_MIN_VAR_SPLIT2    2500    /* boundary 2: 2.5 mm */
/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              600  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  32       /* BUFFER_SIZE must be a power of 2 */

/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          4
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      500     /* ADC threshold value */

/* Game key dead zone configuration */
#define KB_NORMAL_BTN_DEATH         400
#define KB_GAME_BTN_DEATH           400
#define KB_GAME_KEY_LIST            {{1,2},{2,1},{2,2},{2,3},{3,13},{4,12},{4,13},{4,14}}

/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 * Q2: 5 rows x 16 cols
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b0011111111111111,    \
        0b0111111111111111,    \
        0b0101111111111111,    \
        0b0110111111111101,    \
        0b0111111001000111,    \
    }
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   30       /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b0010000000000000,    \
        0b0100000000000001,    \
        0b0001000000000001,    \
        0b0010000000000001,    \
        0b0000000001000000,    \
}

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping (Q2 - 5 rows x 16 cols)
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
    {{0,  10,  20,  30,  40,  50,  60,  70,  1,  11,  21,  31,  41,  51,  255, 255,}, \
     {2,  12,  22,  32,  42,  52,  62,  72,  3,  13,  23,  33,  43,  53,  63,  255,}, \
     {4,  14,  24,  34,  44,  54,  64,  74,  5,  15,  25,  35,  45,  255, 65,  255,}, \
     {6,  255, 26,  36,  46,  56,  66,  76,  7,  17,  27,  37,  255, 57,  67,  255,}, \
     {8,  18,  28,  255, 255, 255, 68,  255, 255, 9,  19,  29,  39,  49,  69,  255,}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     66  /* Number of LEDs in the RGB matrix. */

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              44
#define KB_RGB_X_INDEX              45
#define KB_RGB_C_INDEX              46
#define CAPS_LOCK_INDEX       29
#define KB_RGB_WIN_LOCK_INDEX       57

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (65% Layout - 5 rows x 15 keys + encoder)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,   \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,       K213,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310,       K311, K312,   \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409    \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, XXXX,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, XXXX,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, XXXX, K213, XXXX,}, \
   {K300, XXXX, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, XXXX, K311, K312, XXXX,}, \
   {K400, K401, K402, XXXX, XXXX, XXXX, K403, XXXX, XXXX, K404, K405, K406, K407, K408, K409, XXXX,}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (65% Layout)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013,         \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,       K213,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310,       K311, K312,   \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409    \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, NLED, NLED,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, NLED,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, NLED, K213, NLED,}, \
   {K300, NLED, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, NLED, K311, K312, NLED,}, \
   {K400, K401, K402, NLED, NLED, NLED, K403, NLED, NLED, K404, K405, K406, K407, K408, K409, NLED,}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping (66 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
     0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13, \
    14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28, \
    29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,       41,  42, \
    43,       44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55, \
    56,  57,  58,                 59,            60,  61,  62,  63,  64,  65

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions (66 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {0,  0}, {12,   0}, {27,   0}, {42,   0}, {57,   0}, {72,   0}, {87,   0}, {102,   0}, {117,   0}, {132,   0}, {147,   0}, {162,   0}, {177,   0}, {201,   0}, \
    {4, 16}, {19,  16}, {34,  16}, {49,  16}, {64,  16}, {79,  16}, {94,  16}, {109,  16}, {124,  16}, {139,  16}, {154,  16}, {169,  16}, {184,  16}, {201,  16}, {224,  16}, \
    {6, 32}, {20,  32}, {35,  32}, {50,  32}, {65,  32}, {80,  32}, {95,  32}, {110,  32}, {125,  32}, {140,  32}, {155,  32}, {170,  32},             {201,  32}, {224,  32}, \
    {7, 48},            {27,  48}, {42,  48}, {57,  48}, {72,  48}, {87,  48}, {102,  48}, {117,  48}, {132,  48}, {147,  48}, {162,  48}, {184,  48}, {209,  48}, \
    {2, 64}, {16,  64}, {29,  64},                                  {93,  64},                        {147,  64}, {162,  64}, {177,  64}, {194,  64}, {209,  64}, {224,  64} \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags (66 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04, 0x04, \
    0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04,                   0x04,             0x04, 0x04, 0x04, 0x04, 0x04, 0x04 \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors (66 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_RED, DC_YLW, \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                 DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region (66 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,            0,     0, \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,                          0,                   0,     0,     0,     0,     0,     0 \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION (Q2 has 5 layers)
 *############################################################################*/

/* Layer definitions for Q2 */

/*------------------------------------------------------------------------------
 * 5.1 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
        KEYMAP(\
               KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,    KC_EQL,   KC_BSPC,  KC_MUTE,\
               KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,    KC_RBRC,  KC_BSLS,  KC_DEL, \
               KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,    KC_ENT,             KC_HOME,\
               KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,  KC_UP,  \
               KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                       KC_RCMMD, MO(MAC_FN), MO(_FN2),KC_LEFT,  KC_DOWN,  KC_RGHT)

#define KB_KEYMAP_WIN_0 \
        KEYMAP(\
               KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,      KC_MINS,  KC_EQL,   KC_BSPC,  KC_MUTE, \
               KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,      KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_DEL,  \
               KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,   KC_QUOT,  KC_ENT,             KC_HOME, \
               KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,    KC_SLSH,            KC_RSFT,  KC_UP,   \
               KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                       KC_RALT,  MO(WIN_FN), MO(_FN2),  KC_LEFT,  KC_DOWN,  KC_RGHT)

#define KB_KEYMAP_MAC_1 \
        KEYMAP(\
               KC_GRV,   KC_BRID,  KC_BRIU,  KC_MCTL,  KC_LPAD,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,    KC_VOLU,  _______,  RGB_TOG, \
               RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______, \
               _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,  _______,    _______,            KC_END,  \
               _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,              _______,  _______, \
               _______,  _______,  _______,                                _______,                      _______,  _______,    _______,  _______,  _______,  _______)

#define KB_KEYMAP_WIN_1 \
         KEYMAP(\
                KC_GRV,   KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  RGB_TOG, \
                RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
                _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______,            KC_END,  \
                _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______, \
                _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______ )

#define KB_KEYMAP_WIN_MAC \
         KEYMAP(\
                KC_TILD,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,  _______, \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______, \
                _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______, \
                _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______ )
/*------------------------------------------------------------------------------
 * 5.5 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
           _______,  _______,  _______,  _______,  _______,  _______, _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______)

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0, \
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0, \
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       XB_MEMU, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                XB_XBOX, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,   XB_UP, \
        XB_LT,   0,       0,                                  0,                         0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT)

/*##############################################################################
 * 7. LED DRIVER CONFIGURATION (SN3734) - 66 LEDs
 * Q2 uses SN3734 single-chip LED driver
 * Format: {driver, R_location, G_location, B_location}
 *############################################################################*/
#define KB_SN3734_LEDS { \
    /* Row 0: ESC to Del (14 LEDs) */ \
    {0, CS3_SW1,  CS1_SW1,  CS2_SW1 },  \
    {0, CS3_SW2,  CS1_SW2,  CS2_SW2 },  \
    {0, CS3_SW3,  CS1_SW3,  CS2_SW3 },  \
    {0, CS3_SW4,  CS1_SW4,  CS2_SW4 },  \
    {0, CS3_SW5,  CS1_SW5,  CS2_SW5 },  \
    {0, CS3_SW6,  CS1_SW6,  CS2_SW6 },  \
    {0, CS3_SW7,  CS1_SW7,  CS2_SW7 },  \
    {0, CS3_SW8,  CS1_SW8,  CS2_SW8 },  \
    {0, CS3_SW9,  CS1_SW9,  CS2_SW9 },  \
    {0, CS3_SW10, CS1_SW10, CS2_SW10},  \
    {0, CS3_SW11, CS1_SW11, CS2_SW11},  \
    {0, CS3_SW12, CS1_SW12, CS2_SW12},  \
    {0, CS12_SW1, CS10_SW1, CS11_SW1},  \
    {0, CS12_SW2, CS10_SW2, CS11_SW2},  \
    \
    /* Row 1: Tab row (15 LEDs) */ \
    {0, CS6_SW1,  CS4_SW1,  CS5_SW1 },  \
    {0, CS6_SW2,  CS4_SW2,  CS5_SW2 },  \
    {0, CS6_SW3,  CS4_SW3,  CS5_SW3 },  \
    {0, CS6_SW4,  CS4_SW4,  CS5_SW4 },  \
    {0, CS6_SW5,  CS4_SW5,  CS5_SW5 },  \
    {0, CS6_SW6,  CS4_SW6,  CS5_SW6 },  \
    {0, CS6_SW7,  CS4_SW7,  CS5_SW7 },  \
    {0, CS6_SW8,  CS4_SW8,  CS5_SW8 },  \
    {0, CS6_SW9,  CS4_SW9,  CS5_SW9 },  \
    {0, CS6_SW10, CS4_SW10, CS5_SW10},  \
    {0, CS6_SW11, CS4_SW11, CS5_SW11},  \
    {0, CS6_SW12, CS4_SW12, CS5_SW12},  \
    {0, CS12_SW6, CS10_SW6, CS11_SW6},  \
    {0, CS12_SW7, CS10_SW7, CS11_SW7},  \
    {0, CS12_SW8, CS10_SW8, CS11_SW8},  \
    \
    /* Row 2: Caps row (14 LEDs) */ \
    {0, CS9_SW1,  CS7_SW1,  CS8_SW1 },  \
    {0, CS9_SW2,  CS7_SW2,  CS8_SW2 },  \
    {0, CS9_SW3,  CS7_SW3,  CS8_SW3 },  \
    {0, CS9_SW4,  CS7_SW4,  CS8_SW4 },  \
    {0, CS9_SW5,  CS7_SW5,  CS8_SW5 },  \
    {0, CS9_SW6,  CS7_SW6,  CS8_SW6 },  \
    {0, CS9_SW7,  CS7_SW7,  CS8_SW7 },  \
    {0, CS9_SW8,  CS7_SW8,  CS8_SW8 },  \
    {0, CS9_SW9,  CS7_SW9,  CS8_SW9 },  \
    {0, CS9_SW10, CS7_SW10, CS8_SW10},  \
    {0, CS9_SW11, CS7_SW11, CS8_SW11},  \
    {0, CS9_SW12, CS7_SW12, CS8_SW12},  \
    {0, CS12_SW9, CS10_SW9, CS11_SW9},  \
    {0, CS12_SW10,CS10_SW10,CS11_SW10}, \
    \
    /* Row 3: Shift row (13 LEDs) */ \
    {0, CS18_SW1, CS16_SW1, CS17_SW1},  \
    {0, CS18_SW3, CS16_SW3, CS17_SW3},  \
    {0, CS18_SW4, CS16_SW4, CS17_SW4},  \
    {0, CS18_SW5, CS16_SW5, CS17_SW5},  \
    {0, CS18_SW6, CS16_SW6, CS17_SW6},  \
    {0, CS18_SW7, CS16_SW7, CS17_SW7},  \
    {0, CS18_SW8, CS16_SW8, CS17_SW8},  \
    {0, CS18_SW9, CS16_SW9, CS17_SW9},  \
    {0, CS18_SW10,CS16_SW10,CS17_SW10}, \
    {0, CS18_SW11,CS16_SW11,CS17_SW11}, \
    {0, CS18_SW12,CS16_SW12,CS17_SW12}, \
    {0, CS12_SW11,CS10_SW11,CS11_SW11}, \
    {0, CS12_SW12,CS10_SW12,CS11_SW12}, \
    \
    /* Row 4: Ctrl row (10 LEDs) */ \
    {0, CS15_SW1, CS13_SW1, CS14_SW1 }, \
    {0, CS15_SW2, CS13_SW2, CS14_SW2 }, \
    {0, CS15_SW3, CS13_SW3, CS14_SW3 }, \
    {0, CS15_SW7, CS13_SW7, CS14_SW7 }, \
    {0, CS15_SW10,CS13_SW10,CS14_SW10}, \
    {0, CS15_SW11,CS13_SW11,CS14_SW11}, \
    {0, CS15_SW12,CS13_SW12,CS14_SW12}, \
    {0, CS15_SW6, CS13_SW6, CS14_SW6 }, \
    {0, CS15_SW8, CS13_SW8, CS14_SW8 }, \
    {0, CS15_SW9, CS13_SW9, CS14_SW9 }  \
}

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
