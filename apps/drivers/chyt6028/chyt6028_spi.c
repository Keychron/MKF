/* SPI encoding adapted from QMK's platforms/chibios/drivers/ws2812_spi.c
 * for CHYT6028. QMK credits https://github.com/gamazeps/ws2812b-chibios-SPIDMA/
 * Copyright (c) 2014 gamazeps. See ../chyt3810/LICENSE.gamazeps for the MIT license.
 */

#include "chyt6028_spi.h"
#include "spi_master.h"
#include "hall_driver.h"
#include "util.h"
#include "stdint.h"

void led_vdd_control(uint8_t state);
static void CHYT6028_init(void);

static uint8_t txbuf[PREAMBLE_SIZE + DATA_SIZE + RESET_SIZE] = {0};

static uint8_t get_protocol_eq(uint8_t data, int pos)
{
    uint8_t eq = 0;
    if (data & (1 << (2 * (3 - pos))))
        eq = 0b1110;
    else
        eq = 0b1000;
    if (data & (2 << (2 * (3 - pos))))
        eq += 0b11100000;
    else
        eq += 0b10000000;
    return eq;
}

static void set_led_color_rgb(LED_TYPE color, int pos)
{
    uint8_t *tx_start = &txbuf[PREAMBLE_SIZE];

#if (WS2812_BYTE_ORDER == WS2812_BYTE_ORDER_GRB)
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + j] = get_protocol_eq(color.g, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE + j] = get_protocol_eq(color.r, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE * 2 + j] = get_protocol_eq(color.b, j);
#elif (WS2812_BYTE_ORDER == WS2812_BYTE_ORDER_RGB)
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + j] = get_protocol_eq(color.r, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE + j] = get_protocol_eq(color.g, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE * 2 + j] = get_protocol_eq(color.b, j);
#elif (WS2812_BYTE_ORDER == WS2812_BYTE_ORDER_BGR)
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + j] = get_protocol_eq(color.b, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE + j] = get_protocol_eq(color.g, j);
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE * 2 + j] = get_protocol_eq(color.r, j);
#endif
#ifdef RGBW
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE * 3 + j] = get_protocol_eq(color.w, j);
#endif
}

void CHYT6028_setleds(LED_TYPE *ledarray, uint16_t leds)
{
    static bool s_init = false;
    if (!s_init) {
        CHYT6028_init();
        s_init = true;
    }

#ifdef CHYT6028_SNAKE_REMAP
    for (uint8_t i = 0, k = 0; i < leds; i++) {
        if ((i > 13) && (i < 28))
            k = 27 - (i - 14);
        else if ((i > 40) && (i < 53))
            k = 52 - (i - 41);
        else
            k = i;
        set_led_color_rgb(ledarray[i], k);
    }
#else
    for (uint8_t i = 0; i < leds; i++) {
        set_led_color_rgb(ledarray[i], i);
    }
#endif

    spi_transmit_chyt6028(txbuf, ARRAY_SIZE(txbuf));
}

static void CHYT6028_init(void)
{
}

#include "hpm_clock_drv.h"
bool chyt6028_dirty = false;
LED_TYPE rgb_matrix_chyt6028_array[RGB_MATRIX_LED_COUNT];

void chyt6028_init(void)
{
    spi_init();
    clock_cpu_delay_us(20);
    led_vdd_control(1);
    chyt6028_dirty = false;
}

void chyt6028_flush(void)
{
    if (chyt6028_dirty) {
        CHYT6028_setleds(rgb_matrix_chyt6028_array, RGB_MATRIX_LED_COUNT);
        chyt6028_dirty = false;
    }
}

void chyt6028_setled(int i, uint8_t r, uint8_t g, uint8_t b)
{
    /* Apply hardware-level brightness limit unconditionally */
    r = (uint8_t)(((uint16_t)r * CHYT6028_BRIGHTNESS_LIMIT) >> 8);
    g = (uint8_t)(((uint16_t)g * CHYT6028_BRIGHTNESS_LIMIT) >> 8);
    b = (uint8_t)(((uint16_t)b * CHYT6028_BRIGHTNESS_LIMIT) >> 8);

    if (rgb_matrix_chyt6028_array[i].r == r && rgb_matrix_chyt6028_array[i].g == g &&
        rgb_matrix_chyt6028_array[i].b == b) {
        return;
    }

    chyt6028_dirty = true;
    rgb_matrix_chyt6028_array[i].r = r;
    rgb_matrix_chyt6028_array[i].g = g;
    rgb_matrix_chyt6028_array[i].b = b;
#ifdef RGBW
    convert_rgb_to_rgbw(&rgb_matrix_chyt6028_array[i]);
#endif
}

void chyt6028_setled_all(uint8_t r, uint8_t g, uint8_t b)
{
    for (uint16_t i = 0; i < ARRAY_SIZE(rgb_matrix_chyt6028_array); i++) {
        chyt6028_setled(i, r, g, b);
    }
}

void chyt6028_shutdown(void)
{
    led_vdd_control(0);
}

void chyt6028_exit_shutdown(void)
{
    led_vdd_control(1);
    chyt6028_dirty = true;
}
