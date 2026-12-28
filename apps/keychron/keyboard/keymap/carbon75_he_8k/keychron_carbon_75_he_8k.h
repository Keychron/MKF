/**
 * @file keychron_carbon_75_he_8k.h
 * @brief Configuration for Keychron Carbon 75 HE 8K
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
#define CALIB_COMPENSATION_VAL      7500

#define SW0_ZERO_TRAVEL             49000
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
#define SW1_ZERO_TRAVEL             51000
#define SW1_DEFAULT_RANGE           16000
#define SW1_MIN_VALUE               20000
#define SW1_MAX_VALUE               60000
#define SW1_REF_ZERO_VAL            51360
#define SW1_REF_FULL_VAL            34747
#define SW1_FULL_TRAVEL_UNIT        3400
#define SW1_BTM_DEAD_TRAVEL         0
#define SW1_GAME_BTN_DEAD_VAL       1300
#define SW1_NORMAL_BTN_DEAD_VAL     1300
#define SW1_POLYNOMIAL              cy101_3p4v_curve_polynomial_ciyu_005RT

/* SW2 - Wanciwang */
#define SW2_ZERO_TRAVEL             51000
#define SW2_DEFAULT_RANGE           16000
#define SW2_MIN_VALUE               20000
#define SW2_MAX_VALUE               60000
#define SW2_REF_ZERO_VAL            51345
#define SW2_REF_FULL_VAL            34798
#define SW2_FULL_TRAVEL_UNIT        3400
#define SW2_BTM_DEAD_TRAVEL         0
#define SW2_GAME_BTN_DEAD_VAL       1300
#define SW2_NORMAL_BTN_DEAD_VAL     1300
#define SW2_POLYNOMIAL              cy101_3p4v_curve_polynomial_wanciwang_005RT
/* SW3 - Yulong */
#define SW3_ZERO_TRAVEL             51000
#define SW3_DEFAULT_RANGE           12000
#define SW3_MIN_VALUE               20000
#define SW3_MAX_VALUE               60000
#define SW3_REF_ZERO_VAL            51330
#define SW3_REF_FULL_VAL            39133
#define SW3_FULL_TRAVEL_UNIT        3100
#define SW3_BTM_DEAD_TRAVEL         0
#define SW3_GAME_BTN_DEAD_VAL       1000
#define SW3_NORMAL_BTN_DEAD_VAL     1000
#define SW3_POLYNOMIAL              cy101_3p4v_curve_polynomial_yulong_005RT
#endif

/*##############################################################################
 * 1. PRODUCT INFORMATION (USB Descriptor)
 *############################################################################*/
#define KB_VENDOR_ID        0x3434
#define KB_PRODUCT_ID       0x0490
#define KB_DEVICE_VER       0x0101
#define KB_PRODUCT_NAME     "Keychron Carbon 75 HE 8K"
#define KB_PRODUCT_NAME_LEN  24     /* Character count (not including null) */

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
    '7', 0x00,                                 /* '7' */ \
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
#define KB_MATRIX_COLS              16
/* Backlight test: enter with Fn + Right(BL_CYCLE_KEY) + Home(BL_TRIG_KEY) held 3s,
 * cycle colors with Right, exit with Space / Fn+Space (BL_EXIT_KEY). */
#define BL_TRIG_KEY KC_HOME
/* OS indicator default color: red */
#define OS_INDICATOR_DEFAULT_H      0x00
#define OS_INDICATOR_DEFAULT_S      0xFF
#define OS_INDICATOR_DEFAULT_V      0xFF
/*------------------------------------------------------------------------------
 * 2.2 Encoder Configuration
 *----------------------------------------------------------------------------*/
#define KB_NUM_ENCODERS             0

