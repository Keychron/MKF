/* Copyright 2023 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "keychron_tap_dance.h"
#include "config.h"
#include "eeconfig.h"
#include "keycode_config.h"
#include "hpm_gpio_drv.h"
#include "hall_driver.h"
#include "rgb_matrix.h"
#include "keyboard.h"
#include "action.h"
#include "action_layer.h"
#include "timer.h"
#include "led.h"
#include "SideLed_common.h"
#include "keychron_debounce.h"
#include "analog_matrix.h"
#include "profile.h"
#include "usr_gpio.h"

#define OS_SWITCH_LONG_PRESS_MS 3000U

extern volatile bool interface_usb_is_suspend;
keymap_config_t keymap_config;
#ifdef KB_POWER_ON_INDICATOR_ENABLE
static uint32_t power_on_indicator_timer;
#endif
static uint32_t win_lock_timer = 0;
static bool nkro_state = 0;
#ifdef KB_POWER_ON_INDICATOR_ENABLE
static bool led_sleep_flag = 0;
#endif
static uint8_t red_flash_cnt = 0;       // Number of half-periods remaining.
static uint32_t red_flash_timer = 0;    // Timestamp of the last toggle.
static uint8_t before_rgb_state = 0;    // RGB state before the sequence started.
static bool is_operation_state = false; // The flash sequence is active.
static bool red_flash_active = false;
#ifdef KC_OSSW_ENABLE
static uint8_t os_switch_flash_cnt = 0;
static uint32_t os_switch_flash_timer = 0;
static bool win_os_switch_pressed = false;
static uint32_t os_switch_long_press_timer = 0;
static bool os_switch_long_press_triggered = false;
#endif

void eeconfig_init_kb(void)
{
#if (EECONFIG_KB_DATA_SIZE) == 0
    // Clear the keyboard EEPROM settings.
    eeconfig_update_kb(0);
#endif
    keymap_config.raw = eeconfig_read_keymap();
    keymap_config.nkro = 0;
    nkro_state = keymap_config.nkro;
    eeconfig_update_keymap(keymap_config.raw);
#if defined(HSUSB_8K_ENABLE)
    extern void report_rate_reset(void);
    report_rate_reset();
#endif
#ifdef DIP_3POS_FUNC_ENABLE
    dip_3pos_func_reset();
#endif
    debounce_config_reset();
    tap_dance_config_reset();
    switch_index_reset();
#ifdef LATCHING_KEY_ENABLE
    extern void latching_key_config_reset(void);
    latching_key_config_reset();
#endif
#ifdef MACRO_REPEAT_ENABLE
    extern void macro_repeat_config_reset(void);
    macro_repeat_config_reset();
#endif
}

void eeconfig_keymap_read(void)
{
    keymap_config.raw = eeconfig_read_keymap();
    nkro_state = keymap_config.nkro;
}

#ifdef DIP_LAYER_ENABLE
bool dip_switch_update_kb(uint8_t index, bool active)
{
    if (index == 0) {
#if defined(KB_DIP_SHARED_PROFILE_LAYER)
        default_layer_set(LAYER_STATE_BIT(active ? WIN_L2 : WIN_BASE));
#elif defined(DIP_LAYER_ACTIVE_WIN)
        default_layer_set(active ? DEFAULT_WIN_BASE_LAYER_STATE : DEFAULT_MAC_BASE_LAYER_STATE);
#else
        default_layer_set(active ? DEFAULT_MAC_BASE_LAYER_STATE : DEFAULT_WIN_BASE_LAYER_STATE);
#endif
    }
    return true;
}
#else
/* Provide a default implementation when DIP_LAYER_ENABLE is not defined,
 * since usr_gpio.c always references this symbol in dip_layer_set_task(). */
bool dip_switch_update_kb(uint8_t index, bool active)
{
    (void)index;
    (void)active;
    return false;
}
#endif

void usr_led_init(void)
{
    // Configure the indicator pins as outputs.
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
    HPM_IOC->PAD[LED_WIN_LOCK_PAD].FUNC_CTL = LED_WIN_LOCK_IO_MODE;
    gpio_set_pin_output(HPM_GPIO0, LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN);
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 1);
#else
    gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 0);
