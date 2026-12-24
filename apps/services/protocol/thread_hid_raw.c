/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "THD hid raw"

#include "main.h"
#include "log.h"
#include "interface.h"
#include "usbd_core.h"

extern struct usbd_endpoint intf1_ep0_in;
extern struct usbd_endpoint intf1_ep1_out;

static uint8_t *raw_out_report;

void intf1_ep0_in_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)busid;
    (void)ep;
    (void)size;
    tx_event_flags_set(&eventflags_usb, EVENTFLAGS_USB_INTF1_EP0_IN_IDLE, TX_OR);
}

void intf1_ep1_out_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)busid;
    (void)ep;
    (void)size;

    ULONG queued_count;
    tx_queue_info_get(&queue_hid_raw_out, NULL, &queued_count, NULL, NULL, NULL, NULL);

    if (queued_count >= 10) {
        ULONG target_count = 0;
        while (queued_count > target_count) {
            uint8_t *old_report;
            if (tx_queue_receive(&queue_hid_raw_out, &old_report, TX_NO_WAIT) != TX_SUCCESS) {
                //break;
            }
            if (tx_block_release(old_report) != TX_SUCCESS) {
                old_report = NULL;
            }
            queued_count--;
        }
    }
    // TODO: multi-interface
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_raw_out, (void *)&raw_out_report, TX_NO_WAIT));
    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_raw_out, (void **)&raw_out_report, TX_NO_WAIT));
    usbd_ep_start_read(USB_BUSID, intf1_ep1_out.ep_addr, (void *)raw_out_report, HID_RAW_USAGE_OUT_SIZE);
}

void hid_raw_restart(void)
{
    uint8_t *report;
    UINT status;
    for (;;) {
        status = tx_queue_receive(&queue_hid_raw_out, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        KBD_ASSERT_ZERO_PARAM(status);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }

    /* restart read usb endpoint for raw out */
    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_raw_out, (void **)&raw_out_report, TX_NO_WAIT));
    usbd_ep_start_read(USB_BUSID, intf1_ep1_out.ep_addr, (void *)raw_out_report, HID_RAW_USAGE_OUT_SIZE);
}

void thread_hid_raw_entry(ULONG param)
{
    (void)param;
    UINT status;
    ULONG actual_flags_ptr;
    uint8_t *report;

    /* reset queue and blockpool */
    for (;;) {
        status = tx_queue_receive(&queue_hid_raw_in, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        KBD_ASSERT_ZERO_PARAM(status);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }

    LOG_W("restart\r\n");

    for (;;) {
        KBD_ASSERT_ZERO_FUNC(tx_queue_receive(&queue_hid_raw_in, &report, TX_WAIT_FOREVER));
        //        tx_thread_sleep(2); /* wait for via handle */
        KBD_ASSERT_PARAM(report);
        LOG_D("send raw report size %d\r\n", HID_RAW_USAGE_IN_SIZE);
        KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF1_EP0_IN_IDLE, TX_AND_CLEAR,
                                                &actual_flags_ptr, TX_WAIT_FOREVER));
        KBD_ASSERT_ZERO_FUNC(usbd_ep_start_write(USB_BUSID, intf1_ep0_in.ep_addr, report, HID_RAW_USAGE_IN_SIZE));
        KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF1_EP0_IN_IDLE, TX_AND,
                                                &actual_flags_ptr, TX_WAIT_FOREVER));
        LOG_D("send raw report size %d done\r\n", HID_RAW_USAGE_IN_SIZE);
        if (tx_block_release(report) != TX_SUCCESS) {
            report = NULL;
        }
    }
}

/* A settings notification can be retried by the keyboard task when the host
 * drains its IN queue. Never stall scanning on an unsolicited report. */
bool interface_raw_try_notify(const uint8_t *report)
{
    uint8_t *copy;
    if (tx_block_allocate(&blockpool_hid_raw_in, (void **)&copy, TX_NO_WAIT) != TX_SUCCESS) {
        return false;
    }
    memcpy(copy, report, HID_RAW_USAGE_IN_SIZE);
    if (tx_queue_send(&queue_hid_raw_in, &copy, TX_NO_WAIT) != TX_SUCCESS) {
        tx_block_release(copy);
        return false;
    }
    return true;
}

void usb_report_raw_send(uint8_t *report, uint8_t size)
{
    uint8_t *new_report;
    (void)size;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_raw_in, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, HID_RAW_USAGE_IN_SIZE);
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_raw_in, (void *)&new_report, TX_WAIT_FOREVER));
}