#if (KB_NUM_ENCODERS > 0)
#define KB_ENCODER_ROW_INDEX        1       /* Encoder push button row */
#define KB_ENCODER_COL_INDEX        15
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
#define KB_DIP_LAYER_ENABLE
#define KB_DIP_LAYER_ACTIVE_WIN
// #define KB_DIP_3POS_FUNC_ENABLE
#define MOUSEKEY_ENABLE
#define PROFILE_COMB_KEY
// #define REPORT_RATE_COMB_KEY
/*------------------------------------------------------------------------------
 * 2.4 DIP Switch Pins
 *----------------------------------------------------------------------------*/
#define KB_DIP_SW_PINS  { \
    {IOC_PA08_FUNC_CTL_GPIO_A_08, IOC_PAD_PA08, HPM_GPIO0, GPIO_DO_GPIOA, 8},  \
    }
    // {IOC_PA09_FUNC_CTL_GPIO_A_09, IOC_PAD_PA09, HPM_GPIO0, GPIO_DO_GPIOA, 9},  \
    // {IOC_PA13_FUNC_CTL_GPIO_A_13, IOC_PAD_PA13, HPM_GPIO0, GPIO_DO_GPIOA, 13}   \

/*------------------------------------------------------------------------------
 * 2.5 LED Driver Pins (WB20144P)
 *----------------------------------------------------------------------------*/
#define KB_LED_DRIVER_COUNT     2  /* Number of LED driver chips. */
#define KB_DRIVER_CS_PINS  { \
    {IOC_PA16_FUNC_CTL_GPIO_A_16, IOC_PAD_PA16, HPM_GPIO0, GPIO_DO_GPIOA, 16}, \
    {IOC_PA17_FUNC_CTL_GPIO_A_17, IOC_PAD_PA17, HPM_GPIO0, GPIO_DO_GPIOA, 17}  \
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
#define TRAVEL_MIN_VAR_TOP       37      /* segment 1: travel 0-500    (unit 0.001 mm) */
#define TRAVEL_MIN_VAR_MID       27      /* segment 2: travel 501-2500 */
#define TRAVEL_MIN_VAR_BOTTOM    50      /* segment 3: travel 2501-3500 */
#define TRAVEL_MIN_VAR_SPLIT     500     /* boundary 1: 0.5 mm */
#define TRAVEL_MIN_VAR_SPLIT2    2500    /* boundary 2: 2.5 mm */
/* ADC Timing and Buffer Configuration */
#define KB_KEY_SCAN_FREQ                (4200U)  /* Key scan frequency in Hz. */
#define KB_ADC_SWITCH_TIME              550  /* Mux DMA trigger lead time before timer reload, in GPTMR ticks. */
#define KB_BUFFER_SIZE                  32       /* BUFFER_SIZE must be a power of 2 */

/* Adaptive EMA after the moving average. Use the absolute difference from
 * the EMA state in ADC counts. Above the medium threshold, pass through.
 * Each shift selects an EMA weight of 1 / (2^shift). */
#define KB_HALL_EMA_ENABLE              1
#define KB_HALL_EMA_SLOW_THRESHOLD      40
#define KB_HALL_EMA_MEDIUM_THRESHOLD    80
#define KB_HALL_EMA_SLOW_SHIFT          6
#define KB_HALL_EMA_MEDIUM_SHIFT        3

/* ADC0 ch2/ch6 and ADC1 ch11 show single-frame spikes up to ~1300 counts.
 * Reset the moving average only after two consecutive frames step together. */
#define KB_HALL_STEP_CONFIRM_FRAMES     2

/* Y key at 3 mm drifts ~0.05-0.15 um/s; with ~2.5 um noise this released a
 * 0.005 mm RT. 1 um/s absorbs the drift while an 8 um/s lift still releases
 * after ~5.7 um (5 * v / (v - 1)). */
#define KB_RT_PEAK_DECAY_UM_PER_S       1

/* RT keys bypass the ADC gate when the slope-estimated travel crosses the RT
 * reversal point or the tracked peak, so 0.005 mm RT is not quantized by the
 * 50-count gate (3-6 um at 2.5-3.3 mm). */
