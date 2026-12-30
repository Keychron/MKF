/*
 * Copyright (c) 2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "main.h"
#include "log.h"
#include "rgb_matrix.h"
#include "timer.h"
#include "eeconfig.h"
#include "factory_test.h"
#include "led.h"
#include "SideLed_common.h"
#define RGB_MATRIX_TASK_INTERVAL_MS 5 // ~60 FPS (16ms)

__attribute__((weak)) void os_state_indicate(void)
{
}
extern void os_state_indicate();
void thread_rgb_matrix_entry(ULONG param)
{
    (void)param;
    for (;;) {
        // Defer background LED settings writes while EEPROM is being rebuilt.
        if (eeconfig_layout_pending()) {
            tx_thread_sleep(RGB_MATRIX_TASK_INTERVAL_MS);
            continue;
        }
        rgb_matrix_task();
#if defined(SIDE_LED_VDD)
        side_led_task();
#endif
        led_task();
        os_state_indicate();
        tx_thread_sleep(RGB_MATRIX_TASK_INTERVAL_MS);
    }
}
