/**
 * @file keychron_q5_he_8k_v3.h
 * @brief Configuration for Keychron Q5 HE 8K V3
 *
 * Ported to the current unified KB_* framework (see keychron_q1_he_8k_v3.h
 * for the reference template). This project follows the existing framework
 * conventions; do NOT add framework-wide features here.
 *
 * IMPORTANT: This file must NOT include any headers that depend on config.h
 * to avoid circular dependency.
 */

#pragma once

/* Forward-declare placeholder macros to avoid circular dependency. */
#define XXXX 0x0000
#define NLED 255
#define NCFG 255
#define KB_TRAVEL_UNIT_005
#define MULTI_SWITCH_ENABLE

#ifdef MULTI_SWITCH_ENABLE
#define SWITCHS_ID_NUM              2
#define SUPPORT_SWITCHS             0b1100000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      7000

/* SW0 - Gaote */
#define SW0_ZERO_TRAVEL             51000
#define SW0_DEFAULT_RANGE           21000
#define SW0_MIN_VALUE               15000
#define SW0_MAX_VALUE               60000
#define SW0_REF_ZERO_VAL            51532
#define SW0_REF_FULL_VAL            29924
#define SW0_FULL_TRAVEL_UNIT        3500
#define SW0_BTM_DEAD_TRAVEL         0
#define SW0_GAME_BTN_DEAD_VAL       1600
#define SW0_NORMAL_BTN_DEAD_VAL     1600
#define SW0_POLYNOMIAL              cy101_3p4v_curve_polynomial_qingning_005RT

/* SW1 - Ciyu Gaming */
#define SW1_ZERO_TRAVEL             50000
#define SW1_DEFAULT_RANGE           20000
#define SW1_MIN_VALUE               18000
#define SW1_MAX_VALUE               60000
#define SW1_REF_ZERO_VAL            50046
#define SW1_REF_FULL_VAL            29265
#define SW1_FULL_TRAVEL_UNIT        3400
#define SW1_BTM_DEAD_TRAVEL         0
#define SW1_GAME_BTN_DEAD_VAL       1300
#define SW1_NORMAL_BTN_DEAD_VAL     1300
#define SW1_POLYNOMIAL              cy101_3p4v_curve_polynomial_ciyu_005RT
#endif

/*##############################################################################
 * 1. PRODUCT INFORMATION
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x1053
#define KB_DEVICE_VER       0x0100
#define KB_PRODUCT_NAME     "Keychron Q5 HE 8K"
#define KB_PRODUCT_NAME_LEN 17      /* Character count (not including null) */

#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    0x24, \
    0x03, \
    'K', 0x00, \
    'e', 0x00, \
    'y', 0x00, \
    'c', 0x00, \
    'h', 0x00, \
    'r', 0x00, \
    'o', 0x00, \
    'n', 0x00, \
    ' ', 0x00, \
    'Q', 0x00, \
    '5', 0x00, \
    ' ', 0x00, \
    'H', 0x00, \
    'E', 0x00, \
    ' ', 0x00, \
    '8', 0x00, \
    'K', 0x00

/*##############################################################################
 * 2. HARDWARE CONFIGURATION
 *############################################################################*/

/* 2.1 Matrix Dimensions */
#define KB_MATRIX_ROWS              6
#define KB_MATRIX_COLS              20

/* 2.2 Encoder */
#define KB_NUM_ENCODERS             1
#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0
#define KB_ENCODER_COL_INDEX        18
#define KB_ENCODER_RESOLUTIONS      { 4 }
#define KB_ENCODER_ADDR             (1 << KB_ENCODER_COL_INDEX)

#define KB_ENCODER_SW_PAD           IOC_PAD_PA21
#define KB_ENCODER_SW_FUNC          IOC_PA21_FUNC_CTL_GPIO_A_21
#define KB_ENCODER_SW_PIN           21
#define KB_ENCODER_A_PAD            IOC_PAD_PA20
#define KB_ENCODER_A_FUNC           IOC_PA20_FUNC_CTL_GPIO_A_20
#define KB_ENCODER_A_PIN            20
#define KB_ENCODER_B_PAD            IOC_PAD_PA19
#define KB_ENCODER_B_FUNC           IOC_PA19_FUNC_CTL_GPIO_A_19
#define KB_ENCODER_B_PIN            19
#endif