#define KB_RT_GATE_BYPASS_ENABLE        1
/* Above 2.5 mm the curve is flat: ~35 counts of ADC noise span 4-19 um, more
 * than a 0.005 mm RT, so keep the ADC gate there and bypass it only deeper. */
#define KB_RT_GATE_BYPASS_MIN_UM        2500

/* Hall temperature-drift compensation.
 *
 * Reference keys: F4, F8, Print Screen and End.  They are spread across the
 * PCB so a local hot spot is less likely to dominate.  The algorithm compares
 * each key against its own anchor and then takes the median of those changes;
 * their absolute zero values are not averaged.
 */
#define KB_TEMPERATURE_DRIFT_ENABLE
#define KB_TEMPERATURE_DRIFT_REFERENCE_KEYS       {{0, 14}, {1, 14}, {2, 14}}
#define KB_TEMPERATURE_DRIFT_REFERENCE_KEY_COUNT  3
#define KB_TEMPERATURE_DRIFT_MIN_VALID_REFERENCES 2
#define KB_TEMPERATURE_DRIFT_TRIGGER_DROP         30      /* ADC counts */
#define KB_TEMPERATURE_DRIFT_MAX_ZERO_STEP        300     /* ADC counts */
#define KB_TEMPERATURE_DRIFT_MAX_TRAVEL           1000    /* 1.000 mm */
#define KB_TEMPERATURE_DRIFT_MAX_ACTUATION        1000    /* Enable at <=1.000 mm */
#define KB_TEMPERATURE_DRIFT_STARTUP_SETTLE_MS    3000
#define KB_TEMPERATURE_DRIFT_CONFIRM_MS           2000
#define KB_TEMPERATURE_DRIFT_EVAL_INTERVAL_MS     100
#define KB_TEMPERATURE_DRIFT_REFERENCE_AGREEMENT  60      /* ADC counts */
#define KB_TEMPERATURE_DRIFT_KEY_STABLE_MS        500
#define KB_TEMPERATURE_DRIFT_KEY_STABLE_JITTER    40      /* ADC counts/100 ms */
#define KB_TEMPERATURE_DRIFT_FILTER_SHIFT         3       /* 1/8 IIR */
#define KB_TEMPERATURE_DRIFT_DEFERRED_MS          10000   /* Retry skipped keys */
// #define KB_TEMPERATURE_DRIFT_LOG_ENABLE                    /* Validation only */
#define KB_TEMPERATURE_DRIFT_LOG_INTERVAL_MS       1000

/* Space key dead zone configuration */
#define KB_SPACE_ROW_INDEX          5
#define KB_SPACE_COL_INDEX          6
#define KB_SPACE_TOP_DEATH_VAL      600     /* ADC threshold value */
/* Long key (stabilizer key) debounce configuration
 * Apply sym_eager_per_key debounce with DEBOUNCE time for long keys
 * to prevent double-press caused by stabilizer bounce,
 * while keeping DEBOUNCE_NONE zero-latency for normal keys.
 * Note: This may cause missed key presses if the user releases the key too quickly.
 */
#define KB_EXTRA_DEAD_VAL           2000
#define KB_EXTRA_DEAD_VAL_MASK  {  \
        0b0000000000000000,    \
        0b0010000000000000,    \
        0b0010000000000001,    \
        0b0001000000000001,    \
        0b0001000000000001,    \
        0b0000000001000000,    \
}
#define KB_LONG_KEY_DEBOUNCE_ENABLE
#define KB_LONG_KEY_DEBOUNCE_TIME   50     
  /* ms lockout after state change */
