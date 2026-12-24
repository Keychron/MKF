/* Copyright 2020 zvecr<git@zvecr.com>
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
#include "config.h"
#include "led.h"
#include "timer.h"
#include "interface.h"
#include "hpm_gpio_drv.h"
#include "hall_driver.h"
#include "rgb_matrix.h"

static led_t led_status = {0};
static led_t last_led_status = {0};
extern volatile bool interface_usb_is_suspend;

#ifdef BACKLIGHT_CAPS_LOCK
#ifdef BACKLIGHT_ENABLE
#include "backlight.h"
extern backlight_config_t backlight_config;
#else
#pragma message "Cannot use BACKLIGHT_CAPS_LOCK without backlight being enabled"
#undef BACKLIGHT_CAPS_LOCK
#endif
#endif

#ifndef LED_PIN_ON_STATE
#define LED_PIN_ON_STATE 1
#endif

#ifdef BACKLIGHT_CAPS_LOCK
/** \brief Caps Lock indicator using backlight (for keyboards without dedicated LED)
 */
static void handle_backlight_caps_lock(led_t led_state)
{
    // Use backlight as Caps Lock indicator
    uint8_t bl_toggle_lvl = 0;

    if (led_state.caps_lock && !backlight_config.enable) {
        // Turning Caps Lock ON and backlight is disabled in config
        // Toggling backlight to the brightest level
        bl_toggle_lvl = BACKLIGHT_LEVELS;
    } else if (!led_state.caps_lock && backlight_config.enable) {
        // Turning Caps Lock OFF and backlight is enabled in config
        // Toggling backlight and restoring config level
        bl_toggle_lvl = backlight_config.level;
    }

    // Set level without modify backlight_config to keep ability to restore state
    backlight_set(bl_toggle_lvl);
}
#endif

static uint32_t last_led_modification_time = 0;
#ifdef KB_POWER_ON_INDICATOR_ENABLE
static uint32_t led_start_times = 0;
static bool led_start_flag = false;
/* Timestamp until which led_task() will force-push the host LED state to
 * the indicator pins on every tick. Handles the case where the host sends
 * the initial SET_REPORT slightly after the 3s power-on window ends and
 * the value happens to equal our current cache (compare-only sync would
 * then never write it out). */
static uint32_t led_post_start_resync_ts = 0;
#define LED_POST_START_RESYNC_MS 3000U

bool led_start_flag_get(void)
{
    return led_start_flag;
}

void led_start_flag_set(bool val)
{
    led_start_flag = val;
}

uint32_t led_start_time_get(void)
{
    return timer_elapsed32(led_start_times);
}
#endif

uint32_t last_led_activity_time(void)
{
    return last_led_modification_time;
}
uint32_t last_led_activity_elapsed(void)
{
    return timer_elapsed32(last_led_modification_time);
}

/** \brief Lock LED set callback - keymap/user level
 *
 * \deprecated Use led_update_user() instead.
 */
__attribute__((weak)) void led_set_user(uint8_t usb_led)
{
}

/** \brief Lock LED update callback - keymap/user level
 *
 * \return True if led_update_kb() should run its own code, false otherwise.
 */
__attribute__((weak)) bool led_update_user(led_t led_state)
{
    return true;
}

/** \brief Lock LED update callback - keyboard level
 *
 * \return Ignored for now.
 */
__attribute__((weak)) bool led_update_kb(led_t led_state)
{
    bool res = led_update_user(led_state);
    if (res) {
        led_update_ports(led_state);
    }
    return res;
}

/** \brief Write LED state to hardware
 */
__attribute__((weak)) void led_update_ports(led_t led_state)
{
#if LED_PIN_ON_STATE == 0
    // invert the whole thing to avoid having to conditionally !led_state.x later
    led_state.raw = ~led_state.raw;
#endif

#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
    gpio_write_pin_extra(LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, led_state.num_lock);
    gpio_write_pin(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, led_state.num_lock);
#endif
#if defined(LED_CAPS_LOCK_PIN) && defined(LED_CAPS_LOCK_PORT)
    gpio_write_pin_extra(LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, led_state.caps_lock);
    gpio_write_pin(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, led_state.caps_lock);
#endif
#ifdef LED_SCROLL_LOCK_PIN
    writePin(LED_SCROLL_LOCK_PIN, led_state.scroll_lock);
#endif
#ifdef LED_COMPOSE_PIN
    writePin(LED_COMPOSE_PIN, led_state.compose);
#endif
#ifdef LED_KANA_PIN
    writePin(LED_KANA_PIN, led_state.kana);
#endif
}

