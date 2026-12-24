/* Copyright 2018 James Laird-Wah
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

#include "rgb_matrix.h"

/* Each driver needs to define the struct
 *    const rgb_matrix_driver_t rgb_matrix_driver;
 * All members must be provided.
 * Keyboard custom drivers can define this in their own files, it should only
 * be here if shared between boards.
 */

#if defined(IS31FL3731) || defined(IS31FL3733_DRIVER) || defined(IS31FL3736_DRIVER) || defined(IS31FL3737_DRIVER) || \
    defined(IS31FL3741_DRIVER) || defined(IS31FLCOMMON_DRIVER) || defined(CKLED2001_DRIVER)
#include "i2c_master.h"

// TODO: Remove this at some later date
#if defined(DRIVER_ADDR_1) && defined(DRIVER_ADDR_2)
#if DRIVER_ADDR_1 == DRIVER_ADDR_2
#error \
    "Setting DRIVER_ADDR_2 == DRIVER_ADDR_1 is obsolete. If you are only using one ISSI driver, set DRIVER_COUNT to 1 and remove DRIVER_ADDR_2"
#endif
#endif

static void init(void)
{
    i2c_init();

#if defined(IS31FL3731)
    IS31FL3731_init(DRIVER_ADDR_1);
#if defined(DRIVER_ADDR_2)
    IS31FL3731_init(DRIVER_ADDR_2);
#if defined(DRIVER_ADDR_3)
    IS31FL3731_init(DRIVER_ADDR_3);
#if defined(DRIVER_ADDR_4)
    IS31FL3731_init(DRIVER_ADDR_4);
#endif
#endif
#endif

#elif defined(IS31FL3733_DRIVER)
#if !defined(DRIVER_SYNC_1)
#define DRIVER_SYNC_1 0
#endif
    IS31FL3733_init(DRIVER_ADDR_1, DRIVER_SYNC_1);
#if defined(DRIVER_ADDR_2)
#if !defined(DRIVER_SYNC_2)
#define DRIVER_SYNC_2 0
#endif
    IS31FL3733_init(DRIVER_ADDR_2, DRIVER_SYNC_2);
#if defined(DRIVER_ADDR_3)
#if !defined(DRIVER_SYNC_3)
#define DRIVER_SYNC_3 0
#endif
    IS31FL3733_init(DRIVER_ADDR_3, DRIVER_SYNC_3);
#if defined(DRIVER_ADDR_4)
#if !defined(DRIVER_SYNC_4)
#define DRIVER_SYNC_4 0
#endif
    IS31FL3733_init(DRIVER_ADDR_4, DRIVER_SYNC_4);
#endif
#endif
#endif

#elif defined(IS31FL3736_DRIVER)
    IS31FL3736_init(DRIVER_ADDR_1);
#if defined(DRIVER_ADDR_2)
    IS31FL3736_init(DRIVER_ADDR_2);
#if defined(DRIVER_ADDR_3)
    IS31FL3736_init(DRIVER_ADDR_3);
#if defined(DRIVER_ADDR_4)
    IS31FL3736_init(DRIVER_ADDR_4);
#endif
#endif
#endif

#elif defined(IS31FL3737_DRIVER)
    IS31FL3737_init(DRIVER_ADDR_1);
#if defined(DRIVER_ADDR_2)
    IS31FL3737_init(DRIVER_ADDR_2);
#if defined(DRIVER_ADDR_3)
    IS31FL3737_init(DRIVER_ADDR_3);
#if defined(DRIVER_ADDR_4)
    IS31FL3737_init(DRIVER_ADDR_4);
#endif
#endif
#endif

#elif defined(IS31FL3741_DRIVER)
    IS31FL3741_init(DRIVER_ADDR_1);
#if defined(DRIVER_ADDR_2)
    IS31FL3741_init(DRIVER_ADDR_2);
#if defined(DRIVER_ADDR_3)
    IS31FL3741_init(DRIVER_ADDR_3);
#if defined(DRIVER_ADDR_4)
    IS31FL3741_init(DRIVER_ADDR_4);
#endif
#endif
#endif

#elif defined(IS31FLCOMMON_DRIVER)
    IS31FL_common_init(DRIVER_ADDR_1, ISSI_SSR_1);
#if defined(DRIVER_ADDR_2)
    IS31FL_common_init(DRIVER_ADDR_2, ISSI_SSR_2);
#if defined(DRIVER_ADDR_3)
    IS31FL_common_init(DRIVER_ADDR_3, ISSI_SSR_3);
#if defined(DRIVER_ADDR_4)
    IS31FL_common_init(DRIVER_ADDR_4, ISSI_SSR_4);
#endif
#endif
#endif

#elif defined(CKLED2001_DRIVER)
    CKLED2001_init(DRIVER_ADDR_1);
#if defined(DRIVER_ADDR_2)
    CKLED2001_init(DRIVER_ADDR_2);
#if defined(DRIVER_ADDR_3)
    CKLED2001_init(DRIVER_ADDR_3);
#if defined(DRIVER_ADDR_4)
    CKLED2001_init(DRIVER_ADDR_4);
#endif
#endif
#endif
#endif

    for (int index = 0; index < RGB_MATRIX_LED_COUNT; index++) {
        bool enabled = true;

        // This only caches it for later
#if defined(IS31FL3731)
        IS31FL3731_set_led_control_register(index, enabled, enabled, enabled);
#elif defined(IS31FL3733_DRIVER)
        IS31FL3733_set_led_control_register(index, enabled, enabled, enabled);
#elif defined(IS31FL3736_DRIVER)
        IS31FL3736_set_led_control_register(index, enabled, enabled, enabled);
#elif defined(IS31FL3737_DRIVER)
        IS31FL3737_set_led_control_register(index, enabled, enabled, enabled);
#elif defined(IS31FL3741_DRIVER)
        IS31FL3741_set_led_control_register(index, enabled, enabled, enabled);
#elif defined(IS31FLCOMMON_DRIVER)
        IS31FL_RGB_set_scaling_buffer(index, enabled, enabled, enabled);
#elif defined(CKLED2001_DRIVER)
        CKLED2001_set_led_control_register(index, enabled, enabled, enabled);
#endif
    }

    // This actually updates the LED drivers
#if defined(IS31FL3731)
    IS31FL3731_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3731_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3731_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3731_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(IS31FL3733_DRIVER)
    IS31FL3733_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3733_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3733_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3733_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(IS31FL3736_DRIVER)
    IS31FL3736_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3736_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3736_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3736_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(IS31FL3737_DRIVER)
    IS31FL3737_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3737_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3737_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3737_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(IS31FL3741_DRIVER)
    IS31FL3741_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3741_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3741_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3741_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(IS31FLCOMMON_DRIVER)
#ifdef ISSI_MANUAL_SCALING
    IS31FL_set_manual_scaling_buffer();
#endif
    IS31FL_common_update_scaling_register(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL_common_update_scaling_register(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL_common_update_scaling_register(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL_common_update_scaling_register(DRIVER_ADDR_4, 3);
#endif
#endif
#endif

#elif defined(CKLED2001_DRIVER)
    CKLED2001_update_led_control_registers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    CKLED2001_update_led_control_registers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    CKLED2001_update_led_control_registers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    CKLED2001_update_led_control_registers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
#endif
}

#if defined(IS31FL3731)
static void flush(void)
{
    IS31FL3731_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3731_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3731_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3731_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL3731_set_color,
    .set_color_all = IS31FL3731_set_color_all,
};

#elif defined(IS31FL3733_DRIVER)
static void flush(void)
{
    IS31FL3733_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3733_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3733_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3733_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL3733_set_color,
    .set_color_all = IS31FL3733_set_color_all,
};

#elif defined(IS31FL3736_DRIVER)
static void flush(void)
{
    IS31FL3736_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3736_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3736_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3736_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL3736_set_color,
    .set_color_all = IS31FL3736_set_color_all,
};

#elif defined(IS31FL3737_DRIVER)
static void flush(void)
{
    IS31FL3737_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3737_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3737_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3737_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL3737_set_color,
    .set_color_all = IS31FL3737_set_color_all,
};

#elif defined(IS31FL3741_DRIVER)
static void flush(void)
{
    IS31FL3741_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL3741_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL3741_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL3741_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL3741_set_color,
    .set_color_all = IS31FL3741_set_color_all,
};

#elif defined(IS31FLCOMMON_DRIVER)
static void flush(void)
{
    IS31FL_common_update_pwm_register(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    IS31FL_common_update_pwm_register(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    IS31FL_common_update_pwm_register(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    IS31FL_common_update_pwm_register(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = IS31FL_RGB_set_color,
    .set_color_all = IS31FL_RGB_set_color_all,
};

#elif defined(CKLED2001_DRIVER)
static void flush(void)
{
    CKLED2001_update_pwm_buffers(DRIVER_ADDR_1, 0);
#if defined(DRIVER_ADDR_2)
    CKLED2001_update_pwm_buffers(DRIVER_ADDR_2, 1);
#if defined(DRIVER_ADDR_3)
    CKLED2001_update_pwm_buffers(DRIVER_ADDR_3, 2);
#if defined(DRIVER_ADDR_4)
    CKLED2001_update_pwm_buffers(DRIVER_ADDR_4, 3);
#endif
#endif
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = CKLED2001_set_color,
    .set_color_all = CKLED2001_set_color_all,
};
#endif

#elif defined(AW20216_DRIVER)
#include "spi_master.h"

static void init(void)
{
    spi_init();

    AW20216_init(DRIVER_1_CS, DRIVER_1_EN);
#if defined(DRIVER_2_CS)
    AW20216_init(DRIVER_2_CS, DRIVER_2_EN);
#endif
}

static void flush(void)
{
    AW20216_update_pwm_buffers(DRIVER_1_CS, 0);
#if defined(DRIVER_2_CS)
    AW20216_update_pwm_buffers(DRIVER_2_CS, 1);
#endif
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = AW20216_set_color,
    .set_color_all = AW20216_set_color_all,
};

#elif defined(SN3734_DRIVER)
#include "sn3734-spi.h"

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = sn3734_init_drivers,
    .flush = sn3734_flush,
    .set_color = sn3734_set_color,
    .set_color_all = sn3734_set_color_all,
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
    .shutdown = sn3734_shutdown,
    .exit_shutdown = sn3734_exit_shutdown,
#endif
};

#elif defined(SN3734_DRIVER)

#elif defined(WB20144P_DRIVER)
/* WB20144P has no CS / EN pin, only SPI clock & data are required. */
#include "wb20144p.h"

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = wb20144p_init_drivers,
    .flush = wb20144p_flush,
    .set_color = wb20144p_set_color,
    .set_color_all = wb20144p_set_color_all,
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
    .shutdown = wb20144p_shutdown,
    .exit_shutdown = wb20144p_exit_shutdown,
#endif
};

#elif defined(CHYT6028_DRIVER)
#include "chyt6028_spi.h"

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = chyt6028_init,
    .flush = chyt6028_flush,
    .set_color = chyt6028_setled,
    .set_color_all = chyt6028_setled_all,
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
    .shutdown = chyt6028_shutdown,
    .exit_shutdown = chyt6028_exit_shutdown,
#endif
};

#elif defined(SNLED27351_DRIVER)
#include "snled27351-spi.h"

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = snled27351_init_drivers,
    .flush = snled27351_flush,
    .set_color = snled27351_set_color,
    .set_color_all = snled27351_set_color_all,
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
    .shutdown = snled27351_shutdown,
    .exit_shutdown = snled27351_exit_shutdown,
#endif
};

#elif defined(SNLED27351_DRIVER)
#if defined(RGBLIGHT_ENABLE) && !defined(RGBLIGHT_CUSTOM_DRIVER)
#pragma message "Cannot use RGBLIGHT and RGB Matrix using SN3734_DRIVER at the same time."
#pragma message \
    "You need to use a custom driver, or re-implement the SN3734_DRIVER driver to use a different configuration."
#endif
#include "ws2812_driver.h"

// LED color buffer
LED_TYPE rgb_matrix_ws2812_array[RGB_MATRIX_LED_COUNT];

static void init(void)
{
    ws2812_driver_init();
}

static void flush(void)
{
    ws2812_driver_setleds(rgb_matrix_ws2812_array, RGB_MATRIX_LED_COUNT);
}

// Set an led in the buffer to a color
static inline void setled(int i, uint8_t r, uint8_t g, uint8_t b)
{
    rgb_matrix_ws2812_array[i].r = r;
    rgb_matrix_ws2812_array[i].g = g;
    rgb_matrix_ws2812_array[i].b = b;
#ifdef RGBW
    convert_rgb_to_rgbw(&rgb_matrix_ws2812_array[i]);
#endif
}

static void setled_all(uint8_t r, uint8_t g, uint8_t b)
{
    for (uint16_t i = 0; i < ARRAY_SIZE(rgb_matrix_ws2812_array); i++) {
        setled(i, r, g, b);
    }
}

static void power(bool enable)
{
    ws2812_driver_power(enable);
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init,
    .flush = flush,
    .set_color = setled,
    .set_color_all = setled_all,
    .power = power,
};
#endif
