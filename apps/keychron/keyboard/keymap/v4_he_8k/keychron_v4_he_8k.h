/**
 * @file keychron_v4_he_8k.h
 * @brief Configuration for Keychron V4 HE 8K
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
#define SWITCHS_ID_NUM              1
#define SUPPORT_SWITCHS             0b1000000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      8000
/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             62100
#define SW0_DEFAULT_RANGE           25000
#define SW0_MIN_VALUE               25000
#define SW0_MAX_VALUE               65000
#define SW0_REF_ZERO_VAL            62118
#define SW0_REF_FULL_VAL            35856
#define SW0_FULL_TRAVEL_UNIT        3500
#define SW0_BTM_DEAD_TRAVEL         0
#define SW0_GAME_BTN_DEAD_VAL       2000
#define SW0_NORMAL_BTN_DEAD_VAL     2000
#define SW0_POLYNOMIAL              hall_curve_polynomial_baibing_005RT

/* SW1 - Ciyu Gaming */
#define SW1_ZERO_TRAVEL             64000
#define SW1_DEFAULT_RANGE           25200
#define SW1_MIN_VALUE               34000
#define SW1_MAX_VALUE               65000
#define SW1_REF_ZERO_VAL            62110
#define SW1_REF_FULL_VAL            36858
#define SW1_FULL_TRAVEL_UNIT        3400
#define SW1_BTM_DEAD_TRAVEL         0
#define SW1_GAME_BTN_DEAD_VAL       1500
#define SW1_NORMAL_BTN_DEAD_VAL     1500
#define SW1_POLYNOMIAL              hall_curve_polynomial_ciyupro_005RT

/* SW2 - Wanciwang */
#define SW2_ZERO_TRAVEL             61000
#define SW2_DEFAULT_RANGE           25000
#define SW2_MIN_VALUE               34000
#define SW2_MAX_VALUE               65000
#define SW2_REF_ZERO_VAL            61005
#define SW2_REF_FULL_VAL            35196
#define SW2_FULL_TRAVEL_UNIT        3400
#define SW2_BTM_DEAD_TRAVEL         0
#define SW2_GAME_BTN_DEAD_VAL       1500
#define SW2_NORMAL_BTN_DEAD_VAL     1500
#define SW2_POLYNOMIAL              hall_curve_polynomial_wanciwang_005RT
/* SW3 - Yulong */
#define SW3_ZERO_TRAVEL             61000
#define SW3_DEFAULT_RANGE           20000
#define SW3_MIN_VALUE               38000
#define SW3_MAX_VALUE               65000
#define SW3_REF_ZERO_VAL            60660
#define SW3_REF_FULL_VAL            40839
#define SW3_FULL_TRAVEL_UNIT        3100
#define SW3_BTM_DEAD_TRAVEL         0
#define SW3_GAME_BTN_DEAD_VAL       1500
#define SW3_NORMAL_BTN_DEAD_VAL     1500
#define SW3_POLYNOMIAL              hall_curve_polynomial_yulong_005RT
#endif

/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x1740
#define KB_DEVICE_VER       0x0101
#define KB_PRODUCT_NAME     "Keychron V4 HE 8K"
#define KB_PRODUCT_NAME_LEN 17      /* Character count (not including null) */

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
    'V', 0x00,                                 /* 'V' */ \
    '4', 0x00,                                 /* '4' */ \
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
#define KB_MATRIX_COLS              14
#define J_KEY_ROW   2
#define Z_KEY_ROW   3
#define PROF_TRIG_KEY_ROW 1
#define PROF_1_KEY_ROW 3
#define PROF_2_KEY_ROW 3
#define PROF_3_KEY_ROW 3
#define RATE_TRIG_KEY_ROW 2
#define RATE_1_KEY_ROW 3
#define RATE_2_KEY_ROW 3
#define RATE_3_KEY_ROW 3
#define BL_TRIG_KEY KC_BSLS
#define BL_CYCLE_KEY KC_RCTL
/*------------------------------------------------------------------------------
 * 2.2 Encoder Configuration
 *----------------------------------------------------------------------------*/
