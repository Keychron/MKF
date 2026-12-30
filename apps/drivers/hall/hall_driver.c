/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "drv hall"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_gpio_drv.h"
#include "hpm_gptmr_drv.h"
#include "hpm_dmamux_drv.h"
#include "hpm_dmav2_drv.h"
#include "hpm_trgm_drv.h"
#include "hpm_adc16_drv.h"
#include "config.h"
#include "hall_driver.h"
#include "spi_master.h"
#include "log.h"
#include "analog_matrix.h"
#include "kb_log.h"
// Enable this option to log per-key calibration values over USB.
// #define HALL_DEBUG_DUMP_ANALOG  (1)

#ifndef MIN
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#endif

#ifndef MAX
#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#endif

#ifndef BIT
#define BIT(n) (1UL << (n))
#endif

#define ENABLE_ADC_SEQUENCE (1)

#define KEY_SCAN_HDMA_CHANNEL (2)

#define KEY_SCAN_GPTMR_BASE (HPM_GPTMR1)
#define KEY_SCAN_GPTMR_CLOCK_NAME (clock_gptmr1)
#define KEY_SCAN_GPTMR_TRGM_ADC_CH (2)
#define KEY_SCAN_GPTMR_TRGM_DMA_CH (3)
#define KEY_SCAN_TRGMMUX_INPUT_SRC (HPM_TRGM0_INPUT_SRC_GPTMR1_OUT2) // HPM_TRGM0_INPUT_SRC_GPTMR0_OUT2
#define KEY_SCAN_DMA_SRC (HPM_DMA_SRC_GPTMR1_3)

#define KEY_SCAN_ADC16_PMT_TRIG_CH ADC16_CONFIG_TRG0A
#define KEY_SCAN_ADC16_PMT_IRQ_EVENT adc16_event_trig_complete

#define KEY_SCAN_GPTMR_FREQ (KEY_SCAN_FREQ * KEY_SCAN_SWITCH_CH_COUNT * KEY_SCAN_ADC_BUFF_COUNT)

#define WEIGHT_AVG    0

/* Moving-average reset on a large ADC step. Requiring more than one frame
 * keeps single-frame spikes out of the output, at that many frames of delay. */
#define HALL_STEP_RESET_THRESHOLD 500
#ifdef KB_HALL_STEP_CONFIRM_FRAMES
#define HALL_STEP_CONFIRM_FRAMES KB_HALL_STEP_CONFIRM_FRAMES
#else
#define HALL_STEP_CONFIRM_FRAMES 1
#endif
#if (HALL_STEP_CONFIRM_FRAMES < 1) || (HALL_STEP_CONFIRM_FRAMES > 4)
#error "KB_HALL_STEP_CONFIRM_FRAMES must be in range 1..4"
#endif

typedef struct {
    uint16_t buffer[BUFFER_SIZE];
    uint16_t head;
    uint16_t tail;
    uint16_t count;
} ChannelBuffer;

typedef struct {
    ChannelBuffer channels[BUFFER_IDX]; // Each ADC scan position has its own circular buffer.
} CircularBuffer;

uint16_t adc_val;
CircularBuffer buf = {0};
uint16_t avg;

/* Frame sequence counter: incremented by hall_dma_irq_handler() once per
 * completed scan frame. hall_driver_update_analog() (thread context) skips
 * work when no new frame has arrived since its last call. */
static volatile uint32_t hall_frame_seq = 0;

static const uint8_t adc_channel[KEY_SCAN_ADC16_COUNT][KEY_SCAN_ADC_ONCE_COUNT] = {
    KEY_SCAN_ADC0_CH,
    KEY_SCAN_ADC1_CH,
};

const uint8_t matrix_index_val[MATRIX_ROWS][MATRIX_COLS] = MATRIX_INDEX_VALUE;

ATTR_PLACE_AT_WITH_ALIGNMENT(".ahb_sram", ADC_SOC_DMA_ADDR_ALIGNMENT)
static uint32_t gpio_porta_set[KEY_SCAN_SWITCH_CH_COUNT] = {0};

#ifndef ENABLE_ADC_SEQUENCE
ATTR_PLACE_AT_WITH_ALIGNMENT(".ahb_sram", ADC_SOC_DMA_ADDR_ALIGNMENT)
static uint32_t pmt_buff[KEY_SCAN_ADC16_COUNT][KEY_SCAN_ADC_ONCE_COUNT];

ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(ADC_SOC_DMA_ADDR_ALIGNMENT)
static uint32_t adc_buff[KEY_SCAN_ADC_BUFF_COUNT]
                        [(KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_SWITCH_CH_COUNT) + 1]; // 15*6=90
#else
ATTR_PLACE_AT_WITH_ALIGNMENT(".ahb_sram", ADC_SOC_DMA_ADDR_ALIGNMENT)
static uint32_t seq_buff[KEY_SCAN_ADC16_COUNT][KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_ADC_ONCE_TIMES];

ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(ADC_SOC_DMA_ADDR_ALIGNMENT)
static uint32_t adc_buff[KEY_SCAN_ADC_BUFF_COUNT][(KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT *
                                                   KEY_SCAN_ADC_ONCE_TIMES * KEY_SCAN_SWITCH_CH_COUNT) +
                                                  1]; // 15*6=90
#endif

ATTR_PLACE_AT_WITH_ALIGNMENT(".ahb_sram", 8)
static dma_linked_descriptor_t descriptors[KEY_SCAN_ADC_BUFF_COUNT * KEY_SCAN_SWITCH_CH_COUNT * (1 + 1)];

