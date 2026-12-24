#pragma once

#define XXXX 0x0000
#define NLED 255
#define NCFG 255

/*------------------------------------------------------------------------------
 * Switch configuration
 *----------------------------------------------------------------------------*/
#define KB_TRAVEL_UNIT_005
#define KB_WIN_ONLY

#define SWITCHS_ID_NUM              1
#define SUPPORT_SWITCHS             0b1000000000000000000000000000000
#define DEFAULT_SWITCH_ID           1
#define CALIB_COMPENSATION_VAL      7000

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

/*------------------------------------------------------------------------------
 * Product information
 *----------------------------------------------------------------------------*/
#define KB_VENDOR_ID                0x3434
#define KB_PRODUCT_ID               0x045B
#define KB_DEVICE_VER               0x0102
#define KB_PRODUCT_NAME             "Keychron eX67 HE 8K"
#define KB_PRODUCT_NAME_LEN         19

#define KB_USB_PRODUCT_STRING_DESCRIPTOR \
    0x28, \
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
    'e', 0x00, \
    'X', 0x00, \
    '6', 0x00, \
    '7', 0x00, \
    ' ', 0x00, \
    'H', 0x00, \
    'E', 0x00, \
    ' ', 0x00, \
    '8', 0x00, \
    'K', 0x00

/*------------------------------------------------------------------------------
 * Hardware configuration
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_ROWS              5
#define KB_MATRIX_COLS              16

#define KB_NUM_ENCODERS             1
#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        0
#define KB_ENCODER_COL_INDEX        14
#define KB_ENCODER_RESOLUTIONS      { 4 }
#define KB_ENCODER_ADDR             (1 << KB_ENCODER_COL_INDEX)

#define KB_ENCODER_SW_PAD           IOC_PAD_PA20
#define KB_ENCODER_SW_FUNC          IOC_PA20_FUNC_CTL_GPIO_A_20
#define KB_ENCODER_SW_PIN           20
#define KB_ENCODER_A_PAD            IOC_PAD_PA22
#define KB_ENCODER_A_FUNC           IOC_PA22_FUNC_CTL_GPIO_A_22
#define KB_ENCODER_A_PIN            22
#define KB_ENCODER_B_PAD            IOC_PAD_PA21
#define KB_ENCODER_B_FUNC           IOC_PA21_FUNC_CTL_GPIO_A_21
#define KB_ENCODER_B_PIN            21
#endif

#define KB_LINEAR_FILTER_KALMAN
#define KB_AUDIO_PWM_DRIVER
#define KB_SN3734_DRIVER

#define KB_DIP_LAYER_ENABLE
#define KB_DIP_3POS_FUNC_ENABLE
#define PROFILE_COMB_KEY
#define REPORT_RATE_COMB_KEY

/* 5-row layout combo key matrix positions (override 6-row defaults) */
/* Profile combo: FN + P + Z/X/C */
#define PROF_TRIG_KEY_ROW   1       /* P key: row1, col10 */
#define PROF_TRIG_KEY_COL   10
#define PROF_1_KEY_ROW      3       /* Z key: row3, col2 */
#define PROF_1_KEY_COL      2
#define PROF_2_KEY_ROW      3       /* X key: row3, col3 */
#define PROF_2_KEY_COL      3
#define PROF_3_KEY_ROW      3       /* C key: row3, col4 */
#define PROF_3_KEY_COL      4
/* Report rate combo: FN + K + Z/X/C */
#define RATE_TRIG_KEY_ROW   2       /* K key: row2, col8 */
#define RATE_TRIG_KEY_COL   8
#define RATE_1_KEY_ROW      3       /* Z key: row3, col2 */
#define RATE_1_KEY_COL      2
#define RATE_2_KEY_ROW      3       /* X key: row3, col3 */
#define RATE_2_KEY_COL      3
#define RATE_3_KEY_ROW      3       /* C key: row3, col4 */
#define RATE_3_KEY_COL      4
/* Factory reset combo: FN + J + Z */
#define J_KEY_ROW   2              /* J key: row2, col7 */
#define J_KEY_COL   7
#define Z_KEY_ROW   3              /* Z key: row3, col2 */
#define Z_KEY_COL   2