#define KB_LONG_KEY_DEBOUNCE_MASK  {  \
        0b0000000000000000,    \
        0b0010000000000000,    \
        0b0010000000000001,    \
        0b0001000000000001,    \
        0b0001000000000001,    \
        0b0000000001000000,    \
}
/*##############################################################################
 * 3. MATRIX CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 3.1 Analog Matrix Mask (which keys have analog capability)
 *----------------------------------------------------------------------------*/
#define KB_ANALOG_MATRIX_MASK  \
    {                          \
        0b1111111111111111,    \
        0b0111111111111111,    \
        0b0111111111111111,    \
        0b0101111111111111,    \
        0b0111111111111101,    \
        0b0111111001000111,    \
    }

/*------------------------------------------------------------------------------
 * 3.2 Matrix Index Mapping
 *----------------------------------------------------------------------------*/
#define KB_MATRIX_INDEX_VALUE  \
    {{0,  12,  24,  36,  48,  60,  72,  84,  1,  13,  25,  37,  49,  61,  73,  85,}, \
     {2,  14,  26,  38,  50,  62,  74,  86,  3,  15,  27,  39,  51,  63,  75,  xx,}, \
     {4,  16,  28,  40,  52,  64,  76,  88,  5,  17,  29,  41,  53,  65,  77,  xx,}, \
     {6,  18,  30,  42,  54,  66,  78,  90,  7,  19,  31,  43,  55,  xx,  79,  xx,}, \
     {8,  xx,  32,  44,  56,  68,  80,  92,  9,  21,  33,  45,  57,  69,  81,  xx,}, \
     {10, 22,  34,  xx,  xx,  xx,  11,  xx,  xx, 23,  35,  47,  59,  71,  83,  xx,}}

/*##############################################################################
 * 4. RGB / LED CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 4.1 LED Count and Special Key Index
 *----------------------------------------------------------------------------*/
#define KB_RGB_MATRIX_LED_COUNT     84

/* RGB Index for special keys (Profile/Report Rate display) */
#define KB_RGB_Z_INDEX              61
#define KB_RGB_X_INDEX              62
#define KB_RGB_C_INDEX              63
#define CAPS_LOCK_INDEX             46
#define RGB_WIN_LOCK_INDEX          75

/*------------------------------------------------------------------------------
 * 4.2 KEYMAP Macro (ANSI Layout)
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP(                                                                                         \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015,    \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,          \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214,          \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313,          \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413,          \
    K500, K501, K502,                   K503,             K504, K505, K506, K507, K508, K509           \
) {                                                                                                      \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, XXXX,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, XXXX,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, XXXX, K313, XXXX,}, \
   {K400, XXXX, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, XXXX,}, \
   {K500, K501, K502, XXXX, XXXX, XXXX, K503, XXXX, XXXX, K504, K505, K506, K507, K508, K509, XXXX,}, \
}

/*------------------------------------------------------------------------------
 * 4.3 LEDMAP Macro (ANSI Layout)
 *----------------------------------------------------------------------------*/
#define KB_LEDMAP(                                                                                         \
    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015,    \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114,          \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214,          \
    K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312,       K313,          \
    K400,       K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413,          \
    K500, K501, K502,                   K503,             K504, K505, K506, K507, K508, K509           \
) {                                                                                                      \
   {K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, K012, K013, K014, K015,}, \
   {K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, K112, K113, K114, NLED,}, \
   {K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, K212, K213, K214, NLED,}, \
   {K300, K301, K302, K303, K304, K305, K306, K307, K308, K309, K310, K311, K312, NLED, K313, NLED,}, \
   {K400, NLED, K401, K402, K403, K404, K405, K406, K407, K408, K409, K410, K411, K412, K413, NLED,}, \
   {K500, K501, K502, NLED, NLED, NLED, K503, NLED, NLED, K504, K505, K506, K507, K508, K509, NLED,}, \
}

/*------------------------------------------------------------------------------
 * 4.4 LED Matrix Coordinate Mapping
 *----------------------------------------------------------------------------*/