static dma_channel_config_t first_dma_ch_config;

static int hall_driver_key_scan_start(void);

void bubbleSort(uint16_t arr[], int n)
{
    int i, j;
    uint16_t temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j+1]
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/**
 * @brief Look up the keyboard matrix coordinates for an ADC scan index.
 * 
 * @param[in] index ADC scan index.
 * @param[out] row Matrix row.
 * @param[out] col Matrix column.
 * If the index is absent, the last unused position is returned if one exists.
 */
__attribute__((weak)) void get_row_col_val(uint16_t index, uint8_t *row, uint8_t *col)
{
    for (uint8_t i = 0; i < MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < MATRIX_COLS; j++) {
            if (matrix_index_val[i][j] != xx) {
                if (matrix_index_val[i][j] == index) {
                    *row = i;
                    *col = j;
                    return;
                }
            } else // Keep the last unused position as a fallback if no match is found.
            {
                *row = i;
                *col = j;
            }
        }
    }
}

/* IRQ-fastpath: precomputed idx -> (row, col) lookup so the DMA IRQ does
 * not run a full matrix_index_val[][] linear search per key per scan.
 * Built once via hall_driver_build_index_lut() at init. */
#define HALL_KEY_TOTAL (KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_SWITCH_CH_COUNT)
static uint8_t hall_idx_to_row[HALL_KEY_TOTAL];
static uint8_t hall_idx_to_col[HALL_KEY_TOTAL];

#ifdef HALL_EMA_ENABLE
#if !defined(KB_HALL_EMA_SLOW_SHIFT) || (KB_HALL_EMA_SLOW_SHIFT < 0) || (KB_HALL_EMA_SLOW_SHIFT > 8) || \
    !defined(KB_HALL_EMA_MEDIUM_SHIFT) || (KB_HALL_EMA_MEDIUM_SHIFT < 0) || (KB_HALL_EMA_MEDIUM_SHIFT > 8)
#error "Hall EMA shifts must be in range 0..8"
#endif
#if !defined(KB_HALL_EMA_SLOW_THRESHOLD) || !defined(KB_HALL_EMA_MEDIUM_THRESHOLD) || \
    (KB_HALL_EMA_SLOW_THRESHOLD < 0) || (KB_HALL_EMA_MEDIUM_THRESHOLD <= KB_HALL_EMA_SLOW_THRESHOLD) || \
    (KB_HALL_EMA_MEDIUM_THRESHOLD > UINT16_MAX)
#error "Hall EMA thresholds must satisfy 0 <= slow < medium <= 65535"
#endif

#define HALL_EMA_Q8_SCALE 256

/* After initialization, EMA state is private to hall_driver_update_analog(). */
static int32_t g_hallEmaQ8[HALL_KEY_TOTAL];
static bool g_hallEmaReady[HALL_KEY_TOTAL];

/**
 * @brief Apply the adaptive Q8 EMA to one scan index after the moving average.
 * @param index ADC scan index in the range [0, HALL_KEY_TOTAL).
 * @param value Moving average in ADC counts.
 * @return Filtered ADC counts, rounded to the nearest integer.
 */
static uint16_t hall_filter_ema(uint16_t index, uint16_t value)
{
    const int32_t target = (int32_t)value * HALL_EMA_Q8_SCALE;
    if (!g_hallEmaReady[index]) {
        /* Seed from the first sample, including a valid zero reading. */
        g_hallEmaReady[index] = true;
        g_hallEmaQ8[index] = target;
        return value;
    }

    const int32_t delta = target - g_hallEmaQ8[index];
    const int32_t change = (delta < 0) ? -delta : delta;
    if (change > (int32_t)KB_HALL_EMA_MEDIUM_THRESHOLD * HALL_EMA_Q8_SCALE) {
        /* Large steps bypass smoothing and start the next update at this level. */
        g_hallEmaQ8[index] = target;
        return value;
    }

    const uint8_t shift = (change <= (int32_t)KB_HALL_EMA_SLOW_THRESHOLD * HALL_EMA_Q8_SCALE)
                              ? KB_HALL_EMA_SLOW_SHIFT : KB_HALL_EMA_MEDIUM_SHIFT;
    /* Round the magnitude before restoring direction to avoid signed shifts. */
    const int32_t step = (change + ((1 << shift) / 2)) >> shift;
    g_hallEmaQ8[index] += (delta < 0) ? -step : step;
    return (uint16_t)((g_hallEmaQ8[index] + HALL_EMA_Q8_SCALE / 2) / HALL_EMA_Q8_SCALE);
}
#endif

static void hall_driver_build_index_lut(void)
{
    uint8_t fallback_row = 0, fallback_col = 0;
    for (uint16_t k = 0; k < HALL_KEY_TOTAL; k++) {
        uint8_t r = fallback_row, c = fallback_col;
        get_row_col_val(k, &r, &c);
        hall_idx_to_row[k] = r;
        hall_idx_to_col[k] = c;
    }
}

/* Branchless median of 4 uint16_t: (sum - min - max) / 2.
 * Avoids the per-IRQ bubbleSort. */
static inline uint16_t median4_u16(uint16_t a, uint16_t b, uint16_t c, uint16_t d)
{
    uint32_t s = (uint32_t)a + b + c + d;
    uint16_t mn = a < b ? a : b;
    uint16_t mn2 = c < d ? c : d;
    uint16_t mx = a > b ? a : b;
    uint16_t mx2 = c > d ? c : d;
    if (mn2 < mn)
        mn = mn2;
    if (mx2 > mx)
        mx = mx2;
    return (uint16_t)((s - mn - mx) >> 1);
}