#define KB_DIP_SW_PINS { \
    {IOC_PY01_FUNC_CTL_GPIO_Y_01, IOC_PAD_PY01, HPM_GPIO0, GPIO_DO_GPIOY, 1}, \
    {IOC_PY03_FUNC_CTL_GPIO_Y_03, IOC_PAD_PY03, HPM_GPIO0, GPIO_DO_GPIOY, 3}, \
    {IOC_PY02_FUNC_CTL_GPIO_Y_02, IOC_PAD_PY02, HPM_GPIO0, GPIO_DO_GPIOY, 2}  \
}
/* PY pins need PIOC set to SOC_GPIO mode for normal GPIO access */
#define KB_DIP_SW_PY_PIOC_INIT() do { \
    HPM_PIOC->PAD[IOC_PAD_PY01].FUNC_CTL = PIOC_PY01_FUNC_CTL_SOC_GPIO_Y_01; \
    HPM_PIOC->PAD[IOC_PAD_PY02].FUNC_CTL = PIOC_PY02_FUNC_CTL_SOC_GPIO_Y_02; \
    HPM_PIOC->PAD[IOC_PAD_PY03].FUNC_CTL = PIOC_PY03_FUNC_CTL_SOC_GPIO_Y_03; \
} while(0)

#define KB_LED_DRIVER_COUNT         1
#define KB_DRIVER_CS_PINS { \
    {IOC_PA30_FUNC_CTL_GPIO_A_30, IOC_PAD_PA30, HPM_GPIO0, GPIO_DO_GPIOA, 30} \
}
#define KB_DRIVER_EN_PINS {IOC_PA28_FUNC_CTL_GPIO_A_28, IOC_PAD_PA28, HPM_GPIO0, GPIO_DO_GPIOA, 28}

#define KB_KEY_SCAN_SWITCH_GPIO_PINS { \
    {IOC_PA11_FUNC_CTL_GPIO_A_11, IOC_PAD_PA11, HPM_GPIO0, GPIO_DO_GPIOA, 11}, \
    {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9},  \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8}   \
}
#define KB_KEY_SCAN_SWITCH_GPIO_COUNT   3

#define KB_HALL_ADC_PINS { \
    IOC_PAD_PB15, IOC_PAD_PB14, IOC_PAD_PB13, IOC_PAD_PB12, IOC_PAD_PB11, IOC_PAD_PB10, \
    IOC_PAD_PB09, IOC_PAD_PB08, IOC_PAD_PB07, IOC_PAD_PB06, IOC_PAD_PB05, IOC_PAD_PB04  \
}
#define KB_HALL_ADC_PIN_COUNT           12

#define KB_KEY_SCAN_SWITCH_CH_COUNT     8
#define KB_KEY_SCAN_ADC_BUFF_COUNT      2
#define KB_KEY_SCAN_ADC_ONCE_TIMES      2
#define KB_KEY_SCAN_ADC_ONCE_COUNT      5
#define KB_KEY_SCAN_ADC16_COUNT         2
#define KB_KEY_SCAN_ADC0_CH             {7, 6, 5, 4, 3}
#define KB_KEY_SCAN_ADC1_CH             {2, 1, 11, 10, 9}
#define KB_KEY_SCAN_SWITCH_BIT_COUNT    3
#define KB_KEY_SCAN_SWITCH_BIT_VALS     {0x800U, 0x200U, 0x100U}

#define KB_KEY_SCAN_FREQ                (6000U)
#define KB_ADC_SWITCH_TIME              500
#define KB_BUFFER_SIZE                  32
/* Long key (stabilizer key) debounce configuration
 * Apply sym_eager_per_key debounce with DEBOUNCE time for long keys
 * to prevent double-press caused by stabilizer bounce,
 * while keeping DEBOUNCE_NONE zero-latency for normal keys.
 */
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   50       /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b0010000000000000, \
        0b0000000000000000, \
        0b0000000000000000, \
        0b0000000000000000, \
        0b0000000001000000, \
}


#define KB_SPACE_ROW_INDEX              4
#define KB_SPACE_COL_INDEX              6
#define KB_SPACE_TOP_DEATH_VAL          500

#define KB_SIDE_LED_VDD_EN              0

// #define DYNAMIC_DEBOUNCE_ENABLE

