/* Copyright 2022 @ Keychron (https://www.keychron.com)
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
#include "SideLed_common.h"
#include "hpm_gpio_drv.h"
#include "hall_driver.h"
#include "eeconfig.h"
#include "timer.h"
#include "eeprom.h"
#include "via.h"
#include <lib8tion.h>
#include "tx_api.h"
#ifdef SIDE_LED_USE_RGB_MATRIX
#include "rgb_matrix.h"
#include <math.h>
#endif

rgb_config_t side_rgb_matrix_config;
rgb_config_t side_rgb_matrix_config_temp;

#ifndef SIDE_EECONFIG_RGB_MATRIX
#define SIDE_EECONFIG_RGB_MATRIX EECONFIG_SIDE_RGB
#endif
#if EECONFIG_KB_DATA_SIZE >= 8
EECONFIG_DEBOUNCE_HELPER(side_rgb_matrix, SIDE_EECONFIG_RGB_MATRIX, side_rgb_matrix_config);
#else
#error "EECONFIG_KB_DATA_SIZE < 8"
#endif
LED_TYPE rgb_led_chyt3810[CHYT3810_LED_COUNT];
RGB side_rgb;
bool side_empty_voltage_flag = false;
bool side_enter_sleep = false;
static uint8_t hue_temp;
static TX_MUTEX side_rgb_state_mutex;
static bool side_rgb_state_mutex_ready = false;

static bool side_rgb_state_lock(void)
{
    return side_rgb_state_mutex_ready && (tx_mutex_get(&side_rgb_state_mutex, TX_WAIT_FOREVER) == TX_SUCCESS);
}

static void side_rgb_state_unlock(bool locked)
{
    if (locked) {
        tx_mutex_put(&side_rgb_state_mutex);
    }
}

#ifdef SIDE_LED_USE_RGB_MATRIX
#define SIDE_RGB_INDEX  (RGB_MATRIX_LED_COUNT - CHYT3810_LED_COUNT)
extern HSV per_key_led[RGB_MATRIX_LED_COUNT];
#else
static uint8_t side_rgb_flush_speed;
static uint8_t side_qcycle_reverse = 0xff;
#endif

static void side_rgb_apply_rgb(RGB rgb)
{
    for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
        rgb_led_chyt3810[i].r = rgb.r;
        rgb_led_chyt3810[i].g = rgb.g;
        rgb_led_chyt3810[i].b = rgb.b;
    }
    chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
}

#ifndef SIDE_LED_USE_RGB_MATRIX
static uint8_t side_rgb_speed_to_internal(uint8_t speed)
{
    if (speed < 1) {
        speed = 1;
    } else if (speed > SIDE_RGB_MATRIX_MAX_SPD) {
        speed = SIDE_RGB_MATRIX_MAX_SPD;
    }
    return SIDE_RGB_MATRIX_MAX_SPD - speed + 1;
}

static void side_rgb_reset_mode_runtime(void)
{
    side_rgb_flush_speed = 0;
    side_qcycle_reverse = 0xff;
    hue_temp = side_rgb_matrix_config.hsv.h;
}

static void side_rgb_prepare_mode_state(uint8_t mode)
{
    side_rgb_reset_mode_runtime();
    side_rgb_matrix_config_temp = side_rgb_matrix_config;

    if (mode == breathing) {
        side_rgb_matrix_config_temp.hsv = side_rgb_matrix_config.hsv;
        side_rgb_matrix_config_temp.hsv.v = 0;
        side_rgb_apply_rgb((RGB){0, 0, 0});
    } else if (mode == horse_race_hue) {
        hue_temp = side_rgb_matrix_config.hsv.h;
        side_rgb_apply_rgb((RGB){0, 0, 0});
    } else if (mode == cycle_hue) {
        side_rgb_apply_rgb((RGB){0, 0, 0});
    } else if (mode == Solid) {
        side_rgb_apply_rgb(hsv_to_rgb_nocie(side_rgb_matrix_config.hsv));
    }
}
#endif

static bool side_rgb_factory_test_active(void)
{
    extern bool rgb_flash_flg_get(void);

    return rgb_flash_flg_get();
}

static bool side_rgb_factory_test_apply(void)
{
    extern uint8_t factory_test_backlight_mode_get(void);
    const uint8_t test_brightness = SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS;

    if (!side_rgb_factory_test_active()) {
        return false;
    }

    switch (factory_test_backlight_mode_get()) {
        case 1:
            side_rgb_apply_rgb((RGB){test_brightness, test_brightness, test_brightness});
            return true;
        case 2:
            side_rgb_apply_rgb((RGB){0, test_brightness, 0});
            return true;
        case 3:
            side_rgb_apply_rgb((RGB){test_brightness, 0, 0});
            return true;
        case 4:
            side_rgb_apply_rgb((RGB){0, 0, test_brightness});
            return true;
        default:
            return false;
    }
}

void led_vdd_control(uint8_t state)
{
#ifndef SIDE_LED_USE_RGB_MATRIX
    if (state != SIDE_LED_VDD_EN) {
        s_init = false;
    }
    gpio_write_pin_extra(GPIO_DO_GPIOA, 22, state);
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 22, state);
#else
    (void)state;
#endif
}

/*hsv.v val increase*/
uint8_t side_qadd8(uint8_t i, uint8_t j)
{
    uint16_t t = i + j;
    // if (t >= 255) t = 255;
    if (t >= SIDE_RGB_MATRIX_DEFAULT_VAL)
        t = SIDE_RGB_MATRIX_DEFAULT_VAL;
    return t;
}
/*hsv.v val decrease*/
uint8_t side_qsub8(uint8_t i, uint8_t j)
{
    int16_t t;

    if (i > j)
        t = i - j;
    else
        t = 0;
    if (t <= 0)
        t = 0;
    return t;
}
#ifndef SIDE_LED_USE_RGB_MATRIX
/*hsv.v val cycle*/
uint8_t side_qcycle8(uint8_t i, uint8_t j, uint8_t k)
{
    uint16_t t;

    if (side_qcycle_reverse) {
        t = i + j;
        if (t >= k) {
            t = k;
            side_qcycle_reverse = ~side_qcycle_reverse;
        }

    } else {
        if (i > j)
            t = i - j;
        else
            t = 0;

        if (t <= 0) {
            t = 0;
            side_qcycle_reverse = ~side_qcycle_reverse;
        }
    }

    return t;
}