/* Branchless median of 3 uint16_t: sum - min - max.
 * Matches the Q16_UK original-version algorithm (bubbleSort(3) + buf_temp[1]).
 * Single-sample ADC spikes are rejected instead of being averaged in. */
static inline uint16_t median3_u16(uint16_t a, uint16_t b, uint16_t c)
{
    uint32_t s = (uint32_t)a + b + c;
    uint16_t mn = a < b ? a : b;
    if (c < mn)
        mn = c;
    uint16_t mx = a > b ? a : b;
    if (c > mx)
        mx = c;
    return (uint16_t)(s - mn - mx);
}
/* IRQ hot path: write only fields used by readAverage().
 * channel->tail is not consumed in current read path, so skip it to save cycles. */
static inline void writeDataFast(ChannelBuffer *channel, uint16_t data)
{
    uint16_t head = channel->head;

    channel->buffer[head] = data;
    channel->head = (head + 1U) & (BUFFER_SIZE - 1U);
    if (channel->count < BUFFER_SIZE) {
        channel->count++;
    }
}

static void writeData(CircularBuffer *buf, uint16_t data, uint16_t idx)
{
    if (idx >= BUFFER_IDX) {
        return;
    }
    writeDataFast(&buf->channels[idx], data);
}

#if WEIGHT_AVG
static uint16_t weighted_average(uint16_t data[], uint8_t weights[], uint16_t size)
{
    uint32_t weighted_sum = 0;
    uint32_t weight_total = 0;

    // The caller must supply two valid arrays with at least size entries each.
    if (size <= 0 || data == NULL || weights == NULL) {
        printf("输入参数有误，请检查数据和权重数组以及数组大小。\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        weighted_sum += data[i] * weights[i];
        weight_total += weights[i];
    }

    // Avoid dividing by zero when all weights are zero.
    if (weight_total == 0) {
        printf("权重总和为零，无法计算加权平均值。\n");
        return 0;
    }

    return weighted_sum / weight_total;
}
#endif

static uint16_t readAverage(CircularBuffer *buf, uint16_t idx)
{
    if (idx >= BUFFER_IDX) {
        return buf->channels[idx].buffer[0];
    }
    ChannelBuffer *channel = &buf->channels[idx];
#if WEIGHT_AVG
    const uint16_t window_size = BUFFER_SIZE;
    static uint16_t data_temp[BUFFER_SIZE];
#if (BUFFER_SIZE == 32)
    static uint8_t weight_vals[BUFFER_SIZE] = {// First 10 weights (newest samples).
                                               25, 23, 21, 19, 17, 15, 13, 11, 9, 7,
                                               // Remaining 22 weights.
                                               7, 7, 6, 6, 6, 5, 5, 5, 4, 4, 4, 3, 3, 3, 3, 2, 2, 2, 1, 1, 1, 1};
#elif (BUFFER_SIZE == 16)
    static uint8_t weight_vals[BUFFER_SIZE] = {// First five weights (60% of the total).
                                               14, 13, 12, 11, 10,
                                               // Remaining 11 weights (40% of the total).
                                               6, 5, 5, 4, 4, 3, 3, 3, 3, 2, 2};
#else
#error "weight_vals is not defined"
#endif

#else
    const uint16_t window_size = BUFFER_SIZE / 2;
#endif
    const uint16_t effective_count = (channel->count < window_size) ? channel->count : window_size;

    if (effective_count == 0) {
        return 0;
    }

    // Reset the averaging window on a large step between the newest and oldest samples.
    uint16_t head = (channel->head - 1 + BUFFER_SIZE) & (BUFFER_SIZE - 1);
    const int32_t oldest = channel->buffer[(head + 1 - effective_count) & (BUFFER_SIZE - 1)];
#if HALL_STEP_CONFIRM_FRAMES == 1
    const bool step = abs((int32_t)channel->buffer[head] - oldest) > HALL_STEP_RESET_THRESHOLD;
#else
    bool step = effective_count >= HALL_STEP_CONFIRM_FRAMES;
    /* Every confirming sample must step the same way, so a one-frame ADC spike
     * is averaged instead of replacing the whole window. */
    const bool step_up = (int32_t)channel->buffer[head] > oldest;
    for (uint16_t i = 0; step && i < HALL_STEP_CONFIRM_FRAMES; i++) {
        const int32_t d = (int32_t)channel->buffer[(head - i) & (BUFFER_SIZE - 1)] - oldest;
        step = step_up ? (d > HALL_STEP_RESET_THRESHOLD) : (d < -HALL_STEP_RESET_THRESHOLD);
    }
#endif
    if (step) {
        for (uint16_t i = 0; i < BUFFER_SIZE; i++) {
            channel->buffer[(head - i) & (BUFFER_SIZE - 1)] = channel->buffer[(head - 0) & (BUFFER_SIZE - 1)];
        }
        return channel->buffer[(head - 0) & (BUFFER_SIZE - 1)];
    }
#if WEIGHT_AVG
    for (uint16_t i = 0; i < effective_count; i++) {
        data_temp[i] = channel->buffer[(head - i) & (BUFFER_SIZE - 1)];
    }
    return weighted_average(data_temp, weight_vals, effective_count);
#else
    uint32_t sum = 0;
    for (uint16_t i = 0; i < effective_count; i++) {
        sum += channel->buffer[(head - i) & (BUFFER_SIZE - 1)];
    }
    return (uint32_t)sum / effective_count;
#endif
}

uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];