/*------------------------------------------------------------------------------
 * Matrix configuration
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK \
    {                       \
        0b0011111111111111, \
        0b0111111111111111, \
        0b0101111111111111, \
        0b0011111111111101, \
        0b0111111001000111, \
    }

#define KB_MATRIX_INDEX_VALUE \
    {{0,   10,  20,  30,  40,  50,  60,  70,  1,   11,  21,  31,  41,  51,  255, 255}, \
     {2,   12,  22,  32,  42,  52,  62,  72,  3,   13,  23,  33,  43,  53,  63,  255}, \
     {4,   14,  24,  34,  44,  54,  64,  74,  5,   15,  25,  35,  45,  255, 65,  255}, \
     {6,   255, 26,  36,  46,  56,  66,  76,  7,   17,  27,  37,  47,  57,  255, 255}, \
     {8,   18,  28,  255, 255, 255, 68,  255, 255, 9,   19,  29,  39,  49,  69,  255}}

/*------------------------------------------------------------------------------
 * RGB / LED configuration
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     66
#define KB_RGB_Z_INDEX              44
#define KB_RGB_X_INDEX              45
#define KB_RGB_C_INDEX              46
#define CAPS_LOCK_INDEX             29
#define KB_RGB_WIN_LOCK_INDEX       57

#define KB_KEYMAP(                                                                                  \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014,   \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212,       K213,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,         \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409    \
) {                                                                                                 \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, XXXX}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, XXXX}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, XXXX, K213, XXXX}, \
   {K300, XXXX, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, XXXX}, \
   {K400, K401, K402, XXXX, XXXX, XXXX, K403, XXXX, XXXX, K404, K405, K406, K407, K408, K409, XXXX}, \
}

#define KB_LEDMAP(                                                                                  \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013,         \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,   \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211,       K212, K213,   \
    K300,       K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,         \
    K400, K401, K402,                   K403,             K404, K405, K406, K407, K408, K409    \
) {                                                                                                 \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, NLED, NLED}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, NLED}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, NLED, K212, K213, NLED}, \
   {K300, NLED, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, NLED}, \
   {K400, K401, K402, NLED, NLED, NLED, K403, NLED, NLED, K404, K405, K406, K407, K408, K409, NLED}, \
}

#define KB_LED_MATRIX_CO \
     0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13, \
    14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28, \
    29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,       41,  42, \
    43,       44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55, \
    56,  57,  58,                 59,            60,  61,  62,  63,  64,  65

#define KB_LED_POSITIONS { \
    {0,  0}, {12,   0}, {27,   0}, {42,   0}, {57,   0}, {72,   0}, {87,   0}, {102,   0}, {117,   0}, {132,   0}, {147,   0}, {162,   0}, {177,   0}, {201,   0}, \
    {4, 16}, {19,  16}, {34,  16}, {49,  16}, {64,  16}, {79,  16}, {94,  16}, {109,  16}, {124,  16}, {139,  16}, {154,  16}, {169,  16}, {184,  16}, {201,  16}, {224,  16}, \
    {6, 32}, {20,  32}, {35,  32}, {50,  32}, {65,  32}, {80,  32}, {95,  32}, {110,  32}, {125,  32}, {140,  32}, {155,  32}, {170,  32},             {201,  32}, {224,  32}, \
    {7, 48},            {27,  48}, {42,  48}, {57,  48}, {72,  48}, {87,  48}, {102,  48}, {117,  48}, {132,  48}, {147,  48}, {162,  48}, {184,  48}, {209,  48}, \
    {2, 64}, {16,  64}, {29,  64},                                  {93,  64},             {147,  64}, {162,  64}, {177,  64}, {194,  64}, {209,  64}, {224,  64} \
}

#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,       0x04, 0x04, \
    0x04,       0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04,                   0x04,             0x04, 0x04, 0x04, 0x04, 0x04, 0x04 \
}

#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED,         DC_YLW, \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                  DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW \
}

#define KB_DEFAULT_REGION { \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,            0,     0, \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,                          0,                   0,     0,     0,     0,     0,     0 \
}

/*------------------------------------------------------------------------------
 * Keymap configuration
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP( \
        KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,      KC_MINS,  KC_EQL,   KC_BSPC,  KC_MUTE, \
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,      KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_DEL,  \
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,   KC_QUOT,  KC_ENT,             KC_HOME, \
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,    KC_SLSH,            KC_RSFT,  KC_UP,   \
        KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                       KC_RALT,  MO(WIN_FN),KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT)

#define KB_KEYMAP_WIN_1 \
    KEYMAP( \
        KC_GRV,   KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  RGB_TOG, \
        RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            KC_END,  \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______, \
        _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______)

#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______, \
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______, \
        _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______)

/*------------------------------------------------------------------------------
 * Default profiles
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,    0, \
        0,    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0,          0,       0, 0, 0, 0, 0, 0),

#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,    0, \
        0,    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
        0, 0, 0,          0,       0, 0, 0, 0, 0, 0),

#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       XB_MEMU, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                XB_XBOX, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,             XB_R3,   XB_UP, \
        XB_LT,   0,       0,                                  0,                         0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT)

/*------------------------------------------------------------------------------
 * SN3734 LED mapping
 *----------------------------------------------------------------------------*/