#endif
#endif
}

void usr_led_wakeup(void)
{
#if (defined(LED_MAC_PIN) && defined(LED_MAC_PORT)) || (defined(LED_WIN_PIN) && defined(LED_WIN_PORT))
    bool is_win_mode = (get_highest_layer(default_layer_state) == WIN_BASE);
#endif
#if defined(LED_MAC_PIN) && defined(LED_MAC_PORT)
    gpio_write_pin_extra(LED_MAC_PORT, LED_MAC_PIN, is_win_mode ? 0 : 1);
    gpio_write_pin(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN, is_win_mode ? 0 : 1);
#endif
#if defined(LED_WIN_PIN) && defined(LED_WIN_PORT)
    gpio_write_pin_extra(LED_WIN_PORT, LED_WIN_PIN, is_win_mode ? 1 : 0);
    gpio_write_pin(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN, is_win_mode ? 1 : 0);
#endif
}

void suspend_power_down_user(void)
{
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_suspend();
#endif
    // Turn the indicator LEDs off during USB suspend.
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    led_sleep_flag = 1;
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
    gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 0);
#endif
#if defined(LED_WIN_PIN) && defined(LED_WIN_PORT)
    gpio_write_pin_extra(LED_WIN_PORT, LED_WIN_PIN, 0);
    gpio_write_pin(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN, 0);
#endif
#if defined(LED_MAC_PIN) && defined(LED_MAC_PORT)
    gpio_write_pin_extra(LED_MAC_PORT, LED_MAC_PIN, 0);
    gpio_write_pin(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN, 0);
#endif
#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
    gpio_write_pin_extra(LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, 0);
    gpio_write_pin(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, 0);
#endif
#else
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
    gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 0);
#endif
#endif
}

void suspend_wakeup_init_user(void)
{
    // Restore the indicator state after USB resume.
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    led_sleep_flag = 0;
#endif
    led_wakeup();
#ifdef PROFILE_GPIO_LED_PINS
    profile_gpio_led_wakeup();
#endif
}

void suspend_power_down_kb(void)
{
    led_suspend();
    suspend_power_down_user();
}

void gui_toggle(void)
{
    keymap_config.no_gui = !keymap_config.no_gui;
    eeconfig_update_keymap(keymap_config.raw);
}

extern void rgb_flash_flg_set(bool val);
void nkro_led_flash(void)
{
    static uint8_t rgb_flash_cnt = 0;
    static uint32_t nkro_flash_timer = 0;
    if (nkro_state != keymap_config.nkro) {
        nkro_flash_timer = timer_read32();
        rgb_flash_cnt = 7;
        nkro_state = keymap_config.nkro;
        rgb_flash_flg_set(true);
    }
    if (rgb_flash_cnt > 0) {
        if (timer_elapsed32(nkro_flash_timer) > 250) {
            nkro_flash_timer = timer_read32();
            rgb_flash_cnt--;
        }
        if (rgb_flash_cnt % 2) {
            rgb_matrix_set_color_all(0, 0, 0);
        } else {
            if (rgb_flash_cnt == 0) {
                rgb_flash_flg_set(false);
                return;
            }
            rgb_matrix_set_color_all(255, 0, 0);
        }
    }
}

#ifdef KC_OSSW_ENABLE
static void kc_ossw_switch_and_flash(void)
{
    if (get_highest_layer(default_layer_state) == WIN_BASE) {
        default_layer_set(DEFAULT_MAC_BASE_LAYER_STATE);
    } else {
        default_layer_set(DEFAULT_WIN_BASE_LAYER_STATE);
    }
    eeconfig_update_default_layer(default_layer_state);

    os_switch_flash_cnt = 7;
    os_switch_flash_timer = timer_read32();
    rgb_flash_flg_set(true);
}

