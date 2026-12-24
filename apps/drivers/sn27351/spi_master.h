/* Copyright 2020 Nick Brassel (tzarc)
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "hpm_gpio_drv.h"
#include "hpm_gpio_regs.h"

typedef struct {
    uint32_t io_fun_ctrl;
    uint32_t io_pad_index;
    GPIO_Type *ptr;
    uint32_t io_port_index;
    uint32_t io_pin_index;
} gpio_pin_t;

//typedef struct{
//   uint32_t io_fun_ctrl;
//   uint32_t io_pad_index;
//   GPIO_Type *ptr;
//   uint32_t io_port_index;
//   uint32_t io_pin_index;
//}hpm_usr_pin_t;

//typedef uint32_t pin_t;
typedef void (*spi_cs_set_cb_t)(uint8_t sta);

#define NO_PIN      0xff

typedef int16_t spi_status_t;

#define SPI_STATUS_SUCCESS (0)
#define SPI_STATUS_ERROR (-1)
#define SPI_STATUS_TIMEOUT (-2)

#define SPI_TIMEOUT_IMMEDIATE (0)
#define SPI_TIMEOUT_INFINITE (0xFFFF)

#ifdef __cplusplus
extern "C" {
#endif
void spi_dma_irq_handler(void);
void spi_cs_set(gpio_pin_t pin, uint8_t sta);
void spi_init(void);

bool spi_start(gpio_pin_t cs_pin);

spi_status_t spi_transmit(const uint8_t *data, uint16_t length);
spi_status_t spi_transmit_chyt3810(const uint8_t *data, uint16_t length);
spi_status_t spi_transmit_chyt6028(const uint8_t *data, uint16_t length);

void spi_stop(void);
#ifdef __cplusplus
}
#endif