/*hsv.h hue increase*/
uint8_t side_qcycleadd8(uint8_t i, uint8_t j)
{
    uint16_t t = i + j;
    if (t >= 255)
        t = 0;
    return t;
}
/*hsv.h hue decrease*/
uint8_t side_qcyclesub8(uint8_t i, uint8_t j)
{
    int16_t t;

    if (i > j)
        t = i - j;
    else
        t = 0;
    if (t <= 0)
        t = 255;
    return t;
}
#endif /* !SIDE_LED_USE_RGB_MATRIX */

/*side speed val increase*/
uint8_t side_spdadd8(uint8_t i, uint8_t j)
{
#ifdef SIDE_LED_USE_RGB_MATRIX
    return qadd8(i, j);
#else
    uint16_t t = i + j;
    if (t > SIDE_RGB_MATRIX_MAX_SPD)
        t = SIDE_RGB_MATRIX_MAX_SPD;
    return t;
#endif
}
/*side speed decrease*/
uint8_t side_spdsub8(uint8_t i, uint8_t j)
{
#ifdef SIDE_LED_USE_RGB_MATRIX
    return qsub8(i, j);
#else
    int16_t t;

    if (i > j)
        t = i - j;
    else
        t = 0;
    if (t <= 1)
        t = 1;
    return t;
#endif
}

void side_rgb_matrix_config_enable(void)
{
    if (side_rgb_matrix_config.hsv.v == 0) {
        side_rgb_matrix_config.enable = 0;

        side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config.hsv);
        for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
            rgb_led_chyt3810[i].r = side_rgb.r;
            rgb_led_chyt3810[i].g = side_rgb.g;
            rgb_led_chyt3810[i].b = side_rgb.b;
        }
        chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
    } else {
        side_rgb_matrix_config.enable = 1;
    }
}

/*side_rgb_matrix_config.mode  MOD increase*/
uint8_t side_madd1(uint8_t i, uint8_t j)
{
    uint16_t t = i + j;
#ifdef SIDE_LED_USE_RGB_MATRIX
    if (t >= SIDE_RGB_MATRIX_EFFECT_MAX)
        t = 0;
#else
    if (t >= SIDE_RGB_MATRIX_EFFECT_MAX)
        t = 0;
#endif
    return t;
}

uint8_t side_led_is_enabled(void)
{
    if (side_empty_voltage_flag)
        return 0;
    return side_rgb_matrix_config.enable;
}

void side_rgb_matrix_driver_shutdown(void)
{
    bool locked = side_rgb_state_lock();
    /*for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
        rgb_led_chyt3810[i].r=0;
        rgb_led_chyt3810[i].g=0;
        rgb_led_chyt3810[i].b=0;
    }
    chyt3810_setleds(&rgb_led_chyt3810[0],CHYT3810_LED_COUNT);
    wait_ms(100);*/
    side_rgb_matrix_config.flags = SIDE_LED_FLAG_NONE;
    led_vdd_control(!SIDE_LED_VDD_EN);
    //setPinOutput(SIDE_LED_VDD);
    //writePin(SIDE_LED_VDD, !SIDE_LED_VDD_EN);
    side_rgb_state_unlock(locked);
}

void side_rgb_matrix_driver_exit_shutdown(void)
{
    bool locked = side_rgb_state_lock();
    if (side_empty_voltage_flag) {
        side_rgb_matrix_config.enable = 0;
        // side_rgb_matrix_config.mode   = 0;

    } else {
        // setPinOutput(SIDE_LED_VDD);
        // writePin(SIDE_LED_VDD, SIDE_LED_VDD_EN);
        // chyt3810_init();
        side_enter_sleep = false;
    }
    led_vdd_control(SIDE_LED_VDD_EN);
    // side_rgb_matrix_config.flags  = SIDE_LED_FLAG_ALL;
    side_rgb_state_unlock(locked);
}