#define KB_LED_MATRIX_CO \
    0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15, \
    16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30, \
    31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45, \
    46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,       59, \
    60,       61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,  72,  73, \
    74,  75,  76,                 77,            78,  79,  80,  81,  82,  83

/*------------------------------------------------------------------------------
 * 4.5 LED Physical Positions
 *----------------------------------------------------------------------------*/
#define KB_LED_POSITIONS { \
    {3,  0}, {17,   0}, {31,   0}, {45,   0}, {59,   0}, {73,   0}, {87,   0}, {101,   0},  {115,   0}, {129,   0}, {143,   0}, {157,   0}, {171,   0}, {185,   0}, {199,   0}, {213,   0}, \
    {3, 12}, {17,  12}, {31,  12}, {45,  12}, {59,  12}, {73,  12}, {87,  12}, {101,  12},  {115,  12}, {129,  12}, {143,  12}, {157,  12}, {171,  12}, {192,  12}, {213,  12}, \
    {5, 24}, {24,  24}, {38,  24}, {52,  24}, {66,  24}, {80,  24}, {94,  24}, {108,  24},  {122,  24}, {135,  24}, {150,  24}, {164,  24}, {175,  24}, {194,  24}, {213,  24}, \
    {6, 36}, {27,  36}, {41,  36}, {55,  36}, {69,  36}, {83,  36}, {97,  36}, {111,  36},  {125,  36}, {138,  36}, {153,  36}, {167,  36},             {191,  36}, {213,  36}, \
    {10,48},            {34,  48}, {48,  48}, {62,  48}, {76,  48}, {90,  48}, {104,  48},  {118,  48}, {132,  48}, {146,  48}, {160,  48}, {179,  48}, {199,  48}, {213,  48}, \
    {4, 60}, {18,  60}, {39,  60},                                  {91,  60},                          {143,  60}, {157,  60}, {171,  60}, {185,  60}, {199,  60}, {213,  60} \
}

/*------------------------------------------------------------------------------
 * 4.6 LED Flags
 *----------------------------------------------------------------------------*/
#define KB_LED_FLAGS { \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04, \
    0x04, 0x04, 0x04, 0x04 \
}

/*------------------------------------------------------------------------------
 * 4.7 Default Per-Key LED Colors
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PER_KEY_LED { \
    DC_RED, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, \
    DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, \
    DC_YLW, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_RED,         DC_YLW, \
    DC_YLW,         DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_BLU, DC_YLW, DC_YLW, DC_YLW, \
    DC_YLW, DC_YLW, DC_YLW,                         DC_BLU,                 DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW, DC_YLW \
}

/*------------------------------------------------------------------------------
 * 4.8 Default Mixed RGB Region
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_REGION { \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     1,     1,     1,     0,     0,     0,     0,     0,     0,     0,     0,     0,            0, \
    0,            0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,     0, \
    0,     0,     0,                          0,                   0,     0,     0,     0,     0,     0 \
}

/*##############################################################################
 * 5. KEYMAP CONFIGURATION
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 5.1 Windows Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_0 \
    KEYMAP(KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_PSCR,  KC_DEL,   RGB_MOD, \
           KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_PGUP, \
           KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_PGDN, \
           KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,             KC_HOME, \
           KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_END, \
           KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                       KC_RALT,  MO(WIN_FN), KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT)

/*------------------------------------------------------------------------------
 * 5.2 Windows FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_WIN_1 \
    KEYMAP(_______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  _______,  RGB_TOG, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_WIN_LAUNCHER,  _______,  _______,  _______,            _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  GU_TOGG,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______ )

/*------------------------------------------------------------------------------
 * 5.3 Reserve Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_RESERVE_VAL \
    KEYMAP( \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______ )

/*------------------------------------------------------------------------------
 * 5.4 Mac Base Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_0 \
    KEYMAP(KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTL,  KC_LPAD,  RGB_VAD,  RGB_VAI,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,   KC_VOLU,  KC_SNAP,  KC_DEL,   RGB_MOD, \
           KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,   KC_EQL,   KC_BSPC,  KC_PGUP, \
           KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,   KC_RBRC,  KC_BSLS,  KC_PGDN, \
           KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,   KC_ENT,             KC_HOME, \
           KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,   KC_RSFT,  KC_UP,    KC_END, \
           KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                       KC_RCMMD, MO(MAC_FN), KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT)

/*------------------------------------------------------------------------------
 * 5.5 Mac FN Layer
 *----------------------------------------------------------------------------*/