/* IRQ hot path:
 *   - decode raw ADC samples per key,
 *   - push median-of-4 (or avg-of-2) into circular buffer,
 *   - bump hall_frame_seq.
 * No readAverage(), no analog_val[][] write, no row/col lookup here.
 * The thread-context hall_driver_update_analog() consumes the frame.
 */
static void hall_dma_irq_handler(void)
{
    hpm_stat_t stat = dma_check_transfer_status(HPM_HDMA, KEY_SCAN_HDMA_CHANNEL);

    if (stat & DMA_CHANNEL_STATUS_TC) {
        const uint16_t total_keys = HALL_KEY_TOTAL;
        const uint32_t *const adc_buff0 = adc_buff[0];
#if KEY_SCAN_ADC_BUFF_COUNT >= 2
        const uint32_t *const adc_buff1 = adc_buff[1];
#endif
        uint32_t index = 0;
        for (uint16_t idx = 0; idx < total_keys; idx++, index += KEY_SCAN_ADC_ONCE_TIMES) {
            uint16_t s0 = (uint16_t)(adc_buff0[index + 0] & 0xFFFFu);
            uint16_t s1 = (uint16_t)(adc_buff0[index + 1] & 0xFFFFu);
#if KEY_SCAN_ADC_BUFF_COUNT >= 2
            uint16_t s2 = (uint16_t)(adc_buff1[index + 0] & 0xFFFFu);
            uint16_t s3 = (uint16_t)(adc_buff1[index + 1] & 0xFFFFu);
            adc_val = median4_u16(s0, s1, s2, s3);
#else
            /* Single-buffer path: match Q16_UK original algorithm.
             * 3-sample median rejects single-point ADC spikes that the
             * previous 2-sample average let through (root cause of jitter). */
#if (KEY_SCAN_ADC_ONCE_TIMES >= 3)
            uint16_t s2 = (uint16_t)(adc_buff0[index + 2] & 0xFFFFu);
            adc_val = median3_u16(s0, s1, s2);
#else
            adc_val = (uint16_t)((s0 + s1) >> 1);
#endif
#endif
            writeDataFast(&buf.channels[idx], adc_val);
        }
        hall_frame_seq++;
    } else if (stat & DMA_CHANNEL_STATUS_ERROR) {
        LOG_E("dma error!\r\n");
        // hall_driver_key_scan_start();
    } else if (stat & DMA_CHANNEL_STATUS_ABORT) {
        LOG_E("dma abort!\r\n");
        // hall_driver_key_scan_start();
    }
}

/* Set to 1 to dump analog_val[HALL_DEBUG_ROW][HALL_DEBUG_COL] for waveform plot. */

#ifdef HALL_DEBUG_DUMP_ANALOG
#define HALL_DEBUG_ROW          (5)
#define HALL_DEBUG_COL          (6)
/* Print one sample every N frames (smaller -> denser waveform, more UART load). */
#define HALL_DEBUG_DUMP_DECIM   (1)
extern calibrated_value_t calib_values[MATRIX_ROWS][MATRIX_COLS];
extern uint16_t convert_to_travel(uint8_t index, uint8_t row, uint8_t col, uint16_t value, calibrated_value_t *cal_val);
#endif

uint32_t hall_driver_frame_count(void)
{
    return hall_frame_seq;
}

/* Thread-context: refresh analog_val[][] from the latest hall samples.
 * Skips work when no new frame arrived since the previous call.
 * Safe to call freely from keyboard_task(). */
void hall_driver_update_analog(void)
{
    static uint32_t last_seq = 0;
    uint32_t seq = hall_frame_seq;
    if (seq == last_seq) {
        return;
    }
    last_seq = seq;

    for (uint16_t idx = 0; idx < HALL_KEY_TOTAL; idx++) {
        uint8_t row = hall_idx_to_row[idx];
        uint8_t col = hall_idx_to_col[idx];
        uint16_t value = readAverage(&buf, idx);
#ifdef HALL_EMA_ENABLE
        value = hall_filter_ema(idx, value);
#endif
        analog_val[row][col] = value;
    }

#if HALL_DEBUG_DUMP_ANALOG
    /* Toggle print enable on rising/falling edge of analog_val[0][0] < 40000 */
    static bool dump_print_en = false;
    static bool dump_key00_prev = false;
    {
        bool key00_active = (analog_val[0][0] < 40000U);
        if (key00_active && !dump_key00_prev) {
            dump_print_en = !dump_print_en;
        }
        dump_key00_prev = key00_active;
    }
    static uint32_t dump_cnt = 0;
    if (dump_print_en && ((++dump_cnt % HALL_DEBUG_DUMP_DECIM) == 0U)) {
        /* Use calibrated zero_travel (topmost value) instead of hardcoded SW0_REF_FULL_VAL */
        uint16_t calibrated_zero = calib_values[HALL_DEBUG_ROW][HALL_DEBUG_COL].zero_travel;
        uint16_t calibrated_full = calib_values[HALL_DEBUG_ROW][HALL_DEBUG_COL].full_travel;
        uint16_t btm_dead_adc = calibrated_zero;
        uint16_t travel_raw =
            convert_to_travel(0, HALL_DEBUG_ROW, HALL_DEBUG_COL, analog_val[HALL_DEBUG_ROW][HALL_DEBUG_COL],
                              &calib_values[HALL_DEBUG_ROW][HALL_DEBUG_COL]);
        uint16_t travel = travel_raw / TRAVEL_SCALE;
        KB_LOG("a:%u,%u,%u,%u\n", (unsigned)analog_val[HALL_DEBUG_ROW][HALL_DEBUG_COL], (unsigned)btm_dead_adc,
               (unsigned)calibrated_full, (unsigned)travel);
    }
#endif
}
/**
 * @brief Dispatch the shared HDMA interrupt to the SPI and Hall scan handlers.
 */
