/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "protocol"

#include "main.h"
#include "log.h"
#include "interface.h"
#include "usbd_core.h"
#include "eeprom_driver.h"
#include "eeconfig.h"
#include "kb_log.h"
#include "hid_report_status.h"

extern volatile bool interface_usb_is_suspend;

/* Keep optional traffic out of the FIFO until the previous report completes.
 * The keyboard task must remain able to scan the macro's release while USB
 * is suspended or the host is slow to service the endpoint. */
bool hid_keyboard_in_idle(void)
{
    const ULONG ready = EVENTFLAGS_USB_CONFIGURED | EVENTFLAGS_USB_INTF0_EP0_IN_IDLE;
    ULONG flags;
    ULONG queued;

    return !interface_usb_is_suspend &&
           tx_event_flags_get(&eventflags_usb, ready, TX_AND, &flags, TX_NO_WAIT) == TX_SUCCESS &&
           tx_queue_info_get(&queue_hid_kbd, NULL, &queued, NULL, NULL, NULL, NULL) == TX_SUCCESS &&
           queued == 0;
}

ATTR_WEAK int protocol_pre_init()
{
    ULONG actual_flags_ptr;

    LOG_I("initialize usb\r\n");
    interface_usb_init();
    LOG_I("waiting for usb connect...\r\n");
    tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_CONNECTED | EVENTFLAGS_USB_CONFIGURED, TX_OR, &actual_flags_ptr,
                       TX_WAIT_FOREVER);
    LOG_I("usb connected\r\n");
    tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_CONFIGURED, TX_OR, &actual_flags_ptr, TX_WAIT_FOREVER);
    LOG_I("usb configured\r\n");

    // Enable USB log reporting when configured.
    usb_log_init();
    KB_LOG("USB Log initialized\n");

    return 0;
}

ATTR_WEAK int protocol_post_init()
{
    return 0;
}

extern volatile bool interface_usb_is_remote_wakeup;
extern void action_send_system_report(uint16_t usage);
ATTR_WEAK void protocol_pre_task(bool occurred)
{
    static bool wake_source_sent = false;

    if (interface_usb_is_suspend && occurred) {
        if (interface_usb_is_remote_wakeup) {
            LOG_I("try to wakeup remote\r\n");
            usbd_send_remote_wakeup(USB_BUSID);
            /* Bus-level remote wakeup resumes the link, but the host only keeps
             * awake when it receives a report on a wake-armed HID collection.
             * Encoder, consumer/media and backlight keys emit no keyboard
             * report, so also raise a System Control "System Wake Up" event
             * (an armed wake source) once per suspend episode. */
            if (!wake_source_sent) {
                action_send_system_report(SYSTEM_WAKE_UP);
                action_send_system_report(0);
                wake_source_sent = true;
            }
        } else {
            LOG_I("host not set remote wakeup feature\r\n");
        }
    } else if (!interface_usb_is_suspend) {
        wake_source_sent = false;
    }
    return;
}

ATTR_WEAK void protocol_post_task()
{
    interface_raw_task();
    return;
}

int protocol_init(void)
{
    // USB reads the saved game controller mode before keyboard_init().
    // A storage failure leaves the cache empty. Let keyboard_init() load
    // defaults in RAM instead of repeatedly resetting before USB starts.
    if (!eeprom_driver_init() || !eeconfig_prepare_layout(false))
        LOG_E("EEPROM unavailable, using volatile defaults\r\n");

    KBD_ASSERT_ZERO_FUNC(protocol_pre_init());
    tx_thread_resume(&thread_usb_evt);
    tx_thread_resume(&thread_hid_kbd);
    tx_thread_resume(&thread_xinput);
    tx_thread_resume(&thread_joystick);
    tx_thread_resume(&thread_hid_raw);

    KBD_ASSERT_ZERO_FUNC(keyboard_init());
    if (!eeconfig_commit_layout())
        LOG_E("EEPROM settings could not be saved\r\n");

    KBD_ASSERT_ZERO_FUNC(protocol_post_init());

    return 0;
}

static bool occurred = false;
void protocol_task(void)
{
    protocol_pre_task(occurred);

    occurred = keyboard_task();

    protocol_post_task();
}