void side_rgb_matrix_driver_exit2_shutdown(void)
{
    bool locked = side_rgb_state_lock();
    if (side_rgb_matrix_config.flags == SIDE_LED_FLAG_NONE) {
        if ((!side_empty_voltage_flag)) {
            if ((side_rgb_matrix_config.mode != 0) && (side_rgb_matrix_config.hsv.v != 0)) {
                //setPinOutput(SIDE_LED_VDD);
                //writePin(SIDE_LED_VDD, SIDE_LED_VDD_EN);
                led_vdd_control(SIDE_LED_VDD_EN);
            }

            side_rgb_matrix_config.flags = SIDE_LED_FLAG_ALL;
            if (!side_empty_voltage_flag)
                s_init = false;
        }
    }
    side_rgb_state_unlock(locked);
}
void side_rgb_matrix_driver_reload(void)
{
    bool locked = side_rgb_state_lock();
    //setPinOutput(SIDE_LED_VDD);
    //writePin(SIDE_LED_VDD, SIDE_LED_VDD_EN);
    led_vdd_control(SIDE_LED_VDD_EN);
    side_rgb_matrix_config.enable = 1;
    side_empty_voltage_flag = false;
    side_rgb_matrix_config.flags = SIDE_LED_FLAG_ALL;
    if (side_enter_sleep)
        s_init = false;
    side_enter_sleep = false;
    side_rgb_state_unlock(locked);
}

void side_rgb_matrix_driver_exit_shutdown_suspend(void)
{
    bool locked = side_rgb_state_lock();
    //setPinOutput(SIDE_LED_VDD);
    //writePin(SIDE_LED_VDD, SIDE_LED_VDD_EN);
    led_vdd_control(SIDE_LED_VDD_EN);
    side_rgb_matrix_config.flags = SIDE_LED_FLAG_ALL;
    side_rgb_state_unlock(locked);
}

void eeconfig_update_side_rgb_matrix_default(void)
{
    side_rgb_matrix_config.enable = 1;
#ifdef SIDE_LED_USE_RGB_MATRIX
    side_rgb_matrix_config.mode = cycle_left_right; // Solid
    side_rgb_matrix_config.speed = SIDE_RGB_MATRIX_DEFAULT_SPD;
#else
    side_rgb_matrix_config.mode = horse_race_hue; // Solid  horse_race_hue
    side_rgb_matrix_config.speed = side_rgb_speed_to_internal(SIDE_RGB_MATRIX_DEFAULT_SPD);
#endif
    side_rgb_matrix_config.hsv =
        (HSV){SIDE_RGB_MATRIX_DEFAULT_HUE, SIDE_RGB_MATRIX_DEFAULT_SAT, SIDE_RGB_MATRIX_DEFAULT_VAL};
    side_rgb_matrix_config.flags = SIDE_LED_FLAG_ALL;
    eeconfig_flush_side_rgb_matrix(true);
#ifndef SIDE_LED_USE_RGB_MATRIX
    side_rgb_matrix_config.enable = 1;
    led_vdd_control(SIDE_LED_VDD_EN);
    side_rgb_reset_mode_runtime();
    side_rgb_matrix_config_temp = side_rgb_matrix_config;
#endif
}

// #if defined(SIDE_RGB_ENABLE)
void side_rgb_val_set(void)
{
#ifdef SIDE_LED_USE_RGB_MATRIX
    if (side_rgb_matrix_config.mode == cycle_left_right)
        side_rgb_matrix_config_temp.hsv.v = side_rgb_matrix_config.hsv.v;
    if ((side_rgb_matrix_config.mode != breathing) && (side_rgb_matrix_config.mode != cycle_left_right)) {
#else
    if (side_rgb_matrix_config.mode == horse_race_hue)
        side_rgb_matrix_config_temp.hsv.v = side_rgb_matrix_config.hsv.v;
    if ((side_rgb_matrix_config.mode != breathing) && (side_rgb_matrix_config.mode != horse_race_hue)) {
#endif
        side_rgb_matrix_config_temp.hsv.v = side_rgb_matrix_config.hsv.v;
        side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config.hsv);
        for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
            rgb_led_chyt3810[i].r = side_rgb.r;
            rgb_led_chyt3810[i].g = side_rgb.g;
            rgb_led_chyt3810[i].b = side_rgb.b;
        }
#ifdef SIDE_LED_USE_RGB_MATRIX
        if (side_rgb_matrix_config.mode != cycle_all)
            chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
#else
        if (side_rgb_matrix_config.mode != cycle_hue)
            chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
#endif
    }

    side_rgb_matrix_config_enable();
}

void side_rgb_hue_set(void)
{
    side_rgb_matrix_config_temp.hsv.h = side_rgb_matrix_config.hsv.h;
    side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config.hsv);
    for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
        rgb_led_chyt3810[i].r = side_rgb.r;
        rgb_led_chyt3810[i].g = side_rgb.g;
        rgb_led_chyt3810[i].b = side_rgb.b;
    }
    if (side_rgb_matrix_config.mode != breathing)
        chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
}

