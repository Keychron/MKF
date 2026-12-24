/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "THD hid kbd"

#include "main.h"
#include "log.h"
#include "interface.h"
#include "usbd_core.h"

static uint8_t keyboard_led[2];
static uint8_t xinput_rx_buf[32] = {0};

extern struct usbd_endpoint intf0_ep0_in;
extern struct usbd_endpoint intf0_ep1_out;

extern struct usbd_endpoint intf2_ep0_in;
extern struct usbd_endpoint intf2_ep1_out;

void intf0_ep0_in_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)busid;
    (void)ep;
    (void)size;
    tx_event_flags_set(&eventflags_usb, EVENTFLAGS_USB_INTF0_EP0_IN_IDLE, TX_OR);
}

void intf0_ep1_out_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)size;
    usbd_ep_start_read(busid, ep, (void *)&keyboard_led, 2);
}

void intf2_ep0_in_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)busid;
    (void)ep;
    (void)size;
    tx_event_flags_set(&eventflags_usb, EVENTFLAGS_USB_INTF2_EP0_IN_IDLE, TX_OR);
}

void intf2_ep1_out_cb(uint8_t busid, uint8_t ep, uint32_t size)
{
    (void)size;
    usbd_ep_start_read(busid, ep, (void *)&xinput_rx_buf, 32);
}

void hid_kbd_restart(void)
{
    /* clear keyboard led */
    keyboard_led[1] = 0;

    /* restart read usb endpoint for keyboard led */
    usbd_ep_start_read(USB_BUSID, intf0_ep1_out.ep_addr, (void *)&keyboard_led, 2);
    usbd_ep_start_read(USB_BUSID, intf2_ep1_out.ep_addr, (void *)&xinput_rx_buf, 32);
}

void thread_hid_kbd_entry(ULONG param)
{
    (void)param;
    UINT status;
    ULONG actual_flags_ptr;
    report_keyboard_t *report;
    uint32_t report_size = 0;

    /* reset queue and blockpool */
    for (;;) {
        status = tx_queue_receive(&queue_hid_kbd, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        KBD_ASSERT_ZERO_PARAM(status);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }

    LOG_W("restart\r\n");

    for (;;) {
        tx_semaphore_get(&semaphore_sof, TX_WAIT_FOREVER);
        KBD_ASSERT_ZERO_FUNC(tx_queue_receive(&queue_hid_kbd, &report, TX_WAIT_FOREVER));
        KBD_ASSERT_PARAM(report);
        switch (report->report_id) {
            case REPORT_ID_KEYBOARD:
                report_size = 9;
                break;
            case REPORT_ID_MOUSE:
                report_size = 6;
                break;
            case REPORT_ID_SYSTEM:
                report_size = 3;
                break;
            case REPORT_ID_CONSUMER:
                report_size = 3;
                break;
            case REPORT_ID_NKRO:
                report_size = 32;
                break;
            default:
                LOG_E("ignore unknown report_id 0x%02x\r\n", report->report_id);
                report_size = 32;
                break;
        }
        clock_cpu_delay_us(5);
        LOG_D("send report_id 0x%02x size %d\r\n", report->report_id, report_size);
        KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF0_EP0_IN_IDLE, TX_AND_CLEAR,
                                                &actual_flags_ptr, TX_WAIT_FOREVER));
        KBD_ASSERT_ZERO_FUNC(usbd_ep_start_write(USB_BUSID, intf0_ep0_in.ep_addr, report->raw, report_size));
        KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF0_EP0_IN_IDLE, TX_AND,
                                                &actual_flags_ptr, TX_WAIT_FOREVER));
        LOG_D("send report_id 0x%02x size %d done\r\n", report->report_id, report_size);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }
}

