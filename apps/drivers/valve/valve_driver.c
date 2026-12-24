/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "drv valve"

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "log.h"

#include "hpm_soc.h"
#include "hpm_gpio_drv.h"
#include "valve_drvier.h"

static void valve_driver_pin_init(void)
{
    HPM_IOC->PAD[IOC_PAD_PB14].FUNC_CTL = IOC_PB14_FUNC_CTL_GPIO_B_14;
}

static void valve_driver_gpio_init(void)
{
    gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOB, 14);
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB, 14, 0);
}

void valve_driver_init(void)
{
    valve_driver_pin_init();
    valve_driver_gpio_init();
}

void valve_driver_on(void)
{
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB, 14, 1);
}

void valve_driver_off(void)
{
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB, 14, 0);
}