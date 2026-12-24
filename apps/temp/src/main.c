/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "main.h"
#include "log.h"

#if defined(CONFIG_A_CHERRYSH) && CONFIG_A_CHERRYSH
SDK_DECLARE_EXT_ISR_M(BOARD_CONSOLE_UART_IRQ, shell_uart_isr)
#endif

/* priority 0~7 driver */
/* priority 8~15 service */
/* priority 16~31 user */

TX_THREAD thread_main;
TX_THREAD thread_usb_evt;
TX_THREAD thread_hid_kbd;
TX_THREAD thread_xinput;
TX_THREAD thread_joystick;
TX_THREAD thread_hid_raw;
TX_THREAD thread_rgb_matrix;

TX_QUEUE queue_usb_evt;
TX_QUEUE queue_susp_evt;
TX_QUEUE queue_hid_kbd;
TX_QUEUE queue_xinput;
TX_QUEUE queue_joystick;
TX_QUEUE queue_hid_raw_in;
TX_QUEUE queue_hid_raw_out;
TX_QUEUE queue_action;

TX_BLOCK_POOL blockpool_hid_kbd;
TX_BLOCK_POOL blockpool_xinput;
TX_BLOCK_POOL blockpool_joystick;
TX_BLOCK_POOL blockpool_hid_raw_in;
TX_BLOCK_POOL blockpool_hid_raw_out;

TX_EVENT_FLAGS_GROUP eventflags_usb;

TX_SEMAPHORE semaphore_sof;

#define THREAD_MAIN_PRIORITY 16
#define THREAD_USB_EVT_PRIORITY 2
#define THREAD_HID_KBD_PRIORITY 3
#define THREAD_XINPUT_PRIORITY 4
#define THREAD_JOYSTICK_PRIORITY 4
#define THREAD_HID_RAW_PRIORITY 7
#define THREAD_RGB_MATRIX_PRIORITY 15

static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_main_stack[5096];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_usb_evt_stack[2048];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_hid_kbd_stack[2048];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_xinput_stack[1024];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_joystick_stack[1024];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_hid_raw_stack[2048];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t thread_rgb_matrix_stack[1024];

static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_usb_evt_pool[16];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_susp_evt_pool[16];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_hid_kbd_pool[64];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_xinput_pool[64];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_joystick_pool[64];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_hid_raw_in_pool[64];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_hid_raw_out_pool[64];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) ULONG queue_action_pool[256];

static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t blockpool_hid_kbd_pool[64 * (32 + sizeof(void *))];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t blockpool_xinput_pool[64 * (32 + sizeof(void *))];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t blockpool_joystick_pool[16 * (32 + sizeof(void *))];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram",
                                    4) uint8_t blockpool_hid_raw_in_pool[64 * (HID_RAW_USAGE_IN_SIZE + sizeof(void *))];
static ATTR_PLACE_AT_WITH_ALIGNMENT(".fast_ram", 4) uint8_t
    blockpool_hid_raw_out_pool[64 * (HID_RAW_USAGE_OUT_SIZE + sizeof(void *))];

extern void thread_main_entry(ULONG param);
extern void thread_usb_evt_entry(ULONG param);
extern void thread_hid_kbd_entry(ULONG param);
extern void thread_xinput_entry(ULONG param);
extern void thread_joystick_entry(ULONG param);
extern void thread_hid_raw_entry(ULONG param);
extern void thread_rgb_matrix_entry(ULONG param);

int main(void)
{
    board_init();
    printf("Build:%s\r\n", __TIMESTAMP__);
    tx_kernel_enter();
}

