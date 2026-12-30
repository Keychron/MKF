/*
 * Copyright (c) 2023 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __KB_H__
#define __KB_H__

#include "config.h"
#include "keycode.h"
#include "linear.h"
#include "encoder.h"
#include "rgb_matrix_types.h"

/* Placeholder macros (may already be defined in keyboard config header) */
#ifndef XXXX
#define XXXX KC_NO
#endif
#ifndef NLED
#define NLED NO_LED
#endif
#ifndef NCFG
#define NCFG KCFG_NO
#endif

// clang-format off

/* Use configured KEYMAP and LEDMAP macros from keyboard config */
#define KEYMAP(...) KB_KEYMAP(__VA_ARGS__)
#define LEDMAP(...) KB_LEDMAP(__VA_ARGS__)

#endif /* __KB_H__ */