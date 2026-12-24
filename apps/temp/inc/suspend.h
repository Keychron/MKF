/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

extern void suspend_usb_set_resume(void);
extern void suspend_usb_set_suspend(void);
extern void suspend_usb_set_remote_wakeup(bool flag);