void tx_application_define(void *first_unused_memory)
{
    (void)first_unused_memory;

#if defined(CONFIG_A_CHERRYSH) && CONFIG_A_CHERRYSH
    uart_config_t shell_uart_config = {0};
    uart_default_config(BOARD_CONSOLE_UART_BASE, &shell_uart_config);
    shell_uart_config.src_freq_in_hz = clock_get_frequency(BOARD_CONSOLE_UART_CLK_NAME);
    shell_uart_config.baudrate = BOARD_CONSOLE_UART_BAUDRATE;

    KBD_ASSERT_EQUAL_FUNC(status_success, uart_init(BOARD_CONSOLE_UART_BASE, &shell_uart_config));
    KBD_ASSERT_ZERO_FUNC(shell_init(BOARD_CONSOLE_UART_BASE, false));

    uart_enable_irq(BOARD_CONSOLE_UART_BASE, uart_intr_rx_data_avail_or_timeout);
    intc_m_enable_irq_with_priority(BOARD_CONSOLE_UART_IRQ, 1);
#endif

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_usb_evt, "queue usb evt", 1, /* 1 word */
                                                      queue_usb_evt_pool, sizeof(queue_usb_evt_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_susp_evt, "queue susp evt", 1, /* 1 word */
                                                      queue_susp_evt_pool, sizeof(queue_susp_evt_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_hid_kbd, "queue hid kbd", 1, /* 1 word */
                                                      queue_hid_kbd_pool, sizeof(queue_hid_kbd_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_xinput, "queue xinput", 1, /* 1 word */
                                                      queue_xinput_pool, sizeof(queue_xinput_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_joystick, "queue joystick", 1, /* 1 word */
                                                      queue_joystick_pool, sizeof(queue_joystick_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_hid_raw_in, "queue hid raw in", 1, /* 1 word */
                                                      queue_hid_raw_in_pool, sizeof(queue_hid_raw_in_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_hid_raw_out, "queue hid raw out", 1, /* 1 word */
                                                      queue_hid_raw_out_pool, sizeof(queue_hid_raw_out_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_queue_create(&queue_action, "queue action", 1, /* 1 word */
                                                      queue_action_pool, sizeof(queue_action_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_block_pool_create(&blockpool_hid_kbd, "blockpool hid kbd", 32, /* block size */
                                                           blockpool_hid_kbd_pool, sizeof(blockpool_hid_kbd_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_block_pool_create(&blockpool_xinput, "blockpool xinput", 32, /* block size */
                                                           blockpool_xinput_pool, sizeof(blockpool_xinput_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_block_pool_create(&blockpool_joystick, "blockpool joystick", 32, /* block size */
                                               blockpool_joystick_pool, sizeof(blockpool_joystick_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_block_pool_create(&blockpool_hid_raw_in, "blockpool hid raw in",
                                               HID_RAW_USAGE_IN_SIZE, /* block size */
                                               blockpool_hid_raw_in_pool, sizeof(blockpool_hid_raw_in_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_block_pool_create(&blockpool_hid_raw_out, "blockpool hid raw out",
                                               HID_RAW_USAGE_OUT_SIZE, /* block size */
                                               blockpool_hid_raw_out_pool, sizeof(blockpool_hid_raw_out_pool)));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_semaphore_create(&semaphore_sof, "smeaphore sof", 1));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_event_flags_create(&eventflags_usb, "eventflags usb"));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_thread_create(&thread_main, "thread main", thread_main_entry, 0, /* param */
                                           thread_main_stack, sizeof(thread_main_stack), THREAD_MAIN_PRIORITY,
                                           THREAD_MAIN_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_thread_create(&thread_usb_evt, "thread usb_evt", thread_usb_evt_entry, 0, /* param */
                                           thread_usb_evt_stack, sizeof(thread_usb_evt_stack), THREAD_USB_EVT_PRIORITY,
                                           THREAD_USB_EVT_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_thread_create(&thread_hid_kbd, "thread hid kdb", thread_hid_kbd_entry, 0, /* param */
                                           thread_hid_kbd_stack, sizeof(thread_hid_kbd_stack), THREAD_HID_KBD_PRIORITY,
                                           THREAD_HID_KBD_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_thread_create(&thread_xinput, "thread xinput", thread_xinput_entry, 0, /* param */
                                           thread_xinput_stack, sizeof(thread_xinput_stack), THREAD_XINPUT_PRIORITY,
                                           THREAD_XINPUT_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START));

    KBD_ASSERT_EQUAL_FUNC(
        TX_SUCCESS, tx_thread_create(&thread_joystick, "thread joystick", thread_joystick_entry, 0, /* param */
                                     thread_joystick_stack, sizeof(thread_joystick_stack), THREAD_JOYSTICK_PRIORITY,
                                     THREAD_JOYSTICK_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS,
                          tx_thread_create(&thread_hid_raw, "thread hid raw", thread_hid_raw_entry, 0, /* param */
                                           thread_hid_raw_stack, sizeof(thread_hid_raw_stack), THREAD_HID_RAW_PRIORITY,
                                           THREAD_HID_RAW_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START));

    KBD_ASSERT_EQUAL_FUNC(TX_SUCCESS, tx_thread_create(&thread_rgb_matrix, "thread rgb matrix", thread_rgb_matrix_entry,
                                                       0, /* param */
                                                       thread_rgb_matrix_stack, sizeof(thread_rgb_matrix_stack),
                                                       THREAD_RGB_MATRIX_PRIORITY, THREAD_RGB_MATRIX_PRIORITY,
                                                       TX_NO_TIME_SLICE, TX_AUTO_START));
}

extern int __get_interrupt_state(void);
extern void __set_interrupt_state(int state);
extern void __disable_interrupt(void);

#include "wdg_driver.h"

ATTR_WEAK void error_handler(void)
{
    int interrupt_save;
    volatile unsigned char dummy = 0;
#ifdef WDG_ENABLE
    sw_rst();
#endif
    interrupt_save = __get_interrupt_state();
    __disable_interrupt();

    while (dummy == 0) {
    }

    __set_interrupt_state(interrupt_save);
}