/* 2.3 Driver Enable Flags */
#define KB_LINEAR_FILTER_KALMAN
#define KB_AUDIO_PWM_DRIVER
#define KB_WB20144P_DRIVER
#define KB_WB20144P_DRIVER_COUNT 3   /* Three cascaded WB20144P chips */
/* WB20144P uses SPI1; preserve PA22/PA23 for the profile LEDs. */
#define KB_DIP_LAYER_ENABLE
#define KB_DIP_3POS_FUNC_ENABLE
#define BL_TRIG_KEY KC_HOME  
#define FN_BL_TRIG_KEY KC_END

/* 2.4 DIP Switch Pins  (PA12, PA08, PA09) */
#define KB_DIP_SW_PINS  { \
    {IOC_PA12_FUNC_CTL_GPIO_A_12, IOC_PAD_PA12, HPM_GPIO0, GPIO_DO_GPIOA, 12}, \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8},  \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9}   \
}

/* 2.5 LED Driver Pins (WB20144P) */
#define KB_LED_DRIVER_COUNT     2
#define KB_DRIVER_CS_PINS  { \
    {IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30}, \
    {IOC_PA22_FUNC_CTL_GPIO_A_22, IOC_PAD_PA22, HPM_GPIO0, GPIO_DO_GPIOA, 22}  \
}
#define KB_DRIVER_EN_PINS  {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

/* 2.7 Key Scan Switch GPIO Pins  (PA13, PA14, PA15) */
#define KB_KEY_SCAN_SWITCH_GPIO_PINS  { \
    {IOC_PA13_FUNC_CTL_GPIO_A_13, IOC_PAD_PA13, HPM_GPIO0, GPIO_DO_GPIOA, 13}, \
    {IOC_PA14_FUNC_CTL_GPIO_A_14, IOC_PAD_PA14, HPM_GPIO0, GPIO_DO_GPIOA, 14}, \
    {IOC_PA15_FUNC_CTL_GPIO_A_15, IOC_PAD_PA15, HPM_GPIO0, GPIO_DO_GPIOA, 15}  \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

/* 2.8 Hall ADC Pins */
#define KB_HALL_ADC_PINS  { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB03, \
    IOC_PAD_PB11, IOC_PAD_PB10, IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB02, \
    IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04  \
}
#define KB_HALL_ADC_PIN_COUNT           14

/* 2.9 ADC / Key Scan Configuration  (Q5: 7 ADC channels per group) */
#define KB_KEY_SCAN_SWITCH_CH_COUNT     8
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2
#define KB_KEY_SCAN_ADC_ONCE_COUNT      7
#define KB_KEY_SCAN_ADC16_COUNT         2
#define KB_KEY_SCAN_ADC0_CH             {7,  6,  5,  4,  3,  2,  1 }
#define KB_KEY_SCAN_ADC1_CH             {11, 10, 9,  13, 0,  8,  12}
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x2000U, 0x4000U, 0x8000U}   /* PA13, PA14, PA15 */
#define TRAVEL_MIN_VAR_TOP       70      /* segment 1: travel 0-500    (unit 0.001 mm) */
#define TRAVEL_MIN_VAR_MID       60      /* segment 2: travel 501-2500 */
#define TRAVEL_MIN_VAR_BOTTOM    55      /* segment 3: travel 2501-3500 */
#define TRAVEL_MIN_VAR_SPLIT     500     /* boundary 1: 0.5 mm */
#define TRAVEL_MIN_VAR_SPLIT2    2500    /* boundary 2: 2.5 mm */
/* Timing & buffer */
#define KB_KEY_SCAN_FREQ                (6000U)
#define KB_ADC_SWITCH_TIME              600
#define KB_BUFFER_SIZE                  64

/* Space key dead zone */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      500

/* Long key (stabilizer key) debounce configuration
 * Apply eager per-key debounce only for keys with stabilizers
 * to prevent double-press caused by stabilizer bounce,
 * while keeping DEBOUNCE_NONE zero-latency for normal keys.
 */
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   30       /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b01000000000000000000, \
        0b00000010000000000000, \
        0b01000010000000000000, \
        0b00000001000000000000, \
        0b01000000100000000000, \
        0b00000000000001000000, \
}
/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b00111111111111111101, \
        0b01111111111111111111, \
        0b01111111111111111111, \
        0b00111101111111111111, \
        0b01111110111111111101, \
        0b00110111111001000111, \
    }