bool kc_ossw_process_record_kb(keyrecord_t *record)
{
    if (record->event.pressed) {
        win_os_switch_pressed = true;
        os_switch_long_press_timer = timer_read32();
        os_switch_long_press_triggered = false;
    } else {
        win_os_switch_pressed = false;
        os_switch_long_press_triggered = false;
    }
    return false;
}

static void win_mac_check(void)
{
    if (os_switch_flash_cnt > 0) {
        if (timer_elapsed32(os_switch_flash_timer) > 250) {
            os_switch_flash_timer = timer_read32();
            os_switch_flash_cnt--;
        }

        if (os_switch_flash_cnt % 2) {
            rgb_matrix_set_color_all(0, 0, 0);
        } else {
            if (os_switch_flash_cnt == 0) {
                rgb_flash_flg_set(false);
                return;
            }
            rgb_matrix_set_color_all(255, 0, 0);
        }
    }
}

static void kc_ossw_long_press_task(void)
{
    if (win_os_switch_pressed && !os_switch_long_press_triggered) {
        if (timer_elapsed32(os_switch_long_press_timer) > OS_SWITCH_LONG_PRESS_MS) {
            os_switch_long_press_triggered = true;
            kc_ossw_switch_and_flash();
        }
    }
}

#endif

void rgb_red_flash_task(void)
{
    if (!red_flash_active)
        return;

    if (timer_elapsed32(red_flash_timer) > 250) { // Advance the sequence after the 250 ms half-period.
        red_flash_timer = timer_read32();

        red_flash_cnt--;
        if (red_flash_cnt == 0) {
            // Restore the pre-flash RGB enable state.
            if (before_rgb_state == 0) {
                rgb_matrix_disable_noeeprom();
            }
            red_flash_active = false;
            rgb_flash_flg_set(false);
            is_operation_state = false;
            return;
        }
    }

    // Odd half-periods are red; even half-periods are dark.
    if (red_flash_cnt % 2) {
        rgb_matrix_set_color_all(255, 0, 0);
    } else {
        rgb_matrix_set_color_all(0, 0, 0);
    }
}
void rgb_red_flash_start(void)
{
    if (!rgb_matrix_is_enabled()) {
        before_rgb_state = 0;
        rgb_matrix_enable_noeeprom();
    } else {
        before_rgb_state = 1;
    }
    rgb_flash_flg_set(true);

    red_flash_cnt = 6; // Six half-periods give three flashes.
    red_flash_timer = timer_read32();
    red_flash_active = true;
}

extern bool rgb_flash_flg_get(void);

void usr_process_task_kb(void)
{
    static bool usb_is_suspend_pre = false;

#ifdef KC_OSSW_ENABLE
    kc_ossw_long_press_task();
#endif
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    led_start_task();
#endif

    if (win_lock_timer) {
        if (keymap_config.no_gui) {
            win_lock_timer = 0;
            gui_toggle();
        } else if (timer_elapsed32(win_lock_timer) > 3000) {
            win_lock_timer = 0;
            gui_toggle();
#ifdef WIN_LOCK_RED_FLASH_ENABLE
            rgb_red_flash_start();
#endif
        }
    }
    if (!rgb_flash_flg_get()
#ifdef WIN_LOCK_WAIT_LED_START_ENABLE
        && !led_start_flag_get()
#endif
    ) {
        if ((keymap_config.no_gui) && (interface_usb_is_suspend == false) &&
            (get_highest_layer(default_layer_state) == WIN_BASE)) {
#ifdef RGB_WIN_LOCK_INDEX
            rgb_matrix_set_color(RGB_WIN_LOCK_INDEX, 255, 0, 0);
#endif
#ifdef RGB_WIN_LOCK_INDEX2
            rgb_matrix_set_color(RGB_WIN_LOCK_INDEX2, 255, 0, 0);
#endif
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
            gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 1);
#endif
        } else {
            if (!rgb_matrix_is_enabled()) {
#ifdef RGB_WIN_LOCK_INDEX
                rgb_matrix_set_color(RGB_WIN_LOCK_INDEX, 0, 0, 0);
#endif
#ifdef RGB_WIN_LOCK_INDEX2
                rgb_matrix_set_color(RGB_WIN_LOCK_INDEX2, 0, 0, 0);
#endif
            }
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
            gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, 0);
#endif
        }
    }
    if (usb_is_suspend_pre != interface_usb_is_suspend) {
        if (interface_usb_is_suspend == true) { //enter sleep
            suspend_power_down_kb();
        } else {
            suspend_wakeup_init_user();
        }
        usb_is_suspend_pre = interface_usb_is_suspend;
    }
    rgb_red_flash_task();