void side_rgb_matrix_config_temp_get(void)
{
    side_rgb_matrix_config_temp = side_rgb_matrix_config;
}

void side_rgb_matrix_sethsv_eeprom_helper(uint16_t hue, uint8_t sat, uint8_t val, bool write_to_eeprom)
{
    side_rgb_matrix_config.hsv.h = hue;
    side_rgb_matrix_config.hsv.s = sat;
    side_rgb_matrix_config.hsv.v =
        (val > SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS) ? SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS : val;
    // eeconfig_flag_rgb_matrix(write_to_eeprom);

#ifndef SIDE_LED_USE_RGB_MATRIX
    if (side_rgb_matrix_config.mode != led_close) {
        side_rgb_val_set();
    }
#endif
}

void side_rgb_matrix_sethsv_noeeprom(uint16_t hue, uint8_t sat, uint8_t val)
{
    side_rgb_matrix_sethsv_eeprom_helper(hue, sat, val, false);
}

void side_rgb_matrix_set_speed_eeprom_helper(uint8_t speed, bool write_to_eeprom)
{
    side_rgb_matrix_config.speed = speed;
}
void side_rgb_matrix_set_speed_noeeprom(uint8_t speed)
{
#ifndef SIDE_LED_USE_RGB_MATRIX
    side_rgb_matrix_config.speed = side_rgb_speed_to_internal(speed);
    side_rgb_matrix_config_temp_get();
#else
    side_rgb_matrix_set_speed_eeprom_helper(speed, false);
#endif
}

void side_rgb_matrix_speed_noeeprom(uint8_t speed)
{
    side_rgb_matrix_set_speed_noeeprom(speed);
}

void side_rgb_matrix_mode_noeeprom(uint8_t mode)
{
    if (mode >= SIDE_RGB_MATRIX_EFFECT_MAX)
        mode = 0;

    side_rgb_matrix_config.mode = mode;
    // side_rgb_matrix_config_temp.mode = side_rgb_matrix_config.mode;

    if (mode != led_close) {
        side_rgb_matrix_config.enable = 1;
        led_vdd_control(SIDE_LED_VDD_EN);
#ifndef SIDE_LED_USE_RGB_MATRIX
        side_rgb_prepare_mode_state(mode);
#endif
    } else {
#ifndef SIDE_LED_USE_RGB_MATRIX
        side_rgb_reset_mode_runtime();
#endif
        side_rgb_matrix_config.enable = 0;
        for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
            rgb_led_chyt3810[i].r = 0;
            rgb_led_chyt3810[i].g = 0;
            rgb_led_chyt3810[i].b = 0;
        }
        chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
        led_vdd_control(!SIDE_LED_VDD_EN);
    }
}

void side_rgb_matrix_color_sethsv_noeeprom(uint16_t hue, uint8_t sat, uint8_t val)
{
    side_rgb_matrix_config.hsv.h = hue;
    side_rgb_matrix_config.hsv.s = sat;
    side_rgb_matrix_config.hsv.v =
        (val > SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS) ? SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS : val;
    // eeconfig_flag_rgb_matrix(write_to_eeprom);
#ifndef SIDE_LED_USE_RGB_MATRIX
    if ((side_rgb_matrix_config.mode != led_close) && (side_rgb_matrix_config.mode != cycle_hue) &&
        (side_rgb_matrix_config.mode != horse_race_hue)) {
        side_rgb_hue_set();
    }
#endif
}

// HSV rgb_matrix_get_hsv(void) {
//  return rgb_matrix_config.hsv;
//}
uint8_t side_rgb_matrix_get_hue(void)
{
    return side_rgb_matrix_config.hsv.h;
}
uint8_t side_rgb_matrix_get_sat(void)
{
    return side_rgb_matrix_config.hsv.s;
}
uint8_t side_rgb_matrix_get_val(void)
{
    return side_rgb_matrix_config.hsv.v;
}
void eeconfig_update_side_rgb_matrix(void)
{
    eeconfig_flush_side_rgb_matrix(true);
}
uint8_t side_rgb_matrix_get_mode(void)
{
    return side_rgb_matrix_config.mode;
}
uint8_t side_rgb_matrix_get_speed(void)
{
#ifndef SIDE_LED_USE_RGB_MATRIX
    return SIDE_RGB_MATRIX_MAX_SPD - side_rgb_matrix_config.speed + 1;
#else
    return side_rgb_matrix_config.speed;
#endif
}
// #endif // SIDE_RGB_ENABLE