#define KB_NUM_ENCODERS             0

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
#define KB_WB20144P_DRIVER
#define KB_WB20144P_DRIVER_COUNT 2   /* Two WB20144P chips in cascade */
#define KB_DIP_3POS_FUNC_ENABLE
#define KB_DIP_2POS_FUNC_ENABLE
#define REPORT_RATE_COMB_KEY
#define PROFILE_COUNT 2
/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS {\
    {IOC_PA13_FUNC_CTL_GPIO_A_13, IOC_PAD_PA13, HPM_GPIO0, GPIO_DO_GPIOA, 13} \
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
    {IOC_PA14_FUNC_CTL_GPIO_A_14, IOC_PAD_PA14, HPM_GPIO0, GPIO_DO_GPIOA, 14}, \
    {IOC_PA15_FUNC_CTL_GPIO_A_15, IOC_PAD_PA15, HPM_GPIO0, GPIO_DO_GPIOA, 15}  \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/*------------------------------------------------------------------------------
 * 2.8 Hall ADC Pins
 *----------------------------------------------------------------------------*/
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB11, IOC_PAD_PB10, \
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04  \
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
#define TRAVEL_MIN_VAR    60      // Minimum ADC delta in counts.
#define KB_KEY_SCAN_FREQ                (6000U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              420  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  64       /* BUFFER_SIZE must be a power of 2 */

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
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   50
// //   /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b10000000000000,    \
        0b10000000000001,    \
        0b01000000000001,    \
        0b10000000000001,    \
        0b00000001000000,    \
    }

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 * V4 matrix with 5 rows and 14 columns
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b11111111111111,    \
        0b11111111111111,    \
        0b01111111111111,    \
        0b10111111111101,    \
        0b00111101000111,    \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping (V4, 5 rows by 14 columns)
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
    {{0,  10,  20,  30,  40,  50,  60,  70,  1,  11,  21,  31,  41,  51,}, \
     {2,  12,  22,  32,  42,  52,  62,  72,  3,  13,  23,  33,  43,  53,}, \
     {4,  14,  24,  34,  44,  54,  64,  74,  5,  15,  25,  35,  45,  255}, \
     {6,  255, 26,  36,  46,  56,  66,  76,  7,  17,  27,  37,  255, 57,}, \
     {8,  18,  28,  255, 255, 255, 68,  255, 9,  19,  29,  39,  255, 255,}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     61

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              41
#define KB_RGB_X_INDEX              42
#define KB_RGB_C_INDEX              43
#define CAPS_LOCK_INDEX             28
#define KB_RGB_WIN_LOCK_INDEX      54

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (60% Layout - 5 rows x 14 columns)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013,   \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310,       K311,   \
    K400, K401, K402,                   K403,              K404, K405, K406, K407     \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, XXXX}, \
   {K300, XXXX, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, XXXX, K311}, \
   {K400, K401, K402, XXXX, XXXX, XXXX, K403, XXXX, K404, K405, K406, K407, XXXX, XXXX}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (60% Layout)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                                 \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013,   \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310,       K311,   \
    K400, K401, K402,                   K403,              K404, K405, K406, K407     \
) {                                                                                             \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, NLED}, \
   {K300, NLED, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, NLED, K311}, \
   {K400, K401, K402, NLED, NLED, NLED, K403, NLED, K404, K405, K406, K407, NLED, NLED}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping (61 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
     0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13, \
    14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27, \
    28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,\
    41,       42,  43,       44,  45,  46,  47,  48,  49,  50,  51,  52,\
     53, 54,  55,                 56,            57,  58,  59,  60

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions (61 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {0,    0},  {16,   0},  {32,   0},  {48,   0},  {64,   0},  {80,   0},  {96,   0},  {112,  0},  {128,  0},  {144,  0},  {160,  0},  {176,  0},  {192,  0},  {212,  0},  \
    {3,   12},  {24,  12},  {40,  12},  {56,  12},  {72,  12},  {88,  12},  {104, 12},  {120, 12},  {136, 12},  {152, 12},  {168, 12},  {184, 12},  {200, 12},  {220, 12}, \
    {5,   24},  {28,  24},  {44,  24},  {60,  24},  {76,  24},  {92,  24},  {108, 24},  {124, 24},  {140, 24},  {156, 24},  {172, 24},  {188, 24},              {212, 24},  \
    {8,   36},  {36,  36},  {52,  36},  {68,  36},  {84,  36},  {100, 36},  {116, 36},  {132, 36},  {148, 36},  {164, 36},  {180, 36},              {212, 36}, \
    {2,   48},  {20,  48},  {38,  48},                                       {100, 48},                                      {160, 48},  {182, 48},  {204, 48},  {220, 48}  \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags (61 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x05, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x05, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04 \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors (61 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_RED, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_YLW,         \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                 DC_YLW, DC_YLW, DC_YLW, DC_YLW           \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region (61 LEDs)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
    0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,    0, \
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,    0,    \
    0, 0, 0,             0,          0, 0, 0, 0 \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/* Layer definitions for V4 */
#define KB_DYNAMIC_KEYMAP_LAYER_COUNT   4

/*------------------------------------------------------------------------------
 * 5.1 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_WIN_ONLY
// #define KB_KEYMAP_MAC_0 \
//     KEYMAP( \
//            KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, \
//            KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS, \
//            KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT, \
//            KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,             KC_SLSH,  KC_RSFT, \
//            KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, MO(MAC_FN), KC_ROPTN, KC_RCTL)

/*------------------------------------------------------------------------------
 * 5.2 Windows Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP(KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, \
           KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,           \
           KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,                      \
           KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,           \
           KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                                 KC_RALT,  MO(WIN_FN),MO(WIN_FN1), KC_RCTL)

/*------------------------------------------------------------------------------
 * 5.3 Mac FN Layer
 *----------------------------------------------------------------------------*/
// #define KB_KEYMAP_MAC_1 \
//     KEYMAP(KC_GRV,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______, \
//            RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
//            _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______, \
//            _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______,  _______, \
//            _______,  _______,  _______,                                _______,                                 _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.4 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP(_______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,           \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,                     \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,           \
           _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.5 Windows FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
           KC_GRV,   KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,   _______, \
           RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______,  _______, \
           _______,  _______,  _______,                                _______,                                 _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * 5.6 Windows FN1 Layer (the layer immediately after WIN_FN)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_2 \
    KEYMAP( \
           KC_TILD,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______,  _______, \
           _______,  _______,  _______,                                _______,                                 _______,  _______,  _______,  _______)

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,      \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0, \
        0,       0,       0,                                  0,                                  0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,     \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0, \
        0,       0,       0,                                  0,                                  0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,      \
        XB_VIEW, 0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       XB_Y,    0,       0,       0,       XB_MEMU, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, XB_X,    XB_B,    0,       XB_XBOX, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,   0, \
        XB_LT,   0,       0,                                  0,                                  XB_RT,   0,       0,       0)
/*------------------------------------------------------------------------------
 * 4.9 WB20144P LED Driver Mapping (61 LEDs)
 * Format: {driver, R, G, B}  with R/G/B = GRID_row * 16 + SEG_col
 *         written via the GRIDx_SEGy helpers from wb20144p.h.
 *----------------------------------------------------------------------------*/
#define KB_WB20144P_LEDS { \
    /* Row 0 – L→R: Esc 1 2 3 4 5 6 7 8 9 0 - = Bkspc */ \
    {1, GRID1_SEG15, GRID3_SEG15, GRID2_SEG15},\
    {1, GRID1_SEG14, GRID3_SEG14, GRID2_SEG14},\
    {1, GRID1_SEG13, GRID3_SEG13, GRID2_SEG13},\
    {1, GRID1_SEG12, GRID3_SEG12, GRID2_SEG12},\
    {1, GRID1_SEG11, GRID3_SEG11, GRID2_SEG11},\
    {1, GRID1_SEG10, GRID3_SEG10, GRID2_SEG10},\
    {1, GRID1_SEG9,  GRID3_SEG9,  GRID2_SEG9 },\
    {1, GRID1_SEG8,  GRID3_SEG8,  GRID2_SEG8 },\
    {1, GRID1_SEG7,  GRID3_SEG7,  GRID2_SEG7 },\
    {1, GRID1_SEG6,  GRID3_SEG6,  GRID2_SEG6 },\
    {1, GRID1_SEG5,  GRID3_SEG5,  GRID2_SEG5 },\
    {1, GRID1_SEG4,  GRID3_SEG4,  GRID2_SEG4 },\
    {1, GRID1_SEG3,  GRID3_SEG3,  GRID2_SEG3 },\
    {1, GRID1_SEG2,  GRID3_SEG2,  GRID2_SEG2 },\
    /* Row 1 – R→L: \ ] [ P O I U Y T R E W Q Tab */ \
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
\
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
    /* Row 3 – R→L: RShift / . , M N B V C X Z LShift (col1,11=no key) */ \
    {0, GRID1_SEG15, GRID3_SEG15, GRID2_SEG15},\
    {0, GRID1_SEG13, GRID3_SEG13, GRID2_SEG13},\
    {0, GRID1_SEG12, GRID3_SEG12, GRID2_SEG12},\
    {0, GRID1_SEG11, GRID3_SEG11, GRID2_SEG11},\
    {0, GRID1_SEG10, GRID3_SEG10, GRID2_SEG10},\
    {0, GRID1_SEG9,  GRID3_SEG9,  GRID2_SEG9 },\
    {0, GRID1_SEG8,  GRID3_SEG8,  GRID2_SEG8 },\
    {0, GRID1_SEG7,  GRID3_SEG7,  GRID2_SEG7 },\
    {0, GRID1_SEG6,  GRID3_SEG6,  GRID2_SEG6 },\
    {0, GRID1_SEG5,  GRID3_SEG5,  GRID2_SEG5 },\
    {0, GRID1_SEG4,  GRID3_SEG4,  GRID2_SEG4 },\
    {0, GRID1_SEG2,  GRID3_SEG2,  GRID2_SEG2 },\
    /* Row 4 – L→R: LShift Fn Space Bkspc (col0,1,3,4,5,7,8=no key) */ \
    {0, GRID4_SEG15, GRID6_SEG15, GRID5_SEG15},\
    {0, GRID4_SEG14, GRID6_SEG14, GRID5_SEG14},\
    {0, GRID4_SEG13, GRID6_SEG13, GRID5_SEG13},\
    {0, GRID4_SEG9,  GRID6_SEG9, GRID5_SEG9},\
    {0, GRID4_SEG6,  GRID6_SEG6,  GRID5_SEG6 },\
    {0, GRID4_SEG5,  GRID6_SEG5,  GRID5_SEG5 },\
    {0, GRID4_SEG4,  GRID6_SEG4,  GRID5_SEG4 },\
    {0, GRID4_SEG3,  GRID6_SEG3,  GRID5_SEG3 },\
}
/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