static void isr_hdma(void)
{
    // Service the SPI transmit channels.
    spi_dma_irq_handler();

    // Service the Hall scan channel.
    hall_dma_irq_handler();
}

SDK_DECLARE_EXT_ISR_M(IRQn_HDMA, isr_hdma)

static uint32_t hall_driver_adc_init_clock(ADC16_Type *ptr, bool clk_src_ahb)
{
    uint32_t freq = 0;

    if (ptr == HPM_ADC0) {
        if (clk_src_ahb) {
            clock_set_adc_source(clock_adc0, clk_adc_src_ahb0);
        } else {
            clock_set_adc_source(clock_adc0, clk_adc_src_ana0);
            clock_set_source_divider(clock_ana0, clk_src_pll0_clk2, 2U);
        }

        freq = clock_get_frequency(clock_adc0);
    } else if (ptr == HPM_ADC1) {
        if (clk_src_ahb) {
            clock_set_adc_source(clock_adc1, clk_adc_src_ahb0);
        } else {
            clock_set_adc_source(clock_adc1, clk_adc_src_ana1);
            clock_set_source_divider(clock_ana1, clk_src_pll0_clk2, 2U);
        }

        freq = clock_get_frequency(clock_adc1);
    }

    return freq;
}

static int hall_driver_adc_init_common_config(ADC16_Type *ptr)
{
    adc16_config_t cfg;

    /* initialize an ADC instance */
    adc16_get_default_config(&cfg);

    cfg.res = adc16_res_16_bits;
    cfg.conv_mode = adc16_conv_mode_preemption;
    cfg.adc_clk_div = adc16_clock_divider_4;
    cfg.sel_sync_ahb = (clk_adc_src_ahb0 == clock_get_source(ptr == HPM_ADC0 ? clock_adc0 : clock_adc1)) ? true : false;
    cfg.adc_ahb_en = true;

    /* adc16 initialization */
    if (adc16_init(ptr, &cfg) != status_success) {
        LOG_E("adc initialization failed!\n");
        return -1;
    }
    return 0;
}

static void hall_driver_init_gptmr_trigger_source(void)
{
    gptmr_channel_config_t config;
    uint32_t gptmr_freq;
    gptmr_channel_get_default_config(KEY_SCAN_GPTMR_BASE, &config);
    gptmr_freq = clock_get_frequency(KEY_SCAN_GPTMR_CLOCK_NAME);
    config.reload = gptmr_freq / KEY_SCAN_GPTMR_FREQ - 1;
    LOG_I("gptmr freq %dHz, reload %d\r\n", KEY_SCAN_GPTMR_FREQ, config.reload);
    config.cmp[0] = 10;
    config.cmp_initial_polarity_high = false;
    config.dma_request_event = gptmr_dma_request_disabled;

    gptmr_channel_config(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_ADC_CH, &config, false);
    gptmr_channel_reset_count(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_ADC_CH);

    /* min is 220 */
    /* KEY_SCAN_ADC_ONCE_TIMES = 3, sample_cycle = 3, max is 420 */
    /* KEY_SCAN_ADC_ONCE_TIMES = 4, sample_cycle = 3, max is 280 */
    config.cmp[0] = config.reload - ADC_SWITCH_TIME;
    config.cmp_initial_polarity_high = false;
    config.dma_request_event = gptmr_dma_request_on_cmp0;

    gptmr_channel_config(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH, &config, false);
    gptmr_channel_enable_dma_request(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH, true);
    gptmr_channel_reset_count(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH);
}

static void hall_driver_auto_start_enable(bool enable)
{
    if (enable) {
        gptmr_channel_reset_count(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_ADC_CH);
        gptmr_channel_reset_count(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH);
        gptmr_start_counter(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_ADC_CH);
        gptmr_start_counter(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH);
        gptmr_trigger_channel_software_sync(KEY_SCAN_GPTMR_BASE,
                                            GPTMR_CH_GCR_SWSYNCT_MASK(KEY_SCAN_GPTMR_TRGM_ADC_CH) |
                                                GPTMR_CH_GCR_SWSYNCT_MASK(KEY_SCAN_GPTMR_TRGM_DMA_CH));
    } else {
        gptmr_stop_counter(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_ADC_CH);
        gptmr_stop_counter(KEY_SCAN_GPTMR_BASE, KEY_SCAN_GPTMR_TRGM_DMA_CH);
    }
}

static void hall_driver_init_trigger_mux(void)
{
    /* Trigger mux initialization */
    trgm_output_t trgm_output_cfg;

    trgm_output_cfg.invert = false;
    trgm_output_cfg.type = trgm_output_same_as_input;

    trgm_output_cfg.input = KEY_SCAN_TRGMMUX_INPUT_SRC;
    // trigger adc sampling
#ifndef ENABLE_ADC_SEQUENCE
    trgm_output_config(HPM_TRGM0, TRGM_TRGOCFG_ADCX_PTRGI0A, &trgm_output_cfg);
#else
    trgm_output_config(HPM_TRGM0, TRGM_TRGOCFG_ADC0_STRGI, &trgm_output_cfg);
    trgm_output_config(HPM_TRGM0, TRGM_TRGOCFG_ADC1_STRGI, &trgm_output_cfg);
#endif
}

