/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "suspend"

#include "main.h"
#include "log.h"

/*
    if suspend_get_usb_suspend true:
        suspend_power_down
        suspend_idle
        suspend_power_up
*/

static volatile bool usb_remote_wakeup_flag = false;
static volatile bool usb_suspend_state = false;
static volatile bool usb_resume_state = false;

void suspend_usb_suspend_handler(void)
{
    usb_suspend_state = true;
}

void suspend_usb_resume_handler(void)
{
}

void suspend_usb_set_resume(void)
{
    usb_resume_state = true;
}

static void suspend_usb_remote_wakeup(void)
{
    if (usb_remote_wakeup_flag) {
        LOG_I("do usb remote wakeup\r\n");
    }
}

void suspend_power_down(void)
{
    LOG_I("suspend keyboard, power down\r\n");

    LOG_I("power down task1\r\n");
    LOG_I("power down task2\r\n");
    LOG_I("power down task3\r\n");
    LOG_I("power down task4\r\n");
}

void suspend_power_up(void)
{
    LOG_I("resume keyboard, power up\r\n");

    LOG_I("power up task1\r\n");
    LOG_I("power up task2\r\n");
    LOG_I("power up task3\r\n");
    LOG_I("power up task4\r\n");
}

void suspend_idle(void)
{
    for (;;) {
        if (suspend_get_usb_resume()) /* wake up by remote */
        {
            break;
        } else if () {
        }
    }
}

void suspend_task(void)
{
    /* Handle the suspend cycle when the USB bus is suspended. */
    if (usb_suspend_state) {
        suspend_power_down();
        suspend_idle();
        suspend_power_up();
    }
}