#ifdef KC_OSSW_ENABLE
    win_mac_check();
#endif
#if defined(SIDE_LED_VDD) && !defined(RGB_MATRIX_ENABLE)
    housekeeping_task_user();
#endif

#ifdef KB_POWER_ON_INDICATOR_ENABLE
    if (!led_start_flag_get() && !led_sleep_flag && !rgb_flash_flg_get()) {
#if defined(LED_MAC_PIN) && defined(LED_MAC_PORT)
        gpio_write_pin_extra(LED_MAC_PORT, LED_MAC_PIN, (get_highest_layer(default_layer_state) == WIN_BASE) ? 0 : 1);
        gpio_write_pin(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN,
                       (get_highest_layer(default_layer_state) == WIN_BASE) ? 0 : 1);
#endif
#if defined(LED_WIN_PIN) && defined(LED_WIN_PORT)
        gpio_write_pin_extra(LED_WIN_PORT, LED_WIN_PIN, (get_highest_layer(default_layer_state) == WIN_BASE) ? 1 : 0);
        gpio_write_pin(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN,
                       (get_highest_layer(default_layer_state) == WIN_BASE) ? 1 : 0);
#endif
    }
#endif
}

bool usr_process_record_kb(uint16_t keycode, keyrecord_t *record)
{
#ifdef SIDE_LED_VDD
    extern bool process_record_sideled_common(uint16_t keycode, keyrecord_t * record);
    if (!process_record_sideled_common(keycode, record)) {
        return false;
    }
#endif
    switch (keycode) {
        case GU_TOGG:
            if (record->event.pressed) {
                win_lock_timer = timer_read32();
            } else {
                win_lock_timer = 0;
            }
            return false;
        case NK_TOGG:
            if (record->event.pressed && !is_operation_state) {
                action_clr_all_keys();
                keymap_config.nkro = !keymap_config.nkro;
                eeconfig_update_keymap(keymap_config.raw);
                rgb_red_flash_start();
                is_operation_state = true;
            }
            return false;
        default:
            return true;
    }
}

/* Each keyboard configuration supplies the scan GPIO and Hall ADC pins. */
typedef struct {
    uint32_t func_ctl;
    uint32_t pad;
    GPIO_Type *gpio;
    uint32_t port;
    uint8_t pin;
} gpio_pin_config_t;

/* Static configuration arrays from keyboard config */
static const gpio_pin_config_t key_scan_switch_pins[] = KB_KEY_SCAN_SWITCH_GPIO_PINS;
static const uint32_t hall_adc_pads[] = KB_HALL_ADC_PINS;

void key_scan_switch_gpio_init(void)
{
    for (int i = 0; i < KB_KEY_SCAN_SWITCH_GPIO_COUNT; i++) {
        HPM_IOC->PAD[key_scan_switch_pins[i].pad].FUNC_CTL = key_scan_switch_pins[i].func_ctl;
        gpio_set_pin_output(key_scan_switch_pins[i].gpio, key_scan_switch_pins[i].port, key_scan_switch_pins[i].pin);
    }
}

void key_scan_switch_gpio_reset(void)
{
    for (int i = 0; i < KB_KEY_SCAN_SWITCH_GPIO_COUNT; i++) {
        gpio_write_pin(key_scan_switch_pins[i].gpio, key_scan_switch_pins[i].port, key_scan_switch_pins[i].pin, 0);
    }
}

void hall_adc_pin_init(void)
{
    for (int i = 0; i < KB_HALL_ADC_PIN_COUNT; i++) {
        HPM_IOC->PAD[hall_adc_pads[i]].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
    }
}
