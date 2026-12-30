/* Copyright 2025 @ Keychron (https://www.keychron.com)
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

#include <stdbool.h>
#include <stdint.h>
#include "config.h"
#include "hpm_soc.h"
#include "hpm_gpio_drv.h"
#include "hall_driver.h"
#include "usr_gpio.h"
#include "eeconfig.h"
#include "eeprom.h"
#include "interface.h"
#include "raw_config.h"
#include "timer.h"
#include "log.h"

#ifdef DIP_3POS_FUNC_ENABLE
#define DIP_STATE_GET_CMD  0x0F
#define DIP_STATE_SET_CMD  0x10
#define CAP_3DIP           0b00000011

static uint8_t dip_func_val = DIP_REPORT_RATE;
#endif

#ifdef DIP_SW_PINS
static gpio_pin_t dip_sw_gpio_pins[] = DIP_SW_PINS; //pin1-0  pin4-1
#endif

void gpio_pin_output_init(gpio_pin_t pin, uint8_t sta)
{
    HPM_IOC->PAD[pin.io_pad_index].FUNC_CTL = pin.io_fun_ctrl;
    gpio_set_pin_output(pin.ptr, pin.io_port_index, pin.io_pin_index);
    gpio_write_pin_extra(pin.io_port_index, pin.io_pin_index, sta);
    gpio_write_pin(pin.ptr, pin.io_port_index, pin.io_pin_index, sta);
}

void gpio_pin_input_init(gpio_pin_t pin)
{

    uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);
    HPM_IOC->PAD[pin.io_pad_index].FUNC_CTL = pin.io_fun_ctrl;
    gpio_set_pin_input(pin.ptr, pin.io_port_index, pin.io_pin_index);
    HPM_IOC->PAD[pin.io_pad_index].PAD_CTL = pad_ctl;
}

void gpio_state_set(gpio_pin_t pin, uint8_t sta)
{
    gpio_write_pin_extra(pin.io_port_index, pin.io_pin_index, sta);
    gpio_write_pin(pin.ptr, pin.io_port_index, pin.io_pin_index, sta);
}

uint8_t gpio_state_read(gpio_pin_t pin)
{
    return gpio_read_pin(pin.ptr, pin.io_port_index, pin.io_pin_index);
}

void usr_dip_sw_init(void)
{
#ifdef DIP_SW_PINS
#ifdef KB_DIP_SW_PY_PIOC_INIT
    KB_DIP_SW_PY_PIOC_INIT();
#endif
    uint8_t i;
    for (i = 0; i < sizeof(dip_sw_gpio_pins) / sizeof(gpio_pin_t); i++)
        gpio_pin_input_init(dip_sw_gpio_pins[i]);
#endif
}

#ifdef DIP_SW_PINS
/**
  return: 1-position1(pin1) 2-position2
*/
uint8_t get_layer_dip_sw_state(void)
{
    uint8_t dip_state_bit = 0;
    dip_state_bit = gpio_state_read(dip_sw_gpio_pins[0]);
    return dip_state_bit;
}
#endif

#ifdef DIP_3POS_FUNC_ENABLE
/**
  return: 1-position1(pin1) 2-position2 3-position3
*/
uint8_t get_3pos_dip_sw_state(void)
{
    uint8_t dip_state_bit = 0;
#ifdef DIP_SW_PINS
#ifdef DIP_2POS_FUNC_ENABLE
    dip_state_bit = gpio_state_read(dip_sw_gpio_pins[0]);
#elif defined(DIP_LAYER_ENABLE)
    dip_state_bit = (gpio_state_read(dip_sw_gpio_pins[2]) << 1) | gpio_state_read(dip_sw_gpio_pins[1]);
#else
    dip_state_bit = (gpio_state_read(dip_sw_gpio_pins[1]) << 1) | gpio_state_read(dip_sw_gpio_pins[0]);
#endif
#endif
#ifdef DIP_2POS_FUNC_ENABLE
    return dip_state_bit ? 2 : 1;
#else
    switch (dip_state_bit) {
        case 0:
            return DIP_3POS_RAW_0_STATE;
        case 1:
            return DIP_3POS_RAW_1_STATE;
        case 2:
            return DIP_3POS_RAW_2_STATE;
        case 3:
            return DIP_3POS_RAW_3_STATE;
        default:
            return 0xff;
    }
#endif
}
#endif

/**
  return: 0xff-no changed others-dip state(1,2,3)
*/
uint8_t get_dip_state_debounce(dip_switch_state_t *state)
{
    uint8_t dip_sw_state = state->dip_sw_state_cb();

    if (!state->debounce_active && dip_sw_state != state->state_old) {
        state->timer = timer_read32();
        state->debounce_active = true;
    }

    if (state->debounce_active) {
        uint32_t current_time = timer_read32();
        uint32_t elapsed_time = current_time - state->timer;

        if (current_time < state->timer) {
            elapsed_time = (UINT32_MAX - state->timer) + current_time + 1;
        }

        if (dip_sw_state == state->state_old) {
            state->debounce_active = false;
            return 0xFF;
        }

        if (elapsed_time >= state->debounce_time_ms) {
            state->state_old = dip_sw_state;
            state->debounce_active = false;
            LOG_RF("sw_val: %d\n\r", dip_sw_state);
            return dip_sw_state;
        }
    }
    return 0xFF;
}