void init_side_rgb_matrix_config(void)
{
    bool locked = false;

    if (!side_rgb_state_mutex_ready) {
        if ((tx_mutex_create(&side_rgb_state_mutex, "side rgb state mutex", TX_INHERIT) == TX_SUCCESS) &&
            (tx_mutex_get(&side_rgb_state_mutex, TX_WAIT_FOREVER) == TX_SUCCESS)) {
            locked = true;
            side_rgb_state_mutex_ready = true;
        }
    } else {
        locked = side_rgb_state_lock();
    }

    if (!eeconfig_is_enabled()) {
        eeconfig_update_side_rgb_matrix_default();
    }
    eeconfig_init_side_rgb_matrix();
#ifndef SIDE_LED_USE_RGB_MATRIX
    if ((side_rgb_matrix_config.speed == 0) || (side_rgb_matrix_config.speed > SIDE_RGB_MATRIX_MAX_SPD) ||
        (side_rgb_matrix_config.mode > SIDE_RGB_MATRIX_EFFECT_MAX))
#else
    if (!side_rgb_matrix_config.mode)
#endif
    {
        eeconfig_update_side_rgb_matrix_default();
    }
    if (side_rgb_matrix_config.hsv.v > SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS) {
        side_rgb_matrix_config.hsv.v = SIDE_RGB_MATRIX_MAXIMUM_BRIGHTNESS;
        eeconfig_flag_side_rgb_matrix(true);
    }
    // side_rgb_matrix_config_temp = side_rgb_matrix_config;
    side_rgb_matrix_config_temp_get();
    side_rgb_state_unlock(locked);
}

static bool process_record_sideled_common_unlocked(uint16_t keycode, keyrecord_t *record)
{
    //if (side_empty_voltage_flag) {
    //    return true;
    //}

    switch (keycode) {
        case SIDE_HUE:
        case SIDE_VAI:
        case SIDE_VAD:
        case SIDE_MOD:
        case SIDE_SPD:
        case SIDE_SPI:
            if (side_rgb_factory_test_active())
                return false;
            break;

        default:
            break;
    }

    switch (keycode) {
        case SIDE_HUE:
#ifdef SIDE_LED_USE_RGB_MATRIX
            if (side_rgb_matrix_config.mode == led_close)
                return true;
            if (record->event.pressed) {
            } else if ((side_rgb_matrix_config.mode != cycle_all) &&
                       (side_rgb_matrix_config.mode != cycle_left_right)) {
                side_rgb_matrix_config.hsv.h = side_rgb_matrix_config.hsv.h + SIDE_RGB_MATRIX_HUE_STEP;

                eeconfig_flag_side_rgb_matrix(true);

                for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                    per_key_led[SIDE_RGB_INDEX + i] = side_rgb_matrix_config.hsv;
                }
                extern bool kc_side_rgb_save(void);
                kc_side_rgb_save();
            }
#else
            if (side_rgb_matrix_config.mode == 0)
                return true;
            if (record->event.pressed) {
            } else if ((side_rgb_matrix_config.mode != cycle_hue) && (side_rgb_matrix_config.mode != horse_race_hue)) {
                side_rgb_matrix_config.hsv.h = side_rgb_matrix_config.hsv.h + SIDE_RGB_MATRIX_HUE_STEP;
                side_rgb_hue_set();
                eeconfig_flag_side_rgb_matrix(true);
            }
#endif
            return false;

        case SIDE_VAI:
#ifdef SIDE_LED_USE_RGB_MATRIX
            if (side_rgb_matrix_config.mode == led_close)
                return true;
#else
            if (side_rgb_matrix_config.mode == 0)
                return true;
#endif
            if (record->event.pressed) {
            } else {
                side_rgb_matrix_config.hsv.v = side_qadd8(side_rgb_matrix_config.hsv.v, SIDE_RGB_MATRIX_VAL_STEP);

#ifndef SIDE_LED_USE_RGB_MATRIX
                side_rgb_val_set();
#endif
                eeconfig_flag_side_rgb_matrix(true);
            }
            return false;

        case SIDE_VAD:
#ifdef SIDE_LED_USE_RGB_MATRIX
            if (side_rgb_matrix_config.mode == led_close)
                return true;
#else
            if (side_rgb_matrix_config.mode == 0)
                return true;
#endif
            if (record->event.pressed) {
            } else {
                side_rgb_matrix_config.hsv.v = side_qsub8(side_rgb_matrix_config.hsv.v, SIDE_RGB_MATRIX_VAL_STEP);

#ifndef SIDE_LED_USE_RGB_MATRIX
                side_rgb_val_set();
#endif
                eeconfig_flag_side_rgb_matrix(true);
            }
            return false;

        case SIDE_MOD:
            if (side_rgb_matrix_config.hsv.v == 0)
                return true;
            if (record->event.pressed) {
            } else {
#ifndef SIDE_LED_USE_RGB_MATRIX
                // side_rgb_matrix_config_temp = side_rgb_matrix_config;
                side_rgb_matrix_config_temp_get();
#endif
                side_rgb_matrix_config.mode = side_madd1(side_rgb_matrix_config.mode, SIDE_RGB_MATRIX_MOD_STEP);

                side_rgb_matrix_mode_noeeprom(side_rgb_matrix_config.mode);

#ifndef SIDE_LED_USE_RGB_MATRIX
                hue_temp = side_rgb_matrix_config.hsv.h;
#endif
                eeconfig_flag_side_rgb_matrix(true);
            }
            return false;

        case SIDE_SPD:
#ifdef SIDE_LED_USE_RGB_MATRIX
            if (side_rgb_matrix_config.mode == led_close)
                return true;
#else
            if (side_rgb_matrix_config.mode == 0)
                return true;
#endif
            if (record->event.pressed) {
            } else {
                side_rgb_matrix_config.speed = side_spdadd8(side_rgb_matrix_config.speed, SIDE_RGB_MATRIX_SPD_STEP);
#ifndef SIDE_LED_USE_RGB_MATRIX
                side_rgb_matrix_config_temp.speed = side_rgb_matrix_config.speed;
                side_rgb_val_set();
#endif
                eeconfig_flag_side_rgb_matrix(true);
            }
            return false;

        case SIDE_SPI:
#ifdef SIDE_LED_USE_RGB_MATRIX
            if (side_rgb_matrix_config.mode == led_close)
                return true;
#else
            if (side_rgb_matrix_config.mode == 0)
                return true;
#endif
            if (record->event.pressed) {
            } else {
                side_rgb_matrix_config.speed = side_spdsub8(side_rgb_matrix_config.speed, SIDE_RGB_MATRIX_SPD_STEP);
#ifndef SIDE_LED_USE_RGB_MATRIX
                side_rgb_matrix_config_temp.speed = side_rgb_matrix_config.speed;
                side_rgb_val_set();
#endif
                eeconfig_flag_side_rgb_matrix(true);
            }
            return false;
        default:
            return true; // Process all other keycodes normally
    }
}

