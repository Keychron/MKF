/*
 * Copyright (c) 2021-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __WS2812_DRIVER_H__
#define __WS2812_DRIVER_H__

#include <stdint.h>
#include <stdbool.h>
#include "color.h"

extern void ws2812_driver_init(void);
extern void ws2812_driver_power(bool enable);
extern void ws2812_driver_setleds(RGB *rgb_array, uint32_t count);

#endif