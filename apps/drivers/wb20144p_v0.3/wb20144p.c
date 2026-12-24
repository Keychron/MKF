/* Copyright 2026 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "wb20144p.h"

#ifdef WB20144P_DRIVER

#include "spi_master.h"
#include "timer.h"
#include <string.h>

/*
 * Frame format (per driver chip):
 *   Bytes  0- 7 : 8-byte header (0xAA sync + control registers)
 *   Bytes  8-151: 144 grayscale bytes [grid_row * SEG_NUM + seg_col]
 *   Byte     152: 1-byte inverted checksum
 *
 * After all driver frames: 1-byte 0x00 cascade terminator.
 *
 * Sleep mode: shutdown sends CFG_SLEEP (0xA5) with all-zero gray data,
 * then CFG_SLEEP_CASCADE_OFF (0xA1) with all-zero gray data. Normal refresh
 * uses CFG_NORMAL (0xF5). The whole cascade chain is transmitted in one
 * continuous SPI burst.
 *
 * WB20144P has no hardware CS / EN pin in this HPM design, so the SPI payload
 * is transmitted directly without spi_start()/spi_stop().
 */

#define CFG_INDEX 4
#define CFG_NORMAL 0xF5
#define CFG_SLEEP 0xA5
#define CFG_SLEEP_CASCADE_OFF 0xA1

/* Frame header. header[CFG_INDEX] is filled with CFG_* per transmission. */
static const uint8_t wb20144p_hdr[8] = {
    0xAA, 0x00, 0x04, 0xE8, 0x00, WB20144P_CURRENT_GAIN_RED, WB20144P_CURRENT_GAIN_GREEN, WB20144P_CURRENT_GAIN_BLUE,
};

#define WB20144P_PER_CHIP_LEN (8U + WB20144P_FRAME_SIZE + 1U)
#define WB20144P_TX_FRAME_LEN (WB20144P_DRIVER_COUNT * WB20144P_PER_CHIP_LEN + 1U)

#ifdef KB_WB20144P_LEDS
const wb20144p_led_t g_wb20144p_leds[WB20144P_LED_COUNT] = KB_WB20144P_LEDS;
#else
const wb20144p_led_t g_wb20144p_leds[WB20144P_LED_COUNT] = {0};
#endif

static uint8_t g_framebuffer[WB20144P_DRIVER_COUNT][WB20144P_FRAME_SIZE];
static bool g_framebuffer_dirty = false;
static bool wb_is_sleep = false;
static uint8_t hdr_seed;
static uint8_t g_tx_buf[WB20144P_TX_FRAME_LEN];

static void wb20144p_build_and_send(const uint8_t *header, uint8_t cfg_byte, bool zero_gray)
{
    uint16_t idx = 0;

    for (uint8_t d = 0; d < WB20144P_DRIVER_COUNT; d++) {
        memcpy(&g_tx_buf[idx], header, 8);
        g_tx_buf[idx + CFG_INDEX] = cfg_byte;
        idx += 8;

        if (zero_gray) {
            memset(&g_tx_buf[idx], 0, WB20144P_FRAME_SIZE);
        } else {
            memcpy(&g_tx_buf[idx], g_framebuffer[d], WB20144P_FRAME_SIZE);
        }

        uint8_t chk = hdr_seed + cfg_byte;
        for (uint16_t i = 0; i < WB20144P_FRAME_SIZE; i++) {
            chk += g_tx_buf[idx + i];
        }
        chk = (uint8_t)~chk;

        idx += WB20144P_FRAME_SIZE;
        g_tx_buf[idx++] = chk;
    }

    g_tx_buf[idx++] = 0x00;
    spi_transmit(g_tx_buf, idx);
}

void wb20144p_init_drivers(void)
{
#if defined(LED_DRIVER_SHUTDOWN_PIN)
    setPinOutput(LED_DRIVER_SHUTDOWN_PIN);
    writePin(LED_DRIVER_SHUTDOWN_PIN, LED_DRIVER_SHUTDOWN_PIN_ON_STATE);
#endif

    spi_init();

    memset(g_framebuffer, 0, sizeof(g_framebuffer));
    g_framebuffer_dirty = false;
    wb_is_sleep = false;

    hdr_seed = 0;
    for (uint16_t i = 0; i < 8; i++) {
        hdr_seed += wb20144p_hdr[i];
    }
}

void wb20144p_set_color(int index, uint8_t red, uint8_t green, uint8_t blue)
{
    if (index < 0 || index >= WB20144P_LED_COUNT)
        return;

    wb20144p_led_t led = g_wb20144p_leds[index];

    if (led.driver >= WB20144P_DRIVER_COUNT || led.r >= WB20144P_FRAME_SIZE || led.g >= WB20144P_FRAME_SIZE ||
        led.b >= WB20144P_FRAME_SIZE) {
        return;
    }

    g_framebuffer[led.driver][led.r] = red;
    g_framebuffer[led.driver][led.g] = green;
    g_framebuffer[led.driver][led.b] = blue;
    g_framebuffer_dirty = true;
}

void wb20144p_set_color_all(uint8_t red, uint8_t green, uint8_t blue)
{
    for (int i = 0; i < WB20144P_LED_COUNT; i++) {
        wb20144p_set_color(i, red, green, blue);
    }
}

void wb20144p_flush(void)
{
    if (wb_is_sleep)
        return;
    if (!g_framebuffer_dirty)
        return;

    wb20144p_build_and_send(wb20144p_hdr, CFG_NORMAL, false);
    g_framebuffer_dirty = false;
}

void wb20144p_shutdown(void)
{
    if (wb_is_sleep)
        return;

#if defined(LED_DRIVER_SHUTDOWN_PIN)
    writePin(LED_DRIVER_SHUTDOWN_PIN, !LED_DRIVER_SHUTDOWN_PIN_ON_STATE);
#else
    memset(g_framebuffer, 0, sizeof(g_framebuffer));

    wait_ms(1);
    wb20144p_build_and_send(wb20144p_hdr, CFG_SLEEP, true);

    wait_ms(1);
    wb20144p_build_and_send(wb20144p_hdr, CFG_SLEEP_CASCADE_OFF, true);

    g_framebuffer_dirty = false;
#endif
    wb_is_sleep = true;
}

void wb20144p_exit_shutdown(void)
{
#if defined(LED_DRIVER_SHUTDOWN_PIN)
    writePin(LED_DRIVER_SHUTDOWN_PIN, LED_DRIVER_SHUTDOWN_PIN_ON_STATE);
#endif
    memset(g_framebuffer, 0, sizeof(g_framebuffer));
    wb_is_sleep = false;

    wb20144p_build_and_send(wb20144p_hdr, CFG_NORMAL, true);
    g_framebuffer_dirty = false;
}

#endif /* WB20144P_DRIVER */
