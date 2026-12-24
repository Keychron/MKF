/*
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
#include "color.h"
#include "config.h"

#ifndef CHYT6028_TIMING
#define CHYT6028_TIMING 11250
#endif

#ifndef CHYT6028_T1H
#define CHYT6028_T1H 850
#endif

#ifndef CHYT6028_T1L
#define CHYT6028_T1L (CHYT6028_TIMING - CHYT6028_T1H)
#endif

#ifndef CHYT6028_T0H
#define CHYT6028_T0H 250
#endif

#ifndef CHYT6028_T0L
#define CHYT6028_T0L (CHYT6028_TIMING - CHYT6028_T0H)
#endif

#define BYTES_FOR_LED_BYTE 4
#ifdef RGBW
#define CHYT6028_CHANNELS 4
#else
#define CHYT6028_CHANNELS 3
#endif
#define BYTES_FOR_LED (BYTES_FOR_LED_BYTE * CHYT6028_CHANNELS)
#define DATA_SIZE (BYTES_FOR_LED * CHYT6028_LED_COUNT)
#define RESET_SIZE (1000 * CHYT6028_TRST_US / (2 * CHYT6028_TIMING))
#define PREAMBLE_SIZE 4

#if !defined(CHYT6028_TRST_US)
#define CHYT6028_TRST_US 280
#endif

#if defined(RGB_MATRIX_LED_COUNT)
#define CHYT6028_LED_COUNT RGB_MATRIX_LED_COUNT
#elif defined(RGBLED_NUM)
#define CHYT6028_LED_COUNT RGBLED_NUM
#endif

/* Hardware-level brightness limit (0-255). Applied unconditionally before
 * sending to the LED strip, regardless of EEPROM / VIA / animation state.
 * 128 = 50% max brightness. Adjust to meet board power budget. */
#ifndef CHYT6028_BRIGHTNESS_LIMIT
#define CHYT6028_BRIGHTNESS_LIMIT 128
#endif

void CHYT6028_setleds(LED_TYPE *ledarray, uint16_t number_of_leds);
void chyt6028_init(void);
void chyt6028_flush(void);
void chyt6028_setled(int i, uint8_t r, uint8_t g, uint8_t b);
void chyt6028_setled_all(uint8_t r, uint8_t g, uint8_t b);
void chyt6028_shutdown(void);
void chyt6028_exit_shutdown(void);
