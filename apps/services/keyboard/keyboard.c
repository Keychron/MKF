/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "keyboard"

#include "main.h"
#include "log.h"
#include "eeprom_driver.h"
#include "eeconfig.h"
#include "timer.h"
#include "matrix.h"
#include "encoder.h"
#include "hall_driver.h"
#include "dynamic_keymap.h"
#include "rgb_matrix.h"
#include "indicators_effect.h"
#include "via.h"
#include "keychron_task.h"
#include "user_hooks.h"
#include "led.h"
#include "keychron_common.h"
#include "eeconfig.h"
#include "usr_gpio.h"
#include "wdg_driver.h"
#include "log.h"
#include "action_layer.h"
static uint32_t last_input_modification_time = 0;
static uint32_t last_matrix_modification_time = 0;
static uint32_t last_encoder_modification_time = 0;
static uint32_t last_pointing_device_modification_time = 0;

uint32_t last_input_activity_time(void)
{
    return last_input_modification_time;
}

uint32_t last_input_activity_elapsed(void)
{
    return sync_timer_elapsed32(last_input_modification_time);
}

uint32_t last_matrix_activity_time(void)
{
    return last_matrix_modification_time;
}

uint32_t last_matrix_activity_elapsed(void)
{
    return sync_timer_elapsed32(last_matrix_modification_time);
}

void last_matrix_activity_trigger(void)
{
    last_matrix_modification_time = last_input_modification_time = sync_timer_read32();
}

uint32_t last_encoder_activity_time(void)
{
    return last_encoder_modification_time;
}

uint32_t last_encoder_activity_elapsed(void)
{
    return sync_timer_elapsed32(last_encoder_modification_time);
}

void last_encoder_activity_trigger(void)
{
    last_encoder_modification_time = last_input_modification_time = sync_timer_read32();
}

uint32_t last_pointing_device_activity_time(void)
{
    return last_pointing_device_modification_time;
}

uint32_t last_pointing_device_activity_elapsed(void)
{
    return sync_timer_elapsed32(last_pointing_device_modification_time);
}

void last_pointing_device_activity_trigger(void)
{
    last_pointing_device_modification_time = last_input_modification_time = sync_timer_read32();
}

void set_activity_timestamps(uint32_t matrix_timestamp, uint32_t encoder_timestamp, uint32_t pointing_device_timestamp)
{
    last_matrix_modification_time = matrix_timestamp;
    last_encoder_modification_time = encoder_timestamp;
    last_pointing_device_modification_time = pointing_device_timestamp;
    last_input_modification_time = MAX(matrix_timestamp, MAX(encoder_timestamp, pointing_device_timestamp));
}

ATTR_WEAK int keyboard_pre_init(void)
{
    return 0;
}

ATTR_WEAK int keyboard_post_init(void)
{
    return 0;
}

ATTR_WEAK void keyboard_pre_task(void)
{
    return;
}

ATTR_WEAK void keyboard_post_task(void)
{

    return;
}