#define KB_KEYMAP_MAC_1 \
    KEYMAP(_______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,  _______,  RGB_TOG, \
           _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           RGB_TOG,  RGB_MOD,  RGB_VAI,  RGB_HUI,  RGB_SAI,  RGB_SPI,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  RGB_RMOD, RGB_VAD,  RGB_HUD,  RGB_SAD,  RGB_SPD,  _______,  _______,  _______,  KC_MAC_LAUNCHER,  _______,  _______,  _______,            _______, \
           _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______, \
           _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  _______,  _______,  _______) 

/*##############################################################################
 * 6. PROFILE CONFIGURATION (XInput, etc.)
 *############################################################################*/

/*------------------------------------------------------------------------------
 * 6.1 Default Profile 0 (Regular Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_0 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.2 Default Profile 1 (Rapid Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_1 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,                0, \
        0,                0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        0,       0,       0,                                  0,                         0,       0,       0,       0,       0,       0),

/*------------------------------------------------------------------------------
 * 6.3 Default Profile 2 (XInput/Game Mode)
 *----------------------------------------------------------------------------*/
#define KB_DEFAULT_PROFILE_2 \
    KEYMAP( \
        0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0, \
        XB_VIEW, 0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_MEMU, \
        0,       0,       LS_UP,   XB_LB,   0,       0,       XB_RB,   RS_UP,   0,       0,       0,       XB_Y,    0,       0,       XB_XBOX, \
        0,       LS_LEFT, LS_DOWN, LS_RGHT, 0,       0,       RS_LEFT, RS_DOWN, RS_RGHT, 0,       XB_X,    XB_B,    0,                0, \
        XB_L3,            0,       0,       0,       0,       0,       0,       0,       0,       0,       XB_A,    XB_R3,   XB_UP,   0, \
        XB_LT,   0,       0,                                  0,                         0,       0,       XB_RT,   XB_LEFT, XB_DOWN, XB_RGHT)

/*##############################################################################
 * 7. LED DRIVER CONFIGURATION (WB20144P)
 *############################################################################*/
/*
 * Format: {driver, R, G, B}
 *   driver : cascaded chip index (0 = U2, 1 = U3)
 *   R/G/B  : flat grayscale offset per color = GRID_row * 16 + SEG_col,
 *            written with the GRIDx_SEGy helpers from wb20144p.h.
 * 84 entries to match KB_RGB_MATRIX_LED_COUNT.
 */
#define KB_WB20144P_LEDS { \
    {1, GRID7_SEG15, GRID9_SEG15, GRID8_SEG15}, \
    {1, GRID7_SEG14, GRID9_SEG14, GRID8_SEG14}, \
    {1, GRID7_SEG13, GRID9_SEG13, GRID8_SEG13}, \
    {1, GRID7_SEG12, GRID9_SEG12, GRID8_SEG12}, \
    {1, GRID7_SEG11, GRID9_SEG11, GRID8_SEG11}, \
    {1, GRID7_SEG10, GRID9_SEG10, GRID8_SEG10}, \
    {1, GRID7_SEG9,  GRID9_SEG9,  GRID8_SEG9 }, \
    {1, GRID7_SEG8,  GRID9_SEG8,  GRID8_SEG8 }, \
    {1, GRID7_SEG7,  GRID9_SEG7,  GRID8_SEG7 }, \
    {1, GRID7_SEG6,  GRID9_SEG6,  GRID8_SEG6 }, \
    {1, GRID7_SEG5,  GRID9_SEG5,  GRID8_SEG5 }, \
    {1, GRID7_SEG4,  GRID9_SEG4,  GRID8_SEG4 }, \
    {1, GRID7_SEG3,  GRID9_SEG3,  GRID8_SEG3 }, \
    {1, GRID7_SEG2,  GRID9_SEG2,  GRID8_SEG2 }, \
    {1, GRID7_SEG1,  GRID9_SEG1,  GRID8_SEG1 }, \
    {0, GRID1_SEG1,  GRID3_SEG1,  GRID2_SEG1 }, \
