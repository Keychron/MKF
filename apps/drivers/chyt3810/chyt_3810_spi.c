#include "chyt_3810.h"
#include "util.h"
#include "tx_api.h"
#include <string.h>

#include "spi_master.h"

/* Related QMK driver: platforms/chibios/drivers/ws2812_spi.c
 * Upstream credited by QMK: https://github.com/gamazeps/ws2812b-chibios-SPIDMA/
 * Copyright (c) 2014 gamazeps. See LICENSE.gamazeps for upstream terms. */

static uint8_t txbuf[PREAMBLE_SIZE + DATA_SIZE + RESET_SIZE] = {0};
static LED_TYPE last_led_frame[CHYT3810_LED_COUNT];
static uint16_t last_led_count = 0;
bool s_init = false;
static TX_MUTEX chyt3810_tx_mutex;
static bool chyt3810_tx_mutex_ready = false;

void chyt3810_init(void)
{
    if (!chyt3810_tx_mutex_ready) {
        if (tx_mutex_create(&chyt3810_tx_mutex, "chyt3810 tx mutex", TX_INHERIT) == TX_SUCCESS) {
            chyt3810_tx_mutex_ready = true;
        }
    }
}

/*
 * As the trick here is to use the SPI to send a huge pattern of 0 and 1 to
 * the chyt3810b protocol, we use this helper function to translate bytes into
 * 0s and 1s for the LED (with the appropriate timing).
 */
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
#ifdef RGBWr
    for (int j = 0; j < 4; j++)
        tx_start[BYTES_FOR_LED * pos + BYTES_FOR_LED_BYTE * 4 + j] = get_protocol_eq(color.w, j);
#endif
}

/* When SIDE_LED_USE_RGB_MATRIX is defined, chyt3810_setleds is overridden
 * in SideLed_common.c to route side LED data through the SNLED27351 RGB matrix driver.
 * The original SPI-based implementation is disabled to avoid duplicate symbols. */
#ifndef SIDE_LED_USE_RGB_MATRIX
void chyt3810_setleds(LED_TYPE *ledarray, uint16_t leds)
{
    if ((ledarray == NULL) || (leds > CHYT3810_LED_COUNT)) {
        return;
    }

    if (!chyt3810_tx_mutex_ready) {
        chyt3810_init();
    }
    if (!chyt3810_tx_mutex_ready || (tx_mutex_get(&chyt3810_tx_mutex, TX_WAIT_FOREVER) != TX_SUCCESS)) {
        return;
    }

    if (s_init && (last_led_count == leds) && (memcmp(last_led_frame, ledarray, leds * sizeof(*ledarray)) == 0)) {
        tx_mutex_put(&chyt3810_tx_mutex);
        return;
    }

    for (uint8_t i = 0; i < leds; i++) {
        set_led_color_rgb(ledarray[i], i);
    }

    bool transfer_ok = (spi_transmit_chyt3810(txbuf, ARRAY_SIZE(txbuf)) == SPI_STATUS_SUCCESS);

    if (transfer_ok) {
        memcpy(last_led_frame, ledarray, leds * sizeof(*ledarray));
        last_led_count = leds;
        s_init = true;
    }

    tx_mutex_put(&chyt3810_tx_mutex);
}
#endif /* !SIDE_LED_USE_RGB_MATRIX */
