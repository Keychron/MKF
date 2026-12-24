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

/*
 * The CHYT3810 datasheets define T1H 900ns, T0H 350ns, T1L 350ns, T0L 900ns. Hence, by default, these
 * are chosen to be conservative and avoid problems rather than for maximum throughput; in the code,
 * this is done by default using a CHYT3810_TIMING parameter that accounts for the whole window (1250ns)
 * and defining T1H and T0H; T1L and T0L are obtained by subtracting their low counterparts from the window.
 *
 * However, there are certain "CHYT3810"-like LEDs, like the SK6812s, which work in a similar
 * communication topology but use different timings for the window and the T1L, T1H, T0L and T0H.
 * This means that, albeit the same driver being applicable, the timings must be adapted.
 */

#ifndef CHYT3810_TIMING
#define CHYT3810_TIMING 900 //1250
#endif

#ifndef CHYT3810_T1H
#define CHYT3810_T1H 600 //900 // Width of a 1 bit in ns
#endif

#ifndef CHYT3810_T1L
#define CHYT3810_T1L (CHYT3810_TIMING - CHYT3810_T1H) // Width of a 1 bit in ns
#endif

#ifndef CHYT3810_T0H
#define CHYT3810_T0H 300 //350 // Width of a 0 bit in ns
#endif

#ifndef CHYT3810_T0L
#define CHYT3810_T0L (CHYT3810_TIMING - CHYT3810_T0H) // Width of a 0 bit in ns
#endif

#define BYTES_FOR_LED_BYTE 4
#ifdef RGBW
#define CHYT3810_CHANNELS 4
#else
#define CHYT3810_CHANNELS 3
#endif
#define BYTES_FOR_LED (BYTES_FOR_LED_BYTE * CHYT3810_CHANNELS)
#define DATA_SIZE (BYTES_FOR_LED * CHYT3810_LED_COUNT)
#define RESET_SIZE (1000 * CHYT3810_TRST_US / (2 * CHYT3810_TIMING))
#define PREAMBLE_SIZE 4

/*
 * Older CHYT3810s can handle a reset time (TRST) of 50us, but recent
 * component revisions require a minimum of 280us.
 */
#if !defined(CHYT3810_TRST_US)
#define CHYT3810_TRST_US 280
#endif

#if defined(RGBLED_NUM)
#define CHYT3810_LED_COUNT RGBLED_NUM
//#elif defined(RGB_MATRIX_LED_COUNT)
//#    define CHYT3810_LED_COUNT RGB_MATRIX_LED_COUNT
#endif

/* User Interface
 *
 * Input:
 *         ledarray:           An array of GRB data describing the LED colors
 *         number_of_leds:     The number of LEDs to write
 *
 * The functions will perform the following actions:
 *         - Set the data-out pin as output
 *         - Send out the LED data
 *         - Wait 50us to reset the LEDs
 */
void chyt3810_init(void);
void chyt3810_setleds(LED_TYPE *ledarray, uint16_t number_of_leds);
