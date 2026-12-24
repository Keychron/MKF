/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ENCODER_DRIVER_H__
#define __ENCODER_DRIVER_H__

#include <stdint.h>
#include <stdbool.h>
#include "config.h"

#if (NUM_ENCODERS > 0)
void encoder_driver_init(void);
bool encoder_driver_get_button(uint8_t index);
bool encoder_driver_get_a(uint8_t index);
bool encoder_driver_get_b(uint8_t index);
#endif /* NUM_ENCODERS > 0 */

#endif