bool process_record_sideled_common(uint16_t keycode, keyrecord_t *record)
{
    bool locked = side_rgb_state_lock();
    bool result;

    if (!locked) {
        return true;
    }

    result = process_record_sideled_common_unlocked(keycode, record);
    side_rgb_state_unlock(locked);
    return result;
}

void side_rgb_matrix_mode_Task(void)
{ // LOG_TRACE("side_rgb_matrix_mode_Task\n\r");
#ifdef SIDE_LED_USE_RGB_MATRIX
    HSV hsv, hsv_tmp;
    uint16_t time;

    hsv = side_rgb_matrix_config.hsv;
    switch (side_rgb_matrix_config.mode) {
        case Solid: // Solid
            for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                hsv_tmp = per_key_led[SIDE_RGB_INDEX + i];
                hsv_tmp.v = hsv.v;
                side_rgb = hsv_to_rgb_nocie(hsv_tmp);
                rgb_led_chyt3810[i].r = side_rgb.r;
                rgb_led_chyt3810[i].g = side_rgb.g;
                rgb_led_chyt3810[i].b = side_rgb.b;
            }
            break;

        case breathing: // breathing
            time = scale16by8(g_rgb_timer, side_rgb_matrix_config.speed / 8);
            for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                hsv_tmp = per_key_led[SIDE_RGB_INDEX + i];
                hsv_tmp.v = scale8(abs8(sin8(time) - 128) * 2, hsv.v);
                side_rgb = hsv_to_rgb_nocie(hsv_tmp);
                rgb_led_chyt3810[i].r = side_rgb.r;
                rgb_led_chyt3810[i].g = side_rgb.g;
                rgb_led_chyt3810[i].b = side_rgb.b;
            }
            break;

        case cycle_all: // cycle_all
            time = scale16by8(g_rgb_timer, qadd8(side_rgb_matrix_config.speed / 4, 1));
            hsv.h = time;
            side_rgb = hsv_to_rgb_nocie(hsv);
            for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                rgb_led_chyt3810[i].r = side_rgb.r;
                rgb_led_chyt3810[i].g = side_rgb.g;
                rgb_led_chyt3810[i].b = side_rgb.b;
            }
            break;

        case cycle_left_right: // cycle_left_right
            time = scale16by8(g_rgb_timer, qadd8(side_rgb_matrix_config.speed / 4, 1));
            for (uint8_t i = 0, x = 0; i < CHYT3810_LED_COUNT; i++, x += 8) {
                hsv.h = x - time;
                side_rgb = hsv_to_rgb_nocie(hsv);
                rgb_led_chyt3810[i].r = side_rgb.r;
                rgb_led_chyt3810[i].g = side_rgb.g;
                rgb_led_chyt3810[i].b = side_rgb.b;
            }
            break;

        default:
            break;
    }