#define KB_MATRIX_INDEX_VALUE  \
    {{0,   255, 14,  28,  42,  56,  70,  84,  98,  1,   15,  29,  43,  57,  71,  85,  99,  11,  255, 255,}, \
     {2,   16,  30,  44,  58,  72,  86,  100, 3,   17,  31,  45,  59,  73,  87,  101, 25,  39,  53,  255,}, \
     {4,   18,  32,  46,  60,  74,  88,  102, 5,   19,  33,  47,  61,  75,  89,  103, 67,  81,  95,  255,}, \
     {6,   20,  34,  48,  62,  76,  90,  104, 7,   21,  35,  49,  63,  255, 77,  91,  105, 109, 255, 255,}, \
     {8,   255, 36,  50,  64,  9,   23,  37,  51,  65,  79,  93,  255, 107, 10,  24,  38,  52,  66,  255,}, \
     {78,  92,  106, 255, 255, 255, 12,  255, 255, 26,  40,  54,  68,  82,  96,  255, 80,  94,  255, 255,}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/
#define KB_RGB_MATRIX_LED_COUNT     101

/* Special RGB indices */
#define KB_RGB_Z_INDEX              81
#define KB_RGB_X_INDEX              82
#define KB_RGB_C_INDEX              83
#define KB_RGB_CAP_LOCK_INDEX       55
#define KB_RGB_WIN_LOCK_INDEX       90
#define CAPS_LOCK_INDEX             55
#define NUM_LOCK_INDEX              32

/* 4.2 KEYMAP Macro (ANSI Layout, 20 cols x 6 rows)
 *
 * Row 0 col 1 is the slot between Esc and F1 (physical gap) -> XXXX
 * Row 0 col 18 is the encoder button (K017, e.g. KC_MUTE)
 * Col 19 is unused (padding to match MATRIX_COLS = 20).
 */
#define KB_KEYMAP( \
    K000,       K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016, K017, \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313, K314, K315, K316,       \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410,       K411, K412, K413, K414, K415, K416, \
    K500, K501, K502,                   K503,             K504, K505, K506, K507, K508, K509,       K510, K511        \
) {                                                                                                                    \
   {K000, XXXX, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016, K017, XXXX,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, XXXX,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, XXXX,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, K313, K314, K315, K316, XXXX, XXXX,}, \
   {K400, XXXX, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, XXXX, K411, K412, K413, K414, K415, K416, XXXX,}, \
   {K500, K501, K502, XXXX, XXXX, XXXX, K503, XXXX, XXXX, K504, K505, K506, K507, K508, K509, XXXX, K510, K511, XXXX, XXXX,}, \
}

/* 4.3 LEDMAP Macro (encoder slot becomes NLED because encoder has no LED) */
#define KB_LEDMAP( \
    K000,       K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016,       \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313, K314, K315, K316,       \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410,       K411, K412, K413, K414, K415, K416, \
    K500, K501, K502,                   K503,             K504, K505, K506, K507, K508, K509,       K510, K511        \
) {                                                                                                                    \
   {K000, NLED, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015, K016, NLED, NLED,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, K115, K116, K117, K118, NLED,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, K215, K216, K217, K218, NLED,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, K313, K314, K315, K316, NLED, NLED,}, \
   {K400, NLED, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, NLED, K411, K412, K413, K414, K415, K416, NLED,}, \
   {K500, K501, K502, NLED, NLED, NLED, K503, NLED, NLED, K504, K505, K506, K507, K508, K509, NLED, K510, K511, NLED, NLED,}, \
}

/* 4.4 LED Matrix Coordinate Mapping (LED count = 101) */
#define KB_LED_MATRIX_CO \
      0,        1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  14,  15,  16, \
     17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, \
     36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54, \
     55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,       68,  69,  70,  71,       \
     72,       73,  74,  75,  76,  77,  78,  79,  80,  81,  82,       83,  84,  85,  86,  87,  88, \
     89,  90,  91,                 92,            93,  94,  95,  96,  97,  98,       99,  100

