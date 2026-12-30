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


#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "hpm_gpio_regs.h"

typedef struct {
    uint32_t io_fun_ctrl;
    uint32_t io_pad_index;
    GPIO_Type *ptr;
    uint32_t io_port_index;
    uint32_t io_pin_index;
} gpio_pin_t;

enum dip_3pos_effect { DIP_REPORT_RATE = 1, DIP_PROFILE, DIP_FUNC_MAX };

typedef struct {
    uint8_t state_old;
    uint32_t timer;
    bool debounce_active;
    uint16_t debounce_time_ms;
    uint8_t (*dip_sw_state_cb)(void);
} dip_switch_state_t;

void gpio_pin_output_init(gpio_pin_t pin, uint8_t sta);
void gpio_pin_input_init(gpio_pin_t pin);
void gpio_state_set(gpio_pin_t pin, uint8_t sta);
uint8_t gpio_state_read(gpio_pin_t pin);
void usr_dip_sw_init(void);
uint8_t get_layer_dip_sw_state(void);
uint8_t get_dip_state_debounce(dip_switch_state_t *state);
void dip_layer_set_task(void);
void dip_layer_init(void);

#ifdef DIP_3POS_FUNC_ENABLE
void dip_3pos_func_init(void);
void dip_3pos_func_reset(void);
uint8_t get_3pos_dip_sw_state(void);
void dip_3pos_func_hid_rx(uint8_t *data, uint8_t length);
#endif

/* Always available - returns DIP_PROFILE when DIP_3POS_FUNC_ENABLE is not defined */
uint8_t dip_3pos_func_val_get(void);