#else /* !SIDE_LED_USE_RGB_MATRIX */
    uint8_t breath_step_val = 1;

    switch (side_rgb_matrix_config.mode) {
        case Solid: // Solid
            if (++side_rgb_flush_speed >= side_rgb_matrix_config_temp.speed * 2) {
                side_rgb_flush_speed = 0;
                side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config.hsv);
                for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                    rgb_led_chyt3810[i].r = side_rgb.r;
                    rgb_led_chyt3810[i].g = side_rgb.g;
                    rgb_led_chyt3810[i].b = side_rgb.b;
                }
                chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
            }
            break;

        case breathing: // breathing
            if (side_rgb_matrix_config.hsv.v == 0) {
                break;
            }
            side_rgb_matrix_config_temp.hsv.h = side_rgb_matrix_config.hsv.h;
            side_rgb_matrix_config_temp.hsv.s = side_rgb_matrix_config.hsv.s;
            if (++side_rgb_flush_speed >=
                side_rgb_matrix_config_temp.speed * SIDE_RGB_MATRIX_DEFAULT_VAL / side_rgb_matrix_config.hsv.v) {
                side_rgb_flush_speed = 0;
                if (side_rgb_matrix_config_temp.hsv.v < (SIDE_RGB_MATRIX_DEFAULT_VAL / 20)) {
                    breath_step_val = 1;
                } else if (side_rgb_matrix_config_temp.hsv.v < (SIDE_RGB_MATRIX_DEFAULT_VAL / 6)) {
                    breath_step_val = 2;
                } else if (side_rgb_matrix_config_temp.hsv.v < (SIDE_RGB_MATRIX_DEFAULT_VAL / 3)) {
                    breath_step_val = 3;
                } else if (side_rgb_matrix_config_temp.hsv.v < (SIDE_RGB_MATRIX_DEFAULT_VAL / 2)) {
                    breath_step_val = 6;
                } else if (side_rgb_matrix_config_temp.hsv.v < (SIDE_RGB_MATRIX_DEFAULT_VAL * 2 / 3)) {
                    breath_step_val = 8;
                } else {
                    breath_step_val = 12;
                }
                side_rgb_matrix_config_temp.hsv.v =
                    side_qcycle8(side_rgb_matrix_config_temp.hsv.v, breath_step_val, side_rgb_matrix_config.hsv.v);

                side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
                for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                    rgb_led_chyt3810[i].r = side_rgb.r;
                    rgb_led_chyt3810[i].g = side_rgb.g;
                    rgb_led_chyt3810[i].b = side_rgb.b;
                }
                chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
            }
            break;

        case cycle_hue: // cycle_hue
            if (++side_rgb_flush_speed >= side_rgb_matrix_config_temp.speed) {
                side_rgb_flush_speed = 0;
                // side_rgb_matrix_config_temp.hsv.h = side_qcycleadd8(side_rgb_matrix_config_temp.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);
                side_rgb_matrix_config_temp.hsv.h = side_qcycleadd8(side_rgb_matrix_config_temp.hsv.h, 1);

                side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
                for (uint8_t i = 0; i < CHYT3810_LED_COUNT; i++) {
                    rgb_led_chyt3810[i].r = side_rgb.r;
                    rgb_led_chyt3810[i].g = side_rgb.g;
                    rgb_led_chyt3810[i].b = side_rgb.b;
                }
                chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
            }
            break;

        case horse_race_hue: // horse_race_hue
            if (++side_rgb_flush_speed >= side_rgb_matrix_config_temp.speed) {
                side_rgb_flush_speed = 0;

#if 0 // right -> left
				side_rgb_matrix_config.hsv.h = side_qcyclesub8(side_rgb_matrix_config.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);
				side_rgb_matrix_config_temp.hsv.h = side_rgb_matrix_config.hsv.h;
				side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
				rgb_led_chyt3810[0].r=side_rgb.r;
				rgb_led_chyt3810[0].g=side_rgb.g;
				rgb_led_chyt3810[0].b=side_rgb.b;
				
				for (uint8_t i = 1; i < CHYT3810_LED_COUNT; i++) {
					side_rgb_matrix_config_temp.hsv.h = side_qcyclesub8(side_rgb_matrix_config_temp.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);			
					side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
					rgb_led_chyt3810[i].r=side_rgb.r;
					rgb_led_chyt3810[i].g=side_rgb.g;
					rgb_led_chyt3810[i].b=side_rgb.b;
				}
#endif
#if 1
                // left -> right
                // side_rgb_matrix_config_temp.hsv.h = side_rgb_matrix_config.hsv.h;//hue_temp;
                side_rgb_matrix_config_temp = side_rgb_matrix_config; //
                side_rgb_matrix_config_temp.hsv.h = hue_temp;         //
                side_rgb_matrix_config_temp.hsv.h =
                    side_qcyclesub8(side_rgb_matrix_config_temp.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);
                hue_temp = side_rgb_matrix_config_temp.hsv.h;
                // side_rgb_matrix_config                     = side_rgb_matrix_config_temp; //

                side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
                rgb_led_chyt3810[CHYT3810_LED_COUNT - 1].r = side_rgb.r;
                rgb_led_chyt3810[CHYT3810_LED_COUNT - 1].g = side_rgb.g;
                rgb_led_chyt3810[CHYT3810_LED_COUNT - 1].b = side_rgb.b;
                for (uint8_t i = CHYT3810_LED_COUNT - 2; i > 0; i--) {
                    side_rgb_matrix_config_temp.hsv.h =
                        side_qcyclesub8(side_rgb_matrix_config_temp.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);
                    side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
                    rgb_led_chyt3810[i].r = side_rgb.r;
                    rgb_led_chyt3810[i].g = side_rgb.g;
                    rgb_led_chyt3810[i].b = side_rgb.b;
                }
                side_rgb_matrix_config_temp.hsv.h =
                    side_qcyclesub8(side_rgb_matrix_config_temp.hsv.h, SIDE_RGB_MATRIX_HUE_STEP);
                side_rgb = hsv_to_rgb_nocie(side_rgb_matrix_config_temp.hsv);
                rgb_led_chyt3810[0].r = side_rgb.r;
                rgb_led_chyt3810[0].g = side_rgb.g;
                rgb_led_chyt3810[0].b = side_rgb.b;
#endif
                chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
            }
            break;

        default:
            break;
    }