/* 4.5 LED Physical Positions */
#define KB_LED_POSITIONS { \
    {0, 0},            {22, 0},  {33, 0},  {44, 0},  {55, 0},  {71, 0},  {82, 0},  {93, 0},  {104, 0},             {121, 0},  {132, 0},  {143, 0},  {154, 0},  {167, 0},  {180, 0},  {191, 0},  {202, 0}, \
    {0, 12}, {11, 12}, {22, 12}, {33, 12}, {44, 12}, {55, 12}, {66, 12}, {77, 12}, {88, 12}, {99, 12},  {110, 12}, {121, 12}, {132, 12},            {149, 12}, {167, 12}, {180, 12}, {191, 12}, {202, 12}, {213, 12}, \
    {2, 24}, {17, 24}, {28, 24}, {39, 24}, {50, 24}, {61, 24}, {72, 24}, {83, 24}, {94, 24}, {105, 24}, {116, 24}, {127, 24}, {138, 24},            {152, 24}, {167, 24}, {180, 24}, {191, 24}, {202, 24}, {213, 30}, \
    {3, 36}, {19, 36}, {30, 36}, {41, 36}, {52, 36}, {63, 36}, {74, 36}, {85, 36}, {96, 36}, {107, 36}, {118, 36}, {129, 36},                       {148, 36}, {167, 36}, {180, 36}, {191, 36}, {202, 36},          \
    {5, 48},           {25, 48}, {36, 48}, {47, 48}, {58, 48}, {69, 48}, {80, 48}, {91, 48}, {102, 48}, {113, 48}, {124, 48},            {139, 48}, {156, 50},            {180, 48}, {191, 48}, {202, 48}, {213, 54}, \
    {1, 60}, {15, 60}, {29, 60},                               {70, 60},                                {110, 60}, {121, 60}, {132, 60}, {145, 62}, {156, 62}, {167, 62}, {185, 60},            {202, 60}             \
}

/* 4.6 LED Flags */
#define KB_LED_FLAGS { \
    4,        4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,    \
    4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,  \
    4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,  \
    4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,        4,   4,   4,   4,       \
    4,        4,   4,   4,   4,   4,   4,   4,   4,   4,   4,        4,   4,   4,   4,   4,   4,  \
    4,   4,   4,                  4,             4,   4,   4,   4,   4,   4,        4,   4        \
}

/* 4.7 Default Per-Key LED Colors */
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED,         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED,         DC_YLW, DC_YLW, DC_YLW, DC_YLW,         \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU,         DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_RED, \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                 DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW,         DC_YLW         \
}

/* 4.8 Default Mixed RGB Region */
#define KB_DEFAULT_REGION { \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,            0,     0,     0,     0,        \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,            0,     0,     0,     0,     0,     0, \
    0,     0,     0,                          0,                   0,     0,     0,     0,     0,     0,            0,     0          \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/* 5.1 Windows Base Layer */
#define KB_KEYMAP_WIN_0 \
    KEYMAP(KC_ESC,             KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,      KC_F10,   KC_F11,     KC_F12,     KC_DEL,   KC_F13,   KC_F14,   KC_F15,   KC_MUTE, \
           KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,       KC_MINS,  KC_EQL,     KC_BSPC,    KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
           KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,       KC_LBRC,  KC_RBRC,    KC_BSLS,    KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
           KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,    KC_QUOT,  KC_ENT,                 KC_HOME,  KC_P4,    KC_P5,    KC_P6,             \
           KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,     KC_SLSH,              KC_RSFT,    KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
           KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                       KC_RALT,  MO(WIN_FN), KC_RCTL,  KC_LEFT,    KC_DOWN,    KC_RGHT,            KC_P0,    KC_PDOT )

/* 5.2 Windows FN Layer */
#define KB_KEYMAP_WIN_1 \
    KEYMAP(_______,            KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,    KC_MUTE,  KC_VOLD,    KC_VOLU,    _______,  _______,  _______,  _______,  RGB_TOG, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,    _______,  _______,                KC_END,   _______,  _______,  _______,           \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,              _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,    _______,  _______,    _______,    _______,            _______,  _______ )

