/*
 * Copyright 2018 Jack Humbert <jack.humb@gmail.com>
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

#ifndef __ENCODER_H__
#define __ENCODER_H__

#include <stdint.h>
#include <stdbool.h>

#include "config.h"

#define ENCODER_DIRECTION_FLIP

#ifndef ENCODER_DIRECTION_FLIP
#define ENCODER_CLOCKWISE true
#define ENCODER_COUNTER_CLOCKWISE false
#else
#define ENCODER_CLOCKWISE false
#define ENCODER_COUNTER_CLOCKWISE true
#endif

#ifndef NUM_ENCODERS
#define NUM_ENCODERS 0
#endif

#ifndef ENCODER_RESOLUTION
#define ENCODER_RESOLUTION 4
#endif

#define ENCODER_CCW_CW(ccw, cw) \
    {                           \
        (ccw),(cw),             \
    }

#if (NUM_ENCODERS > 0)
extern bool debug_encoder_print;

extern void encoder_init(void);
extern bool encoder_task(void);
#endif /* NUM_ENCODERS > 0 */

#endif