#if defined(DIP_SW_PINS) && !defined(KB_DIP_SHARED_PROFILE_LAYER)
static dip_switch_state_t layer_switch_state = {0, 0, 0, 100, get_layer_dip_sw_state};
#endif

void dip_layer_set_task(void)
{
#if defined(DIP_SW_PINS) && !defined(KB_DIP_SHARED_PROFILE_LAYER)
    uint8_t dip_sta = 0;
    uint8_t layer_val = 0;
    dip_sta = get_dip_state_debounce(&layer_switch_state);
    if (dip_sta != 0xff) {
        switch (dip_sta) {
            case 0:
                layer_val = 0;
                break;
            case 1:
                layer_val = 1;
                break;
            default:
                break;
        }
        //       via_set_layout_options(layer_val);
        extern bool dip_switch_update_kb(uint8_t index, bool active);
        dip_switch_update_kb(0, layer_val);
    }
#endif
}

void dip_layer_init(void)
{
#if defined(DIP_SW_PINS) && !defined(KB_DIP_SHARED_PROFILE_LAYER)
    uint8_t dip_sta = 0;
    uint8_t layer_val = 0;
    dip_sta = get_layer_dip_sw_state();
    if (dip_sta != 0xff) {
        switch (dip_sta) {
            case 0:
                layer_val = 0;
                break;
            case 1:
                layer_val = 1;
                break;
            default:
                break;
        }
        extern bool dip_switch_update_kb(uint8_t index, bool active);
        dip_switch_update_kb(0, layer_val);
    }
#endif
}

#ifdef DIP_3POS_FUNC_ENABLE
void dip_state_update_interval(void)
{
    uint8_t data[HID_RAW_USAGE_IN_SIZE] = {0xa7, 0x0f, 0, 0, CAP_3DIP};
    data[5] = dip_func_val;
#ifdef KB_DIP_SHARED_PROFILE_LAYER
    (void)interface_raw_try_notify(data);
#else
    interface_raw_send(data, sizeof(data));
#endif
}

void dip_3pos_func_init(void)
{

    if (!eeconfig_is_enabled()) {
        eeconfig_init();
    }
    dip_func_val = eeprom_read_byte((uint8_t *)(EECONFIG_BASE_3DIP_FUNC));
#ifdef DIP_3POS_FIXED_PROFILE
    if (dip_func_val != DIP_PROFILE) {
        dip_func_val = DIP_PROFILE;
        eeprom_update_byte((uint8_t *)(EECONFIG_BASE_3DIP_FUNC), dip_func_val);
    }
#else
#ifdef DIP_3POS_DEFAULT_RATE
    if ((dip_func_val >= DIP_FUNC_MAX) || (dip_func_val < DIP_REPORT_RATE))
        dip_func_val = DIP_REPORT_RATE;
#else
    if ((dip_func_val >= DIP_FUNC_MAX) || (dip_func_val < DIP_REPORT_RATE))
        dip_func_val = DIP_PROFILE;
#endif
#endif
    dip_state_update_interval();
}

void dip_3pos_func_reset(void)
{
#if defined(DIP_3POS_DEFAULT_RATE) && !defined(DIP_3POS_FIXED_PROFILE)
    dip_func_val = DIP_REPORT_RATE;
#else
    dip_func_val = DIP_PROFILE;
#endif
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_3DIP_FUNC), dip_func_val);
    dip_state_update_interval();
}

static bool dip_3pos_func_get(uint8_t *data)
{
    LOG_RF("read dip val0:%d\n\r", dip_func_val);
    if ((dip_func_val >= DIP_FUNC_MAX) || (dip_func_val < DIP_REPORT_RATE))
        return false;
    LOG_RF("read dip val:%d\n\r", dip_func_val);
    data[1] = 0;
    data[2] = CAP_3DIP;
    data[3] = dip_func_val;
    return true;
}

uint8_t dip_3pos_func_val_get(void)
{
    return dip_func_val;
}

static bool dip_3pos_func_set(uint8_t *data)
{
#ifdef DIP_3POS_FIXED_PROFILE
    if (data[0] != DIP_PROFILE)
        return false;
#endif
    dip_func_val = data[0];
    if ((dip_func_val >= DIP_FUNC_MAX) || (dip_func_val < DIP_REPORT_RATE))
        return false;
    LOG_RF("set dip val:%d\n\r", dip_func_val);
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_3DIP_FUNC), dip_func_val);
    //    dip_state_update_interval();
    return true;
}

void dip_3pos_func_hid_rx(uint8_t *data, uint8_t length)
{
    (void)length;
    uint8_t cmd = data[1];
    bool success = true;

    switch (cmd) {
        case DIP_STATE_GET_CMD:
            success = dip_3pos_func_get(&data[2]);
            break;

        case DIP_STATE_SET_CMD:
            success = dip_3pos_func_set(&data[2]);
            break;
        default:
            data[0] = 0xFF;
            break;
    }
    data[2] = success ? 0 : 1;
}

#else /* !DIP_3POS_FUNC_ENABLE */

/* Provide default implementations when DIP_3POS_FUNC_ENABLE is not defined */
uint8_t dip_3pos_func_val_get(void)
{
    return DIP_PROFILE; /* Default to profile mode */
}

#endif /* DIP_3POS_FUNC_ENABLE */