/* 5.3 Mac Base Layer */
#define KB_KEYMAP_MAC_0 \
    KEYMAP(KC_ESC,             KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,    KC_MUTE,  KC_VOLD,    KC_VOLU,    KC_DEL,   KC_F13,   KC_F14,   KC_F15,   KC_MUTE, \
           KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,       KC_MINS,  KC_EQL,     KC_BSPC,    KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS, \
           KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,       KC_LBRC,  KC_RBRC,    KC_BSLS,    KC_PGDN,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS, \
           KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,    KC_QUOT,  KC_ENT,                 KC_HOME,  KC_P4,    KC_P5,    KC_P6,             \
           KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,     KC_SLSH,              KC_RSFT,    KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT, \
           KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                       KC_RCMMD, MO(MAC_FN), KC_RCTL,  KC_LEFT,    KC_DOWN,    KC_RGHT,            KC_P0,    KC_PDOT )

/* 5.4 Mac FN Layer */
#define KB_KEYMAP_MAC_1 \
    KEYMAP(_______,            KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,      KC_F10,   KC_F11,     KC_F12,     _______,  _______,  _______,  _______,  RGB_TOG, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,    _______,  _______,                KC_END,   _______,  _______,  _______,           \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,              _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,    _______,  _______,    _______,    _______,            _______,  _______ )

/* 5.5 Reserve Layer (7-layer framework requires 7 keymaps, but only 4 used here;
   default config allocates DYNAMIC_KEYMAP_LAYER_COUNT = 7 so extra layers are _______) */
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP(_______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,    _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,  _______,                _______,  _______,  _______,  _______,           \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,    _______,              _______,    _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,    _______,  _______,    _______,    _______,            _______,  _______ )

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput)
 *############################################################################*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP(0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,         0,       0,         \
           0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,       0,         0,       0,      0, \
           0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0,                  0,       0),

#define KB_DEFAULT_PROFILE_1 \
    KEYMAP(0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,         0,       0,         \
           0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0,       0,       0,         0,       0,      0, \
           0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0,                  0,       0),

#define KB_DEFAULT_PROFILE_2 \
    KEYMAP(0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,         0,       0,      0, \
           XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_MEMU, 0,         0,       0,      0, \
           0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       XB_XBOX, 0,         0,       0,      0, \
           0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                0,       0,         0,       0,         \
           XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,   XB_UP,   0,         0,       0,      0, \
           XB_LT,   0,       0,                                  0,                         0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT, 0,         0),

/*##############################################################################
 * 7. LED DRIVER CONFIGURATION (WB20144P)
 *############################################################################*/
/*------------------------------------------------------------------------------
 * 4.9 WB20144P LED Driver Mapping (101 LEDs)
 * Format: {driver_index, R_address, G_address, B_address}
 *----------------------------------------------------------------------------*/