\
    {1, GRID1_SEG15, GRID3_SEG15, GRID2_SEG15}, \
    {1, GRID1_SEG14, GRID3_SEG14, GRID2_SEG14}, \
    {1, GRID1_SEG13, GRID3_SEG13, GRID2_SEG13}, \
    {1, GRID1_SEG12, GRID3_SEG12, GRID2_SEG12}, \
    {1, GRID1_SEG11, GRID3_SEG11, GRID2_SEG11}, \
    {1, GRID1_SEG10, GRID3_SEG10, GRID2_SEG10}, \
    {1, GRID1_SEG9,  GRID3_SEG9,  GRID2_SEG9 }, \
    {1, GRID1_SEG8,  GRID3_SEG8,  GRID2_SEG8 }, \
    {1, GRID1_SEG7,  GRID3_SEG7,  GRID2_SEG7 }, \
    {1, GRID1_SEG6,  GRID3_SEG6,  GRID2_SEG6 }, \
    {1, GRID1_SEG5,  GRID3_SEG5,  GRID2_SEG5 }, \
    {1, GRID1_SEG4,  GRID3_SEG4,  GRID2_SEG4 }, \
    {1, GRID1_SEG3,  GRID3_SEG3,  GRID2_SEG3 }, \
    {1, GRID1_SEG2,  GRID3_SEG2,  GRID2_SEG2 }, \
    {1, GRID1_SEG1,  GRID3_SEG1,  GRID2_SEG1 }, \
\
    {1, GRID4_SEG15, GRID6_SEG15, GRID5_SEG15}, \
    {1, GRID4_SEG14, GRID6_SEG14, GRID5_SEG14}, \
    {1, GRID4_SEG13, GRID6_SEG13, GRID5_SEG13}, \
    {1, GRID4_SEG12, GRID6_SEG12, GRID5_SEG12}, \
    {1, GRID4_SEG11, GRID6_SEG11, GRID5_SEG11}, \
    {1, GRID4_SEG10, GRID6_SEG10, GRID5_SEG10}, \
    {1, GRID4_SEG9,  GRID6_SEG9,  GRID5_SEG9 }, \
    {1, GRID4_SEG8,  GRID6_SEG8,  GRID5_SEG8 }, \
    {1, GRID4_SEG7,  GRID6_SEG7,  GRID5_SEG7 }, \
    {1, GRID4_SEG6,  GRID6_SEG6,  GRID5_SEG6 }, \
    {1, GRID4_SEG5,  GRID6_SEG5,  GRID5_SEG5 }, \
    {1, GRID4_SEG4,  GRID6_SEG4,  GRID5_SEG4 }, \
    {1, GRID4_SEG3,  GRID6_SEG3,  GRID5_SEG3 }, \
    {1, GRID4_SEG2,  GRID6_SEG2,  GRID5_SEG2 }, \
    {1, GRID4_SEG1,  GRID6_SEG1,  GRID5_SEG1 }, \