#ifndef ENABLE_ADC_SEQUENCE
static void hall_driver_adc_init_preemption_config(ADC16_Type *ptr)
{
    uint8_t i;
    adc16_channel_config_t ch_cfg;
    adc16_pmt_config_t pmt_cfg;

    /* get a default channel config */
    adc16_get_channel_default_config(&ch_cfg);

    /* initialize an ADC channel */
    ch_cfg.sample_cycle = 3;
    for (i = 0; i < KEY_SCAN_ADC_ONCE_COUNT; i++) {
        if (ptr == HPM_ADC0) {
            ch_cfg.ch = adc_channel[0][i];
            pmt_cfg.adc_ch[i] = adc_channel[0][i];
        } else if (ptr == HPM_ADC1) {
            ch_cfg.ch = adc_channel[1][i];
            pmt_cfg.adc_ch[i] = adc_channel[1][i];
        }
        adc16_init_channel(ptr, &ch_cfg);
        pmt_cfg.inten[i] = false;
    }

    /* Trigger target initialization */
    pmt_cfg.trig_len = KEY_SCAN_ADC_ONCE_COUNT;
    pmt_cfg.trig_ch = KEY_SCAN_ADC16_PMT_TRIG_CH;

    adc16_set_pmt_config(ptr, &pmt_cfg);
    adc16_set_pmt_queue_enable(ptr, KEY_SCAN_ADC16_PMT_TRIG_CH, true);

    /* Set DMA start address for preemption mode */
    adc16_init_pmt_dma(ptr, core_local_mem_to_sys_address(HPM_CORE0, (ptr == HPM_ADC0) ? (uint32_t)&pmt_buff[0][0]
                                                                                       : (uint32_t)&pmt_buff[1][0]));
}

#else
// sequence
static void hall_driver_adc_init_sequence_config(ADC16_Type *ptr)
{
    uint8_t i, j, index;
    adc16_seq_config_t seq_cfg;
    adc16_dma_config_t dma_cfg;
    adc16_channel_config_t ch_cfg;

    /* get a default channel config */
    adc16_get_channel_default_config(&ch_cfg);

    /* initialize an ADC channel */
    ch_cfg.sample_cycle = 3;

    for (i = 0; i < KEY_SCAN_ADC_ONCE_COUNT; i++) {
        if (ptr == HPM_ADC0) {
            ch_cfg.ch = adc_channel[0][i];
        } else if (ptr == HPM_ADC1) {
            ch_cfg.ch = adc_channel[1][i];
        }
        if (adc16_init_channel(ptr, &ch_cfg) != status_success) {
            LOG_E("adc initialization channel failed!\n");
            return;
        }
    }

    /* Set a sequence config */
    seq_cfg.seq_len = KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_ADC_ONCE_TIMES;
    seq_cfg.restart_en = false;
    seq_cfg.cont_en = true;
    seq_cfg.hw_trig_en = true;
    seq_cfg.sw_trig_en = false;

    index = 0;
    for (i = 0; i < KEY_SCAN_ADC_ONCE_COUNT; i++) {
        for (j = 0; j < KEY_SCAN_ADC_ONCE_TIMES; j++) {
            seq_cfg.queue[index].seq_int_en = false;
            if (ptr == HPM_ADC0) {
                seq_cfg.queue[index].ch = adc_channel[0][i];
            } else if (ptr == HPM_ADC1) {
                seq_cfg.queue[index].ch = adc_channel[1][i];
            }
            index++;
        }
    }

    /* Enable the single complete interrupt for the last conversion */
    // seq_cfg.queue[seq_cfg.seq_len - 1].seq_int_en = true;

    /* Initialize a sequence */
    if (adc16_set_seq_config(ptr, &seq_cfg) != status_success) {
        LOG_E("adc set seq config failed!\n");
        return;
    }

    /* Set a DMA config */
    dma_cfg.start_addr = (uint32_t *)core_local_mem_to_sys_address(
        HPM_CORE0, (ptr == HPM_ADC0) ? (uint32_t)&seq_buff[0][0] : (uint32_t)&seq_buff[1][0]);
    dma_cfg.buff_len_in_4bytes = KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_ADC_ONCE_TIMES;
    dma_cfg.stop_en = false;
    dma_cfg.stop_pos = 0;

    /* Initialize DMA for the sequence mode */
    if (adc16_init_seq_dma(ptr, &dma_cfg) != status_success) {
        LOG_E("adc init seq dma failed!\n");
        return;
    }

    /* Enable sequence complete interrupt */
    // adc16_enable_interrupts(BOARD_APP_ADC16_BASE, APP_ADC16_SEQ_IRQ_EVENT);
}
#endif