void thread_joystick_entry(ULONG param)
{
    (void)param;
    UINT status;
    ULONG actual_flags_ptr;
    report_joystick_t *report;

    /* reset queue and blockpool */
    for (;;) {
        status = tx_queue_receive(&queue_joystick, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        KBD_ASSERT_ZERO_PARAM(status);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }

    LOG_W("joystick restart\r\n");

    for (;;) {
        KBD_ASSERT_ZERO_FUNC(tx_queue_receive(&queue_joystick, &report, TX_WAIT_FOREVER));
        KBD_ASSERT_PARAM(report);

        LOG_D("send joystick report size %d\r\n", sizeof(report_joystick_t));
        usbd_ep_start_write(USB_BUSID, intf2_ep0_in.ep_addr, (uint8_t *)report, sizeof(report_joystick_t));
        LOG_D("send joystick via IF2 done\r\n");
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }
}

void thread_xinput_entry(ULONG param)
{
    (void)param;
    UINT status;
    ULONG actual_flags_ptr;
    uint8_t *report;
    uint32_t report_size = 0;

    /* reset queue and blockpool */
    for (;;) {
        status = tx_queue_receive(&queue_xinput, &report, TX_NO_WAIT);
        if (TX_QUEUE_EMPTY == status) {
            break;
        }
        KBD_ASSERT_ZERO_PARAM(status);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }

    LOG_W("restart\r\n");

    for (;;) {
        KBD_ASSERT_ZERO_FUNC(tx_queue_receive(&queue_xinput, &report, TX_WAIT_FOREVER));
        KBD_ASSERT_PARAM(report);

        LOG_D("send report_id 0x%02x size %d\r\n", report->report_id, 32);
        // KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF2_EP0_IN_IDLE, TX_AND_CLEAR, &actual_flags_ptr, TX_WAIT_FOREVER));
        // KBD_ASSERT_ZERO_FUNC(usbd_ep_start_write(USB_BUSID, intf2_ep0_in.ep_addr, report, 32));
        // KBD_ASSERT_ZERO_FUNC(tx_event_flags_get(&eventflags_usb, EVENTFLAGS_USB_INTF2_EP0_IN_IDLE, TX_AND, &actual_flags_ptr, TX_WAIT_FOREVER));
        usbd_ep_start_write(USB_BUSID, intf2_ep0_in.ep_addr, report, 32);
        LOG_D("send report_id 0x%02x size %d done\r\n", report->report_id, 32);
        KBD_ASSERT_ZERO_FUNC(tx_block_release(report));
    }
}

uint8_t usb_report_keyboard_led(void)
{
    return keyboard_led[1];
}

void usb_report_keyboard_send(report_keyboard_t *report)
{
    report_keyboard_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_kbd, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_keyboard_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_kbd, (void *)&new_report, TX_WAIT_FOREVER));
}

void usb_report_mouse_send(report_mouse_t *report)
{

    report_mouse_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_kbd, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_mouse_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_kbd, (void *)&new_report, TX_WAIT_FOREVER));
}

void usb_report_system_send(report_extra_t *report)
{
    report_extra_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_kbd, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_extra_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_kbd, (void *)&new_report, TX_WAIT_FOREVER));
}

void usb_report_consumer_send(report_extra_t *report)
{
    report_extra_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_hid_kbd, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_extra_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_hid_kbd, (void *)&new_report, TX_WAIT_FOREVER));
}

void usb_report_joystick_send(report_joystick_t *report)
{

    report_joystick_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_joystick, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_joystick_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_joystick, (void *)&new_report, TX_WAIT_FOREVER));
}

void usb_report_xinput_send(report_xinput_t *report)
{

    report_xinput_t *new_report;

    KBD_ASSERT_ZERO_FUNC(tx_block_allocate(&blockpool_xinput, (void **)&new_report, TX_WAIT_FOREVER));
    memcpy(new_report, report, sizeof(report_xinput_t));
    KBD_ASSERT_ZERO_FUNC(tx_queue_send(&queue_xinput, (void *)&new_report, TX_WAIT_FOREVER));
}

/**
   Emulate a binary semaphore by saturating the count at one.
**/
void usr_semaphore_put(TX_SEMAPHORE *semaphore)
{
    UINT info_get_status;
    ULONG current_value;

    info_get_status = _txe_semaphore_info_get(semaphore, NULL, &current_value, NULL, NULL, NULL);
    if (info_get_status == TX_SUCCESS && current_value == 0) {
        tx_semaphore_put(semaphore);
    }
}

void sof_cnt_triger_send(void)
{
    usr_semaphore_put(&semaphore_sof);
}