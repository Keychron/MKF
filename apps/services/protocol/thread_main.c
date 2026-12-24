/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "THD main"

#include "main.h"
#include "log.h"

/*
    init:
        platform_setup                  setup platform, init pin and necessary peripherals
        protocol_init
            protocol_pre_init           init usb, wait usb connect, then resume hid task
            keyboard_init
                keyboard_pre_init       init timer, prescan, check matrix state, for bootloader or simple config
                    task1_init          init tasks, init peripherals for tasks
                    task2_init
                    task3_init
                    ......

                keyboard_post_init      (reserved for specific needs)
            protocol_post_init          set host driver to default(usb)


    super_loop:
        protocol_task
            protocol_pre_task           check usb event, usb event must use queue to handle, suspend or resume keyboard
            keyboard_task
                keyboard_pre_task       (reserved for specific needs)
                    task1               do tasks
                    task2
                    task3
                    ......

                keyboard_post_task      (reserved for specific needs)
            protocol_post_task          raw hid or other task

*/

ATTR_WEAK int platform_setup(void)
{
    LOG_I("initialize platform\r\n");
    return 0;
}

void thread_main_entry(ULONG param)
{
    (void)param;

    KBD_ASSERT_ZERO_FUNC(platform_setup());
    KBD_ASSERT_ZERO_FUNC(protocol_init());

    for (;;) {
        protocol_task();
    }
}
