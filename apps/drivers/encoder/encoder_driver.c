/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#define DBG_TAG "drv encoder"

#include <stdint.h>
#include <stdbool.h>

#include "log.h"
#include "hpm_soc.h"
#include "hpm_gpio_drv.h"
#include "encoder_driver.h"
#include "config.h"
#include "timer.h"

#define ENCODER_BTN_DEBOUNCE_MS  20U

#if (NUM_ENCODERS > 0)

/* Allow board headers to override the GPIO port for each encoder pin.
 * Defaults preserve previous behaviour (GPIOA) for boards that don't define them. */
#ifndef KB_ENCODER_SW_GPIO
#define KB_ENCODER_SW_GPIO  GPIO_DI_GPIOA
#endif
#ifndef KB_ENCODER_A_GPIO
#define KB_ENCODER_A_GPIO   GPIO_DI_GPIOA
#endif
#ifndef KB_ENCODER_B_GPIO
#define KB_ENCODER_B_GPIO   GPIO_DI_GPIOA
#endif

static void encoder_driver_pin_init(void)
{
    uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1) | IOC_PAD_PAD_CTL_HYS_SET(1);
    // SW key
    HPM_IOC->PAD[KB_ENCODER_SW_PAD].FUNC_CTL = KB_ENCODER_SW_FUNC;
    HPM_IOC->PAD[KB_ENCODER_SW_PAD].PAD_CTL = pad_ctl;

    pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);
    // encode A
    HPM_IOC->PAD[KB_ENCODER_A_PAD].FUNC_CTL = KB_ENCODER_A_FUNC;
    HPM_IOC->PAD[KB_ENCODER_A_PAD].PAD_CTL = pad_ctl;
    // encode B
    HPM_IOC->PAD[KB_ENCODER_B_PAD].FUNC_CTL = KB_ENCODER_B_FUNC;
    HPM_IOC->PAD[KB_ENCODER_B_PAD].PAD_CTL = pad_ctl;
}

void encoder_driver_init(void)
{
    encoder_driver_pin_init();
    gpio_set_pin_input(HPM_GPIO0, KB_ENCODER_SW_GPIO, KB_ENCODER_SW_PIN);
    gpio_set_pin_input(HPM_GPIO0, KB_ENCODER_A_GPIO, KB_ENCODER_A_PIN);
    gpio_set_pin_input(HPM_GPIO0, KB_ENCODER_B_GPIO, KB_ENCODER_B_PIN);

    LOG_I("initialize\r\n");
}

bool encoder_driver_get_button(uint8_t index)
{
    (void)index;
    static bool stable_state = true; /* The pull-up holds the input high while the switch is released. */
    static bool last_raw = true;
    static uint32_t debounce_timer = 0;
    static bool debounce_active = false;

    bool raw = gpio_read_pin(HPM_GPIO0, KB_ENCODER_SW_GPIO, KB_ENCODER_SW_PIN);

    if (raw != last_raw) {
        last_raw = raw;
        debounce_timer = timer_read32();
        debounce_active = true;
    }

    if (debounce_active) {
        uint32_t elapsed = timer_read32() - debounce_timer;
        if (elapsed >= ENCODER_BTN_DEBOUNCE_MS) {
            stable_state = raw;
            debounce_active = false;
        }
    }

    return stable_state;
}

bool encoder_driver_get_a(uint8_t index)
{
    (void)index;
    return gpio_read_pin(HPM_GPIO0, KB_ENCODER_A_GPIO, KB_ENCODER_A_PIN);
}

bool encoder_driver_get_b(uint8_t index)
{
    (void)index;
    return gpio_read_pin(HPM_GPIO0, KB_ENCODER_B_GPIO, KB_ENCODER_B_PIN);
}

#endif /* NUM_ENCODERS > 0 */