#define KB_WB20144P_LEDS { \
    {2, GRID7_SEG15,   GRID9_SEG15,   GRID8_SEG15},\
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
    {2, GRID7_SEG3,    GRID9_SEG3,    GRID8_SEG3},\
    {2, GRID7_SEG2,    GRID9_SEG2,    GRID8_SEG2},\
    {2, GRID7_SEG1,    GRID9_SEG1,    GRID8_SEG1},\
    {0, GRID9_SEG4,    GRID7_SEG4,    GRID8_SEG4},\
    {0, GRID9_SEG3,    GRID7_SEG3,    GRID8_SEG3},\
    {0, GRID9_SEG2,    GRID7_SEG2,    GRID8_SEG2},\
    \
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
    {0, GRID9_SEG8,    GRID7_SEG8,    GRID8_SEG8},\
    {0, GRID9_SEG7,    GRID7_SEG7,    GRID8_SEG7},\
    {0, GRID9_SEG6,    GRID7_SEG6,    GRID8_SEG6},\
    {0, GRID9_SEG5,    GRID7_SEG5,    GRID8_SEG5},\
    \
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
    {0, GRID6_SEG4,    GRID4_SEG4,    GRID5_SEG4},\
    {0, GRID6_SEG3,    GRID4_SEG3,    GRID5_SEG3},\
    {0, GRID6_SEG2,    GRID4_SEG2,    GRID5_SEG2},\
    {0, GRID6_SEG1,    GRID4_SEG1,    GRID5_SEG1},\
    \
    {1, GRID1_SEG15,   GRID3_SEG15,   GRID2_SEG15},\
    {1, GRID1_SEG14,   GRID3_SEG14,   GRID2_SEG14},\
    {1, GRID1_SEG13,   GRID3_SEG13,   GRID2_SEG13},\
    {1, GRID1_SEG12,   GRID3_SEG12,   GRID2_SEG12},\
    {1, GRID1_SEG11,   GRID3_SEG11,   GRID2_SEG11},\
    {1, GRID1_SEG10,   GRID3_SEG10,   GRID2_SEG10},\
    {1, GRID1_SEG9,    GRID3_SEG9,    GRID2_SEG9},\
    {1, GRID1_SEG8,    GRID3_SEG8,    GRID2_SEG8},\
    {1, GRID1_SEG7,    GRID3_SEG7,    GRID2_SEG7},\
    {1, GRID1_SEG6,    GRID3_SEG6,    GRID2_SEG6},\
    {1, GRID1_SEG5,    GRID3_SEG5,    GRID2_SEG5},\
    {1, GRID1_SEG4,    GRID3_SEG4,    GRID2_SEG4},\
    {1, GRID1_SEG3,    GRID3_SEG3,    GRID2_SEG3},\
    {1, GRID1_SEG2,    GRID3_SEG2,    GRID2_SEG2},\
    {0, GRID6_SEG8,    GRID4_SEG8,    GRID5_SEG8},\
    {0, GRID6_SEG7,    GRID4_SEG7,    GRID5_SEG7},\
    {0, GRID6_SEG6,    GRID4_SEG6,    GRID5_SEG6},\
    \
    {1, GRID7_SEG15,   GRID9_SEG15,   GRID8_SEG15},\
    {1, GRID7_SEG13,   GRID9_SEG13,   GRID8_SEG13},\
    {1, GRID7_SEG12,   GRID9_SEG12,   GRID8_SEG12},\
    {1, GRID7_SEG11,   GRID9_SEG11,   GRID8_SEG11},\
    {1, GRID7_SEG10,   GRID9_SEG10,   GRID8_SEG10},\
    {1, GRID7_SEG9,    GRID9_SEG9,    GRID8_SEG9},\
    {1, GRID7_SEG8,    GRID9_SEG8,    GRID8_SEG8},\
    {1, GRID7_SEG7,    GRID9_SEG7,    GRID8_SEG7},\
    {1, GRID7_SEG6,    GRID9_SEG6,    GRID8_SEG6},\
    {1, GRID7_SEG5,    GRID9_SEG5,    GRID8_SEG5},\
    {1, GRID7_SEG4,    GRID9_SEG4,    GRID8_SEG4},\
    {1, GRID7_SEG2,    GRID9_SEG2,    GRID8_SEG2},\
    {1, GRID7_SEG1,    GRID9_SEG1,    GRID8_SEG1},\
    {0, GRID3_SEG4,    GRID1_SEG4,    GRID2_SEG4},\
    {0, GRID3_SEG3,    GRID1_SEG3,    GRID2_SEG3},\
    {0, GRID3_SEG2,    GRID1_SEG2,    GRID2_SEG2},\
    {0, GRID3_SEG1,    GRID1_SEG1,    GRID2_SEG1},\
    \
    {1, GRID4_SEG15,   GRID6_SEG15,   GRID5_SEG15},\
    {1, GRID4_SEG14,   GRID6_SEG14,   GRID5_SEG14},\
    {1, GRID4_SEG13,   GRID6_SEG13,   GRID5_SEG13},\
    {1, GRID4_SEG9,    GRID6_SEG9,    GRID5_SEG9},\
    {1, GRID4_SEG6,    GRID6_SEG6,    GRID5_SEG6},\
    {1, GRID4_SEG5,    GRID6_SEG5,    GRID5_SEG5},\
    {1, GRID4_SEG4,    GRID6_SEG4,    GRID5_SEG4},\
    {1, GRID4_SEG3,    GRID6_SEG3,    GRID5_SEG3},\
    {1, GRID4_SEG2,    GRID6_SEG2,    GRID5_SEG2},\
    {1, GRID4_SEG1,    GRID6_SEG1,    GRID5_SEG1},\
    {0, GRID3_SEG7,    GRID1_SEG7,    GRID2_SEG7},\
    {0, GRID3_SEG6,    GRID1_SEG6,    GRID2_SEG6}, \
}
/* NOTE: Do NOT include any headers that depend on config.h here to avoid
 * circular dependency. XB_* / LS_* / RS_* used in KB_DEFAULT_PROFILE_2 are
 * resolved at macro expansion time via xinput_keycodes.h (included from
 * profiles.c).
 */