#endif /* !SIDE_LED_USE_RGB_MATRIX */
}

void housekeeping_task_user(void)
{
#ifdef SIDE_LED_VDD
    bool locked = side_rgb_state_lock();
    if (!locked) {
        return;
    }

    if (side_rgb_factory_test_apply()) {
        side_rgb_state_unlock(locked);
        return;
    }

#ifdef SIDE_LED_USE_RGB_MATRIX
    {
        side_rgb_matrix_mode_Task();
        chyt3810_setleds(&rgb_led_chyt3810[0], CHYT3810_LED_COUNT);
        eeconfig_flush_side_rgb_matrix_task(1000);
    }
#else
    static uint32_t flush_time = 0;
    uint32_t now = timer_read32();

    if (flush_time == 0) {
        flush_time = now;
    }

    if ((flush_time &&
         timer_elapsed32(flush_time) >=
             SIDE_RGB_MATRIX_LED_FLUSH_LIMIT)) // && (side_rgb_matrix_config.enable == 1) && (side_rgb_matrix_config.flags == SIDE_LED_FLAG_ALL))
    {
        flush_time = now;
        side_rgb_matrix_mode_Task();
    }
    eeconfig_flush_side_rgb_matrix_task(1000);
#endif /* SIDE_LED_USE_RGB_MATRIX */
    side_rgb_state_unlock(locked);
#endif /* SIDE_LED_VDD */
}

#ifdef SIDE_LED_USE_RGB_MATRIX
/* Override chyt3810_setleds to route side LED data through SNLED27351 via rgb_matrix */
void chyt3810_setleds(LED_TYPE *ledarray, uint16_t leds)
{
    for (uint8_t i = 0; i < leds; i++) {
        rgb_matrix_set_color(SIDE_RGB_INDEX + i, ledarray[i].r, ledarray[i].g, ledarray[i].b);
    }
}
#endif /* SIDE_LED_USE_RGB_MATRIX */

void side_rgb_matrix_get_value(uint8_t *data)
{
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);

    switch (*value_id) {
        case id_qmk_rgb_matrix_brightness: {
            value_data[0] = ((uint16_t)side_rgb_matrix_get_val() * UINT8_MAX) / SIDE_RGB_MATRIX_DEFAULT_VAL;
            break;
        }
        case id_qmk_rgb_matrix_effect: {
            value_data[0] = side_rgb_matrix_config.enable ? side_rgb_matrix_get_mode() : 0;
            break;
        }
        case id_qmk_rgb_matrix_effect_speed: {
            value_data[0] = side_rgb_matrix_get_speed();
            break;
        }
        case id_qmk_rgb_matrix_color: {
            value_data[0] = side_rgb_matrix_get_hue();
            value_data[1] = side_rgb_matrix_get_sat();
            break;
        }
    }
}

void side_rgb_matrix_set_value(uint8_t *data)
{
    uint8_t *value_id = &(data[0]);
    uint8_t *value_data = &(data[1]);

    if (side_rgb_factory_test_active()) {
        return;
    }

    switch (*value_id) {
        case id_qmk_rgb_matrix_brightness: {
            side_rgb_matrix_sethsv_noeeprom(side_rgb_matrix_get_hue(), side_rgb_matrix_get_sat(),
                                            scale8(value_data[0], SIDE_RGB_MATRIX_DEFAULT_VAL));
            break;
        }
        case id_qmk_rgb_matrix_effect: {
            side_rgb_matrix_mode_noeeprom(value_data[0]);
            break;
        }
        case id_qmk_rgb_matrix_effect_speed: {
            side_rgb_matrix_set_speed_noeeprom(value_data[0]);
            break;
        }
        case id_qmk_rgb_matrix_color: {
            side_rgb_matrix_sethsv_noeeprom(value_data[0], value_data[1], side_rgb_matrix_get_val());
            break;
        }
    }
}

void side_rgb_matrix_save(void)
{
    eeconfig_flush_side_rgb_matrix(true);
}

void side_rgb_matrix_command(uint8_t *data, uint8_t length)
{
    (void)length;
    uint8_t *command_id = &(data[0]);
    uint8_t *value_id_and_data = &(data[2]);
    bool locked = side_rgb_state_lock();

    if (!locked) {
        *command_id = id_unhandled;
        return;
    }

    switch (*command_id) {
        case id_custom_set_value: {
            side_rgb_matrix_set_value(value_id_and_data);
            eeconfig_flag_side_rgb_matrix(true);
            break;
        }
        case id_custom_get_value: {
            side_rgb_matrix_get_value(value_id_and_data);
            break;
        }
        case id_custom_save: {
            side_rgb_matrix_save();
            break;
        }
        default: {
            *command_id = id_unhandled;
            break;
        }
    }

    side_rgb_state_unlock(locked);
}