static void hall_driver_key_scan_dma_chain_config(void)
{
    uint8_t buf_index, switch_data, des_index;
    dma_channel_config_t dma_ch_config;
    static uint8_t dummy1_data = 0xff, dummy2_data = 0x00;

    dma_default_channel_config(HPM_HDMA, &dma_ch_config);
    des_index = 0;
    // swtich_data, bit->A0, A1, A2
    for (switch_data = 0; switch_data < KEY_SCAN_SWITCH_CH_COUNT; switch_data++) {
        for (buf_index = 0; buf_index < KEY_SCAN_ADC_BUFF_COUNT; buf_index++) {
            if (buf_index == (KEY_SCAN_ADC_BUFF_COUNT - 1)) {
                dma_ch_config.size_in_byte = 4;
                if (switch_data == (KEY_SCAN_SWITCH_CH_COUNT - 1)) {
                    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&gpio_porta_set[0]);
                } else {
                    dma_ch_config.src_addr =
                        core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&gpio_porta_set[switch_data + 1]);
                }
                dma_ch_config.dst_addr = (uint32_t)&HPM_GPIO0->DO[GPIO_DO_GPIOA].VALUE;
                dma_ch_config.src_width = DMA_TRANSFER_WIDTH_WORD;
                dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_WORD;
                dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
                dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
                dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
                dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
                dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
                dma_ch_config.interrupt_mask = DMA_INTERRUPT_MASK_ALL;
                dma_ch_config.handshake_opt = DMA_HANDSHAKE_OPT_ALL_TRANSIZE;
                dma_ch_config.priority = DMA_CHANNEL_PRIORITY_HIGH;
                dma_ch_config.linked_ptr =
                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&descriptors[des_index + 1]);
                dma_config_linked_descriptor(HPM_HDMA, &descriptors[des_index], KEY_SCAN_HDMA_CHANNEL, &dma_ch_config);
                if (des_index == 0) {
                    memcpy(&first_dma_ch_config, &dma_ch_config, sizeof(dma_channel_config_t));
                }
                des_index++;
            } else {
                dma_ch_config.size_in_byte = 1;
                dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&dummy1_data);
                dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&dummy2_data);
                dma_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;
                dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;
                dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
                dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
                dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
                dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
                dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
                dma_ch_config.interrupt_mask = DMA_INTERRUPT_MASK_ALL;
                dma_ch_config.handshake_opt = DMA_HANDSHAKE_OPT_ALL_TRANSIZE;
                dma_ch_config.priority = DMA_CHANNEL_PRIORITY_HIGH;
                dma_ch_config.linked_ptr =
                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&descriptors[des_index + 1]);
                dma_config_linked_descriptor(HPM_HDMA, &descriptors[des_index], KEY_SCAN_HDMA_CHANNEL, &dma_ch_config);
                if (des_index == 0) {
                    memcpy(&first_dma_ch_config, &dma_ch_config, sizeof(dma_channel_config_t));
                }
                des_index++;
            }

            // trgm copy adc buffer
#ifndef ENABLE_ADC_SEQUENCE
            dma_ch_config.size_in_byte = (KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT) * sizeof(uint32_t);
            dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&pmt_buff);
            dma_ch_config.dst_addr = core_local_mem_to_sys_address(
                HPM_CORE0,
                (uint32_t)&adc_buff[buf_index][(switch_data * KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT)]);
#else
            dma_ch_config.size_in_byte =
                (KEY_SCAN_ADC16_COUNT * KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_ADC_ONCE_TIMES) * sizeof(uint32_t);
            dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&seq_buff);
            dma_ch_config.dst_addr = core_local_mem_to_sys_address(
                HPM_CORE0, (uint32_t)&adc_buff[buf_index][(switch_data * KEY_SCAN_ADC16_COUNT *
                                                           KEY_SCAN_ADC_ONCE_COUNT * KEY_SCAN_ADC_ONCE_TIMES)]);
#endif
            dma_ch_config.src_width = DMA_TRANSFER_WIDTH_WORD;
            dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_WORD;
            dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
            dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
            dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
            dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
            dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
            dma_ch_config.interrupt_mask = DMA_INTERRUPT_MASK_ALL;
            dma_ch_config.handshake_opt = DMA_HANDSHAKE_OPT_ALL_TRANSIZE;
            dma_ch_config.priority = DMA_CHANNEL_PRIORITY_HIGH;
            if (des_index == (KEY_SCAN_ADC_BUFF_COUNT * KEY_SCAN_SWITCH_CH_COUNT * (1 + 1)) - 1) {
                dma_ch_config.interrupt_mask = DMA_INTERRUPT_MASK_HALF_TC;
                dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&descriptors[0]); // NULL;
            } else {
                dma_ch_config.linked_ptr =
                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&descriptors[des_index + 1]);
            }
            dma_config_linked_descriptor(HPM_HDMA, &descriptors[des_index], KEY_SCAN_HDMA_CHANNEL, &dma_ch_config);
            des_index++;
        }
    }
}
//uint8_t ii;
static void hall_driver_update_global_gpio(void)
{
    uint8_t switch_data, i;
    uint32_t gpio_mask[KEY_SCAN_SWITCH_BIT_COUNT] = KEY_SCAN_SWITCH_BIT_VALS;
    uint32_t current_value = HPM_GPIO0->DO[GPIO_DO_GPIOA].VALUE;
    for (switch_data = 0; switch_data < KEY_SCAN_SWITCH_CH_COUNT; switch_data++) {
        gpio_porta_set[switch_data] = current_value;
        for (i = 0; i < KEY_SCAN_SWITCH_BIT_COUNT; i++) {
            if (BIT(i) & switch_data) {
                gpio_porta_set[switch_data] |= gpio_mask[i];
            } else {
                gpio_porta_set[switch_data] &= ~gpio_mask[i];
            }
        }
    }
}

