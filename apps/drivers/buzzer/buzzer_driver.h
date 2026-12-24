/*
 * Copyright (c) 2021-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BUZZER_DRIVER_H__
#define __BUZZER_DRIVER_H__

#include <stdint.h>

extern void buzzer_driver_init(void);

/*freq:0~10000000*/
extern void buzzer_driver_set_freq(uint32_t freq);

/*duty:0~100*/
extern void buzzer_driver_set_duty(uint8_t duty);

#endif