/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TIMER_H__
#define __TIMER_H__

#include <stdint.h>
#include <stdbool.h>

#define TIMER_DIFF(a, b, max) ((max == UINT8_MAX) ? ((uint8_t)((a) - (b))) : ((max == UINT16_MAX) ? ((uint16_t)((a) - (b))) : ((max == UINT32_MAX) ? ((uint32_t)((a) - (b))) : ((a) >= (b) ? (a) - (b) : (max) + 1 - (b) + (a)))))
#define TIMER_DIFF_16(a, b) TIMER_DIFF(a, b, UINT16_MAX)
#define TIMER_DIFF_32(a, b) TIMER_DIFF(a, b, UINT32_MAX)

void timer_init(void);
void timer_clear(void);
uint16_t timer_read(void);
uint32_t timer_read32(void);
uint16_t timer_elapsed(uint16_t last);
uint32_t timer_elapsed32(uint32_t last);
void wait_ms(uint16_t ms);

static inline bool timer_expired32(uint32_t current, uint32_t future)
{
    return (int32_t)(current - future) >= 0;
}

#define sync_timer_init()
#define sync_timer_clear()
#define sync_timer_update(t)
#define sync_timer_read() timer_read()
#define sync_timer_read32() timer_read32()
#define sync_timer_elapsed(t) timer_elapsed(t)
#define sync_timer_elapsed32(t) timer_elapsed32(t)

#endif
