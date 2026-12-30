/*
 * Copyright (c) HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "hpm_soc.h"
#include "boot_flag.h"
#include "hpm_ppor_drv.h"

#define BOOT_IN_MAGIC (0x48504D4F)

static uint32_t *boot_flag = (uint32_t *)HPM_PGPR0;

void bootflag_set_bootmode(void)
{
    *boot_flag = BOOT_IN_MAGIC;
}

void bootflag_clear_bootmode(void)
{
    *boot_flag = 0;
}

bool bootflag_get_bootmode(void)
{
    return (*boot_flag == BOOT_IN_MAGIC) ? true : false;
}

void soft_reset_keyboard(void)
{
    bootflag_clear_bootmode();
    ppor_sw_reset(HPM_PPOR, 10);
}

void reset_keyboard(void)
{
    bootflag_set_bootmode();
    ppor_sw_reset(HPM_PPOR, 10);
}
