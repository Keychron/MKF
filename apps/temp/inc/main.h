/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __MAIN_H__
#define __MAIN_H__

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#include "board.h"

#include "tx_api.h"

#include "hpm_common.h"
#include "hpm_clock_drv.h"
#include "config.h"
#include "raw_config.h"

#define EVENTFLAGS_USB_CONNECTED 0x00000001
#define EVENTFLAGS_USB_CONFIGURED 0x00000002
#define EVENTFLAGS_USB_INTF0_EP0_IN_IDLE 0x00000010
#define EVENTFLAGS_USB_INTF1_EP0_IN_IDLE 0x00000100
#define EVENTFLAGS_USB_INTF2_EP0_IN_IDLE 0x00001000

extern TX_THREAD thread_main;
extern TX_THREAD thread_usb_evt;
extern TX_THREAD thread_hid_kbd;
extern TX_THREAD thread_xinput;
extern TX_THREAD thread_joystick;
extern TX_THREAD thread_hid_raw;

extern TX_QUEUE queue_usb_evt;
extern TX_QUEUE queue_susp_evt;
extern TX_QUEUE queue_hid_kbd;
extern TX_QUEUE queue_xinput;
extern TX_QUEUE queue_joystick;
extern TX_QUEUE queue_hid_raw_in;
extern TX_QUEUE queue_hid_raw_out;
extern TX_QUEUE queue_action;

extern TX_BLOCK_POOL blockpool_hid_kbd;
extern TX_BLOCK_POOL blockpool_xinput;
extern TX_BLOCK_POOL blockpool_joystick;
extern TX_BLOCK_POOL blockpool_hid_raw_in;
extern TX_BLOCK_POOL blockpool_hid_raw_out;

extern TX_EVENT_FLAGS_GROUP eventflags_usb;

extern TX_SEMAPHORE semaphore_sof;

int platform_setup(void);

int protocol_init(void);
int protocol_pre_init(void);
int protocol_post_init(void);

void protocol_task(void);
void protocol_pre_task(bool occurred);
void protocol_post_task(void);

int keyboard_pre_init(void);
int keyboard_post_init(void);
int keyboard_init(void);

void keyboard_pre_task(void);
void keyboard_post_task(void);
bool keyboard_task(void);

void suspend_task(void);

#endif
