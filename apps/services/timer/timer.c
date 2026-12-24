/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "timer"

#include "main.h"
#include "log.h"
#include "timer.h"
#include "hpm_mchtmr_drv.h"

static uint32_t ticks_offset = 0;
static uint32_t last_ticks = 0;
static uint32_t ms_offset = 0;
static uint32_t mchtmr_freq = 200000000;
static TX_MUTEX timer_mutex;

#define TIME_I2MS(interval)                               \
    (uint32_t)((((uint64_t)(interval) * (uint64_t)1000) + \
                (uint64_t)mchtmr_freq - (uint64_t)1) /    \
               (uint64_t)mchtmr_freq)

// The highest multiple of mchtmr_freq that fits into uint32_t.  This number of ticks will necessarily
// correspond to some integer number of seconds.
#define OVERFLOW_ADJUST_TICKS ((uint32_t)((UINT32_MAX / mchtmr_freq) * mchtmr_freq))

// The time in milliseconds which corresponds to OVERFLOW_ADJUST_TICKS ticks (this is a precise conversion, because
// OVERFLOW_ADJUST_TICKS corresponds to an integer number of seconds).
#define OVERFLOW_ADJUST_MS (TIME_I2MS(OVERFLOW_ADJUST_TICKS))

void timer_init(void)
{
    ticks_offset = 0;
    last_ticks = 0;
    ms_offset = 0;
    mchtmr_freq = clock_get_frequency(clock_mchtmr0);

    // Create mutex for timer synchronization
    tx_mutex_create(&timer_mutex, "timer_mutex", TX_NO_INHERIT);

    LOG_I("timer clock %dHz\r\n", mchtmr_freq);
    timer_clear();
}

void timer_clear(void)
{
    tx_mutex_get(&timer_mutex, TX_WAIT_FOREVER);
    ticks_offset = mchtmr_get_count(HPM_MCHTMR);
    last_ticks = 0;
    ms_offset = 0;
    tx_mutex_put(&timer_mutex);
}

uint16_t timer_read(void)
{
    return (uint16_t)timer_read32();
}

uint32_t timer_read32(void)
{
    tx_mutex_get(&timer_mutex, TX_WAIT_FOREVER);

    uint32_t ticks = mchtmr_get_count(HPM_MCHTMR) - ticks_offset;
    if (ticks < last_ticks) {
        // The 32-bit tick counter overflowed and wrapped around.  We cannot just extend the counter to 64 bits here,
        // because TIME_I2MS() may encounter overflows when handling a 64-bit argument; therefore the solution here is
        // to subtract a reasonably large number of ticks from the tick counter to bring its value below the 32-bit
        // limit again, and then add the equivalent number of milliseconds to the converted value.  (Adjusting just the
        // converted value to account for 2**32 ticks is not possible in general, because 2**32 ticks may not correspond
        // to an integer number of milliseconds).
        ticks -= OVERFLOW_ADJUST_TICKS;
        ticks_offset += OVERFLOW_ADJUST_TICKS;
        ms_offset += OVERFLOW_ADJUST_MS;
    }
    last_ticks = ticks;
    uint32_t ms_offset_copy = ms_offset; // read while still holding the lock to ensure a consistent value

    uint32_t result = (uint32_t)TIME_I2MS(ticks) + ms_offset_copy;

    tx_mutex_put(&timer_mutex);
    return result;
}

uint16_t timer_elapsed(uint16_t last)
{
    return TIMER_DIFF_16(timer_read(), last);
}

uint32_t timer_elapsed32(uint32_t last)
{
    return TIMER_DIFF_32(timer_read32(), last);
}

void wait_ms(uint16_t ms)
{
    tx_thread_sleep(ms);
}