\
    {0, GRID1_SEG15, GRID3_SEG15, GRID2_SEG15}, \
    {0, GRID1_SEG14, GRID3_SEG14, GRID2_SEG14}, \
    {0, GRID1_SEG13, GRID3_SEG13, GRID2_SEG13}, \
    {0, GRID1_SEG12, GRID3_SEG12, GRID2_SEG12}, \
    {0, GRID1_SEG11, GRID3_SEG11, GRID2_SEG11}, \
    {0, GRID1_SEG10, GRID3_SEG10, GRID2_SEG10}, \
    {0, GRID1_SEG9,  GRID3_SEG9,  GRID2_SEG9 }, \
    {0, GRID1_SEG8,  GRID3_SEG8,  GRID2_SEG8 }, \
    {0, GRID1_SEG7,  GRID3_SEG7,  GRID2_SEG7 }, \
    {0, GRID1_SEG6,  GRID3_SEG6,  GRID2_SEG6 }, \
    {0, GRID1_SEG5,  GRID3_SEG5,  GRID2_SEG5 }, \
    {0, GRID1_SEG4,  GRID3_SEG4,  GRID2_SEG4 }, \
    {0, GRID1_SEG3,  GRID3_SEG3,  GRID2_SEG3 }, \
    {0, GRID1_SEG2,  GRID3_SEG2,  GRID2_SEG2 }, \
\
    {0, GRID7_SEG15, GRID9_SEG15, GRID8_SEG15}, \
    {0, GRID7_SEG13, GRID9_SEG13, GRID8_SEG13}, \
    {0, GRID7_SEG12, GRID9_SEG12, GRID8_SEG12}, \
    {0, GRID7_SEG11, GRID9_SEG11, GRID8_SEG11}, \
    {0, GRID7_SEG10, GRID9_SEG10, GRID8_SEG10}, \
    {0, GRID7_SEG9,  GRID9_SEG9,  GRID8_SEG9 }, \
    {0, GRID7_SEG8,  GRID9_SEG8,  GRID8_SEG8 }, \
    {0, GRID7_SEG7,  GRID9_SEG7,  GRID8_SEG7 }, \
    {0, GRID7_SEG6,  GRID9_SEG6,  GRID8_SEG6 }, \
    {0, GRID7_SEG5,  GRID9_SEG5,  GRID8_SEG5 }, \
    {0, GRID7_SEG4,  GRID9_SEG4,  GRID8_SEG4 }, \
    {0, GRID7_SEG3,  GRID9_SEG3,  GRID8_SEG3 }, \
    {0, GRID7_SEG2,  GRID9_SEG2,  GRID8_SEG2 }, \
    {0, GRID7_SEG1,  GRID9_SEG1,  GRID8_SEG1 }, \
\
    {0, GRID4_SEG15, GRID6_SEG15, GRID5_SEG15}, \
    {0, GRID4_SEG14, GRID6_SEG14, GRID5_SEG14}, \
    {0, GRID4_SEG13, GRID6_SEG13, GRID5_SEG13}, \
    {0, GRID4_SEG9,  GRID6_SEG9,  GRID5_SEG9 }, \
    {0, GRID4_SEG6,  GRID6_SEG6,  GRID5_SEG6 }, \
    {0, GRID4_SEG5,  GRID6_SEG5,  GRID5_SEG5 }, \
    {0, GRID4_SEG4,  GRID6_SEG4,  GRID5_SEG4 }, \
    {0, GRID4_SEG3,  GRID6_SEG3,  GRID5_SEG3 }, \
    {0, GRID4_SEG2,  GRID6_SEG2,  GRID5_SEG2 }, \
    {0, GRID4_SEG1,  GRID6_SEG1,  GRID5_SEG1 }  \
}

/* NOTE: Do NOT include any headers here that depend on config.h
 * (e.g., xinput_keycodes.h) to avoid circular dependency.
 * Macros like XB_VIEW, XB_MEMU used in KB_DEFAULT_PROFILE_2 will be
 * resolved when the macro is actually expanded, not when defined.
 */
