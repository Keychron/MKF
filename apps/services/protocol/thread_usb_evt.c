/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "THD usb evt"

#include "main.h"
#include "log.h"
#include "usbd_core.h"
#include "usbd_hid.h"
#include "rgb_matrix.h"
#include "SideLed_common.h"
#include "usb_8k_report_rate.h"

extern void hid_raw_restart(void);
extern void hid_kbd_restart(void);

volatile uint8_t interface_usb_idle = 0;
volatile uint8_t interface_usb_protocol = 1;
volatile bool interface_usb_is_suspend = false;
volatile bool interface_usb_is_remote_wakeup = false;
void interface_usbd_evt_cb(uint8_t busid, uint8_t event)
{
    (void)busid;

    switch (event) {
        case USBD_EVENT_ERROR:
            LOG_E("ERROR\r\n");
            break;
        case USBD_EVENT_RESET:
            LOG_W("RESET\r\n");
            interface_usb_idle = 0;
            interface_usb_protocol = 1;
            tx_event_flags_set(&eventflags_usb, 0, TX_AND);
            break;
        case USBD_EVENT_SOF:
            sof_fun_handle(busid);
            //        LOG_W("SOF\r\n");
            break;
        case USBD_EVENT_CONNECTED:
            LOG_W("CONNECTED\r\n");
            break;
        case USBD_EVENT_DISCONNECTED:
            LOG_W("DISCONNECTED\r\n");
            break;
        case USBD_EVENT_RESUME:
            LOG_RE("RESUME\r\n");
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
            rgb_matrix_driver_exit_shutdown();
#ifdef SIDE_LED_VDD
            side_rgb_matrix_driver_exit_shutdown_suspend();
#endif
#endif
            interface_usb_is_suspend = false;
            break;
        case USBD_EVENT_SUSPEND:
            LOG_RE("SUSPEND\r\n");
#ifdef RGB_MATRIX_DRIVER_SHUTDOWN_ENABLE
            rgb_matrix_driver_shutdown();
#ifdef SIDE_LED_VDD
            side_rgb_matrix_driver_shutdown();
#endif
#endif
            interface_usb_is_suspend = true;
            break;
        case USBD_EVENT_CONFIGURED:
            LOG_W("CONFIGURED\r\n");
            hid_kbd_restart();
            hid_raw_restart();
            tx_event_flags_set(&eventflags_usb,
                               EVENTFLAGS_USB_CONFIGURED | EVENTFLAGS_USB_INTF0_EP0_IN_IDLE |
                                   EVENTFLAGS_USB_INTF1_EP0_IN_IDLE | EVENTFLAGS_USB_INTF2_EP0_IN_IDLE,
                               TX_OR);
            break;
        case USBD_EVENT_SET_INTERFACE:
            LOG_W("SET_INTERFACE\r\n");
            break;
        case USBD_EVENT_SET_REMOTE_WAKEUP:
            LOG_RE("SET_REMOTE_WAKEUP\r\n");
            interface_usb_is_remote_wakeup = true;
            break;
        case USBD_EVENT_CLR_REMOTE_WAKEUP:
            LOG_RE("CLR_REMOTE_WAKEUP\r\n");
            interface_usb_is_remote_wakeup = false;
            break;
        case USBD_EVENT_INIT:
            LOG_W("INIT\r\n");
            break;
        case USBD_EVENT_DEINIT:
            LOG_W("DEINIT\r\n");
            break;
        case USBD_EVENT_SEND_COMPLETE:
            //        sof_cnt_clear(busid);
            LOG_RW("sendok\r\n");
            break;
        default:
            LOG_W("UNKNOWN 0x%02x\r\n", event);
            break;
    }
}

void thread_usb_evt_entry(ULONG param)
{
    (void)param;

    KBD_ASSERT_ZERO_FUNC(tx_queue_flush(&queue_usb_evt));
    KBD_ASSERT_ZERO_FUNC(tx_queue_flush(&queue_susp_evt));

    LOG_W("restart\r\n");

    for (;;) {
        // LOG_I("check usb evt_in queue\r\n");
        // LOG_I("do thread_hid suspend\r\n");
        // LOG_I("send usb evt_out queue\r\n");
        tx_thread_sleep(2000);
    }
}
