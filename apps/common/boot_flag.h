/*
 * Copyright (c) HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BOOT_FLAG_H
#define __BOOT_FLAG_H

void bootflag_set_bootmode(void);

void bootflag_clear_bootmode(void);

bool bootflag_get_bootmode(void);

#endif