#define KB_SN3734_LEDS { \
    {0, CS3_SW1,  CS1_SW1,  CS2_SW1 }, \
    {0, CS3_SW2,  CS1_SW2,  CS2_SW2 }, \
    {0, CS3_SW3,  CS1_SW3,  CS2_SW3 }, \
    {0, CS3_SW4,  CS1_SW4,  CS2_SW4 }, \
    {0, CS3_SW5,  CS1_SW5,  CS2_SW5 }, \
    {0, CS3_SW6,  CS1_SW6,  CS2_SW6 }, \
    {0, CS3_SW7,  CS1_SW7,  CS2_SW7 }, \
    {0, CS3_SW8,  CS1_SW8,  CS2_SW8 }, \
    {0, CS3_SW9,  CS1_SW9,  CS2_SW9 }, \
    {0, CS3_SW10, CS1_SW10, CS2_SW10}, \
    {0, CS3_SW11, CS1_SW11, CS2_SW11}, \
    {0, CS3_SW12, CS1_SW12, CS2_SW12}, \
    {0, CS18_SW2, CS16_SW2, CS17_SW2}, \
    {0, CS18_SW3, CS16_SW3, CS17_SW3}, \
    {0, CS6_SW1,  CS4_SW1,  CS5_SW1 }, \
    {0, CS6_SW2,  CS4_SW2,  CS5_SW2 }, \
    {0, CS6_SW3,  CS4_SW3,  CS5_SW3 }, \
    {0, CS6_SW4,  CS4_SW4,  CS5_SW4 }, \
    {0, CS6_SW5,  CS4_SW5,  CS5_SW5 }, \
    {0, CS6_SW6,  CS4_SW6,  CS5_SW6 }, \
    {0, CS6_SW7,  CS4_SW7,  CS5_SW7 }, \
    {0, CS6_SW8,  CS4_SW8,  CS5_SW8 }, \
    {0, CS6_SW9,  CS4_SW9,  CS5_SW9 }, \
    {0, CS6_SW10, CS4_SW10, CS5_SW10}, \
    {0, CS6_SW11, CS4_SW11, CS5_SW11}, \
    {0, CS6_SW12, CS4_SW12, CS5_SW12}, \
    {0, CS18_SW5, CS16_SW5, CS17_SW5}, \
    {0, CS18_SW6, CS16_SW6, CS17_SW6}, \
    {0, CS18_SW7, CS16_SW7, CS17_SW7}, \
    {0, CS9_SW1,  CS7_SW1,  CS8_SW1 }, \
    {0, CS9_SW2,  CS7_SW2,  CS8_SW2 }, \
    {0, CS9_SW3,  CS7_SW3,  CS8_SW3 }, \
    {0, CS9_SW4,  CS7_SW4,  CS8_SW4 }, \
    {0, CS9_SW5,  CS7_SW5,  CS8_SW5 }, \
    {0, CS9_SW6,  CS7_SW6,  CS8_SW6 }, \
    {0, CS9_SW7,  CS7_SW7,  CS8_SW7 }, \
    {0, CS9_SW8,  CS7_SW8,  CS8_SW8 }, \
    {0, CS9_SW9,  CS7_SW9,  CS8_SW9 }, \
    {0, CS9_SW10, CS7_SW10, CS8_SW10}, \
    {0, CS9_SW11, CS7_SW11, CS8_SW11}, \
    {0, CS9_SW12, CS7_SW12, CS8_SW12}, \
    {0, CS18_SW8, CS16_SW8, CS17_SW8}, \
    {0, CS18_SW9, CS16_SW9, CS17_SW9}, \
    {0, CS15_SW1, CS13_SW1, CS14_SW1}, \
    {0, CS15_SW3, CS13_SW3, CS14_SW3}, \
    {0, CS15_SW4, CS13_SW4, CS14_SW4}, \
    {0, CS15_SW5, CS13_SW5, CS14_SW5}, \
    {0, CS15_SW6, CS13_SW6, CS14_SW6}, \
    {0, CS15_SW7, CS13_SW7, CS14_SW7}, \
    {0, CS15_SW8, CS13_SW8, CS14_SW8}, \
    {0, CS15_SW9, CS13_SW9, CS14_SW9}, \
    {0, CS15_SW10,CS13_SW10,CS14_SW10}, \
    {0, CS15_SW11,CS13_SW11,CS14_SW11}, \
    {0, CS15_SW12,CS13_SW12,CS14_SW12}, \
    {0, CS18_SW10,CS16_SW10,CS17_SW10}, \
    {0, CS18_SW11,CS16_SW11,CS17_SW11}, \
    {0, CS12_SW1, CS10_SW1, CS11_SW1 }, \
    {0, CS12_SW2, CS10_SW2, CS11_SW2 }, \
    {0, CS12_SW3, CS10_SW3, CS11_SW3 }, \
    {0, CS12_SW7, CS10_SW7, CS11_SW7 }, \
    {0, CS12_SW10,CS10_SW10,CS11_SW10}, \
    {0, CS12_SW11,CS10_SW11,CS11_SW11}, \
    {0, CS12_SW12,CS10_SW12,CS11_SW12}, \
    {0, CS12_SW6, CS10_SW6, CS11_SW6 }, \
    {0, CS12_SW8, CS10_SW8, CS11_SW8 }, \
    {0, CS12_SW9, CS10_SW9, CS11_SW9 } \
}