__attribute__((weak)) void key_scan_switch_gpio_init(void)
{
    //HPM_IOC->PAD[IOC_PAD_PA12].FUNC_CTL = IOC_PA12_FUNC_CTL_GPIO_A_12;
    //HPM_IOC->PAD[IOC_PAD_PA13].FUNC_CTL = IOC_PA13_FUNC_CTL_GPIO_A_13;
    //HPM_IOC->PAD[IOC_PAD_PA14].FUNC_CTL = IOC_PA14_FUNC_CTL_GPIO_A_14;

    //gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOA, 12);
    //gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOA, 13);
    //gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOA, 14);
}

__attribute__((weak)) void key_scan_switch_gpio_reset(void)
{
    //gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 12, 0);
    //gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 13, 0);
    //gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 14, 0);
}

static int hall_driver_key_scan_dma_config(void)
{
    dma_default_channel_config(HPM_HDMA, &first_dma_ch_config);

    key_scan_switch_gpio_reset();

    hall_driver_update_global_gpio();

    hall_driver_key_scan_dma_chain_config();

    first_dma_ch_config.interrupt_mask = DMA_INTERRUPT_MASK_ALL;
    // dma_reset(HPM_HDMA);

    if (status_success != dma_setup_channel(HPM_HDMA, KEY_SCAN_HDMA_CHANNEL, &first_dma_ch_config, true)) {
        LOG_E(" dma setup channel failed 0\n");
        return -1;
    }

    intc_m_enable_irq_with_priority(IRQn_HDMA, 1);
    dmamux_config(HPM_DMAMUX, DMA_SOC_CHN_TO_DMAMUX_CHN(HPM_HDMA, KEY_SCAN_HDMA_CHANNEL), KEY_SCAN_DMA_SRC, true);
    return 0;
}

static int hall_driver_key_scan_start(void)
{
    if (status_success != dma_setup_channel(HPM_HDMA, KEY_SCAN_HDMA_CHANNEL, &first_dma_ch_config, true)) {
        LOG_E(" dma setup channel failed 0\n");
        return -1;
    }
    return 0;
}

__attribute__((weak)) void hall_adc_pin_init(void)
{

    //HPM_IOC->PAD[IOC_PAD_PB15].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB14].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB13].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB12].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB11].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;

    //HPM_IOC->PAD[IOC_PAD_PB10].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB09].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB08].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB07].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    //HPM_IOC->PAD[IOC_PAD_PB06].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
}

void key_scan_switch_gpio_cfg(void)
{
    key_scan_switch_gpio_init();
    key_scan_switch_gpio_reset();
}

#include "tx_api.h"
static TX_MUTEX gpio_a_mutex;
void hall_driver_init(void)
{
    uint32_t freq;
    tx_mutex_create(&gpio_a_mutex, "gpio_a_mutex", TX_NO_INHERIT);
    hall_adc_pin_init();

    key_scan_switch_gpio_cfg();

    hall_driver_build_index_lut();

#ifdef HALL_EMA_ENABLE
    /* Re-seed each channel from its first published moving average. */
    memset(g_hallEmaReady, 0, sizeof(g_hallEmaReady));
#endif

    freq = hall_driver_adc_init_clock(HPM_ADC0, true);
    LOG_I("adc1 clock %dHz\r\n", freq);
    freq = hall_driver_adc_init_clock(HPM_ADC1, true);
    LOG_I("adc2 clock %dHz\r\n", freq);

    KBD_ASSERT_ZERO_FUNC(hall_driver_adc_init_common_config(HPM_ADC0));
    KBD_ASSERT_ZERO_FUNC(hall_driver_adc_init_common_config(HPM_ADC1));

#ifndef ENABLE_ADC_SEQUENCE
    hall_driver_adc_init_preemption_config(HPM_ADC0);
    hall_driver_adc_init_preemption_config(HPM_ADC1);
#else
    hall_driver_adc_init_sequence_config(HPM_ADC0);
    hall_driver_adc_init_sequence_config(HPM_ADC1);
#endif

    hall_driver_init_trigger_mux();

    hall_driver_init_gptmr_trigger_source();

    KBD_ASSERT_ZERO_FUNC(hall_driver_key_scan_dma_config());

    hall_driver_auto_start_enable(true);

    (void)hall_driver_key_scan_start;

    LOG_I("initialize\r\n");
}

void gpio_write_pin_extra(uint32_t port, uint8_t pin, uint8_t high)
{
    tx_mutex_get(&gpio_a_mutex, TX_WAIT_FOREVER);
    if (port != GPIO_DO_GPIOA) {
        tx_mutex_put(&gpio_a_mutex);
        return;
    }

    uint8_t switch_data, i;
    uint32_t gpio_mask[KEY_SCAN_SWITCH_BIT_COUNT] = KEY_SCAN_SWITCH_BIT_VALS;
    uint32_t current_value = HPM_GPIO0->DO[GPIO_DO_GPIOA].VALUE;
    if (high) {
        current_value |= 1 << pin;
    } else {
        current_value &= ~(1 << pin);
    }

    for (switch_data = 0; switch_data < KEY_SCAN_SWITCH_CH_COUNT; switch_data++) {
        gpio_porta_set[switch_data] = current_value;
        for (i = 0; i < KEY_SCAN_SWITCH_BIT_COUNT; i++) {
            if (BIT(i) & switch_data) {
                gpio_porta_set[switch_data] |= gpio_mask[i];
            } else {
                gpio_porta_set[switch_data] &= ~gpio_mask[i];
            }
        }
    }
    tx_mutex_put(&gpio_a_mutex);
}