#include "hpm_romapi.h"
#include "analog_matrix.h"
extern calibrated_value_t calib_values[MATRIX_ROWS][MATRIX_COLS];
ATTR_WEAK void bootmagic(void)
{
    extern uint16_t analog_val[MATRIX_ROWS][MATRIX_COLS];
    extern uint16_t convert_to_travel(uint8_t index, uint8_t row, uint8_t col, uint16_t value,
                                      calibrated_value_t * cal_val);
    /* analog_val[][] is now populated by hall_driver_update_analog() in
     * thread context (no longer inside the DMA IRQ). Since keyboard_task()
     * has not started yet, manually pump a few hall scan frames into
     * analog_val[][] before reading ESC, otherwise we always see 0 here
     * and never enter ISP. */
    clock_cpu_delay_ms(20); /* let DMA fill the ring buffer */
    hall_driver_update_analog();
    LOG_RF("ESC travel:%d\n\r", convert_to_travel(0, 0, 0, analog_val[0][0], &calib_values[0][0]));
#if (TRAVEL_UNIT == 3)
    if (convert_to_travel(0, 0, 0, analog_val[0][0], &calib_values[0][0]) >= (2600 * TRAVEL_SCALE))
    {
        clock_cpu_delay_ms(20);
        hall_driver_update_analog();

        if (convert_to_travel(0, 0, 0, analog_val[0][0], &calib_values[0][0]) < (2600 * TRAVEL_SCALE))
            return;
#else
    if (convert_to_travel(0, 0, 0, analog_val[0][0], &calib_values[0][0]) >= (220 * TRAVEL_SCALE)) {
        clock_cpu_delay_ms(20);
        hall_driver_update_analog();
        if (convert_to_travel(0, 0, 0, analog_val[0][0], &calib_values[0][0]) < (220 * TRAVEL_SCALE))
            return;
#endif
        eeprom_driver_erase();
        api_boot_arg_t boot_arg = {
            .index = 0, .peripheral = API_BOOT_PERIPH_AUTO, .src = API_BOOT_SRC_ISP, .tag = API_BOOT_TAG};

        ROM_API_TABLE_ROOT->run_bootloader(&boot_arg);
    }
}

int keyboard_init(void)
{
    timer_init();

    //    eeprom_driver_init();

    if (eeconfig_is_enabled()) {
        void eeconfig_keymap_read(void);
        eeconfig_keymap_read();
    }
    KBD_ASSERT_ZERO_FUNC(keyboard_pre_init());

    via_init();

    usr_dip_sw_init();

    dynamic_keymap_init();

#if (NUM_ENCODERS > 0)
    encoder_init();
#endif

    matrix_init();

    hall_driver_init();

    bootmagic();

    rgb_matrix_init();

#ifdef SIDE_LED_VDD
    extern void init_side_rgb_matrix_config(void);
    init_side_rgb_matrix_config();
#endif

    led_init_ports();

    indicators_init();

    keychron_common_init();

    KBD_ASSERT_ZERO_FUNC(keyboard_post_init());
#ifdef KC_OSSW_ENABLE
    uint8_t saved_default_layer = eeconfig_read_default_layer();
    if ((saved_default_layer != DEFAULT_MAC_BASE_LAYER_STATE) &&
        (saved_default_layer != DEFAULT_WIN_BASE_LAYER_STATE)) {
        /*
         * Projects that add software OS switching later may have 0x00/0xFF
         * in this legacy EEPROM field.  Do not pass an invalid layer mask
         * into layer lookup; migrate it to the project's configured default.
         */
        saved_default_layer = DEFAULT_BASE_LAYER_STATE;
        eeconfig_update_default_layer(saved_default_layer);
    }
    default_layer_set(saved_default_layer);
#endif

    keyboard_post_init_user();
#ifdef WDG_ENABLE
    ewdg_reset_init(1000);
#endif
    return 0;
}

bool keyboard_task(void)
{
    bool activity_has_occurred = false;

    /* Refresh hall analog samples here instead of in the DMA IRQ to keep
     * the IRQ short and leave headroom for the shared HDMA SPI/LED path. */
    hall_driver_update_analog();

    keyboard_pre_task();

    if (matrix_task()) {
        last_matrix_activity_trigger();
        activity_has_occurred = true;
    }

#if (NUM_ENCODERS > 0)
    if (encoder_task()) {
        last_encoder_activity_trigger();
        activity_has_occurred = true;
    }
#endif

    dynamic_keymap_task();

    // led_task();

    indicators_task();

    keyboard_post_task();

    keychron_task();
    housekeeping_task_user();
#ifdef WDG_ENABLE
    wdg_refresh();
#endif
    return activity_has_occurred;
}

void eeconfig_init_post(void)
{
    eeconfig_init_via();
}