__attribute__((weak)) void usr_led_init(void)
{
}

__attribute__((weak)) void usr_led_wakeup(void)
{
}

/** \brief Initialise any LED related hardware and/or state
 */
__attribute__((weak)) void led_init_ports(void)
{
#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
    HPM_IOC->PAD[LED_NUM_LOCK_PAD].FUNC_CTL = LED_NUM_LOCK_IO_MODE;
    gpio_set_pin_output(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN);
#endif
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    led_start_flag_set(true);
    led_start_times = timer_read32();
#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
    gpio_write_pin_extra(LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, LED_PIN_ON_STATE);
    gpio_write_pin(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, LED_PIN_ON_STATE);
#endif
#endif
#if defined(LED_CAPS_LOCK_PIN) && defined(LED_CAPS_LOCK_PORT)
    HPM_IOC->PAD[LED_CAPS_LOCK_PAD].FUNC_CTL = LED_CAPS_LOCK_IO_MODE;
    gpio_set_pin_output(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN);
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    gpio_write_pin_extra(LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, LED_PIN_ON_STATE);
    gpio_write_pin(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, LED_PIN_ON_STATE);
#else
    gpio_write_pin(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
#endif
#endif
#ifdef KB_POWER_ON_INDICATOR_ENABLE
#if defined(LED_WIN_PIN) && defined(LED_WIN_PORT)
    HPM_IOC->PAD[LED_WIN_PAD].FUNC_CTL = LED_WIN_IO_MODE;
    gpio_set_pin_output(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN);
    gpio_write_pin_extra(LED_WIN_PORT, LED_WIN_PIN, LED_PIN_ON_STATE);
    gpio_write_pin(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN, LED_PIN_ON_STATE);
#endif
#if defined(LED_MAC_PIN) && defined(LED_MAC_PORT)
    HPM_IOC->PAD[LED_MAC_PAD].FUNC_CTL = LED_MAC_IO_MODE;
    gpio_set_pin_output(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN);
    gpio_write_pin_extra(LED_MAC_PORT, LED_MAC_PIN, LED_PIN_ON_STATE);
    gpio_write_pin(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN, LED_PIN_ON_STATE);
#endif
#endif
#ifdef LED_SCROLL_LOCK_PIN
    setPinOutput(LED_SCROLL_LOCK_PIN);
    writePin(LED_SCROLL_LOCK_PIN, !LED_PIN_ON_STATE);
#endif
#ifdef LED_COMPOSE_PIN
    setPinOutput(LED_COMPOSE_PIN);
    writePin(LED_COMPOSE_PIN, !LED_PIN_ON_STATE);
#endif
#ifdef LED_KANA_PIN
    setPinOutput(LED_KANA_PIN);
    writePin(LED_KANA_PIN, !LED_PIN_ON_STATE);
#endif
    usr_led_init();
}

/** \brief Entrypoint for protocol to LED binding
 */
__attribute__((weak)) void led_set(uint8_t usb_led)
{
#ifdef BACKLIGHT_CAPS_LOCK
    handle_backlight_caps_lock((led_t)usb_led);
#endif
    led_set_user(usb_led);
    led_update_kb((led_t)usb_led);
}

/** \brief Trigger behaviour on transition to suspend
 */
void led_suspend(void)
{
    led_t leds_off = {0};
#ifdef BACKLIGHT_CAPS_LOCK
    if (is_backlight_enabled()) {
        // Don't try to turn off Caps Lock indicator as it is backlight and backlight is already off
        leds_off.caps_lock = true;
    }
#endif
    led_set(leds_off.raw);
}

/** \brief Trigger behaviour on transition from suspend
 */
void led_wakeup(void)
{
#if defined(LED_CAPS_LOCK_PIN) && defined(LED_CAPS_LOCK_PORT)
    gpio_write_pin_extra(LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, led_status.caps_lock);
    gpio_write_pin(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, led_status.caps_lock);
#endif
#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
    gpio_write_pin_extra(LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, led_status.num_lock);
    gpio_write_pin(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, led_status.num_lock);
#endif
    usr_led_wakeup();
}

#ifdef KB_POWER_ON_INDICATOR_ENABLE
void led_start_task(void)
{
    if (led_start_flag_get() && led_start_time_get() > 3000U) {
#if defined(LED_CAPS_LOCK_PIN) && defined(LED_CAPS_LOCK_PORT)
        gpio_write_pin_extra(LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
        gpio_write_pin(HPM_GPIO0, LED_CAPS_LOCK_PORT, LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
#endif
#if defined(LED_MAC_PIN) && defined(LED_MAC_PORT)
        gpio_write_pin_extra(LED_MAC_PORT, LED_MAC_PIN, !LED_PIN_ON_STATE);
        gpio_write_pin(HPM_GPIO0, LED_MAC_PORT, LED_MAC_PIN, !LED_PIN_ON_STATE);
#endif
#if defined(LED_WIN_PIN) && defined(LED_WIN_PORT)
        gpio_write_pin_extra(LED_WIN_PORT, LED_WIN_PIN, !LED_PIN_ON_STATE);
        gpio_write_pin(HPM_GPIO0, LED_WIN_PORT, LED_WIN_PIN, !LED_PIN_ON_STATE);
#endif
#if defined(LED_NUM_LOCK_PIN) && defined(LED_NUM_LOCK_PORT)
        gpio_write_pin_extra(LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, !LED_PIN_ON_STATE);
        gpio_write_pin(HPM_GPIO0, LED_NUM_LOCK_PORT, LED_NUM_LOCK_PIN, !LED_PIN_ON_STATE);
#endif
#if defined(LED_WIN_LOCK_PIN) && defined(LED_WIN_LOCK_PORT)
        gpio_write_pin_extra(LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, LED_PIN_ON_STATE);
        gpio_write_pin(HPM_GPIO0, LED_WIN_LOCK_PORT, LED_WIN_LOCK_PIN, LED_PIN_ON_STATE);
#endif

        /*
         * The RGB thread may have cached the host LED state before the
         * power-on indication started. Restore that state before releasing
         * led_task(); otherwise an unchanged Caps/Num state is not written
         * again until the user toggles one of those keys.
         */
        led_status.raw = interface_keyboard_led();
        last_led_status.raw = led_status.raw;
        led_update_ports(led_status);
        /* Windows often sends the initial SET_REPORT(LED) shortly AFTER
         * enumeration finishes, which can land just after our 3s power-on
         * indicator ends. Keep force-pushing the host LED state for a
         * short window so the physical Caps/Num indicators sync without
         * requiring the user to toggle a lock key first. */
        led_post_start_resync_ts = timer_read32();
        led_start_flag_set(false);
    }
}
#endif

/** \brief set host led state
 *
 * Only sets state if change detected
 */
void led_task(void)
{
    if (interface_usb_is_suspend)
        return;

    // update LED
    led_status.raw = interface_keyboard_led();
    extern bool rgb_flash_flg_get(void);
    if (rgb_flash_flg_get())
        return;
#ifdef KB_POWER_ON_INDICATOR_ENABLE
    if (led_start_flag_get())
        return;

    /* Post-start resync window: unconditionally push the current host
     * state to the ports so a late-arriving SET_REPORT gets reflected
     * even if it matches our cached value. */
    if (led_post_start_resync_ts != 0) {
        if (timer_elapsed32(led_post_start_resync_ts) < LED_POST_START_RESYNC_MS) {
            last_led_status.raw = led_status.raw;
            led_update_ports(led_status);
            return;
        }
        led_post_start_resync_ts = 0;
    }
#endif
    if (last_led_status.raw != led_status.raw) {
        last_led_status.raw = led_status.raw;
        led_update_ports(led_status);
    }
}
