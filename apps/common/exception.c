/*
 * Copyright (c) HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "riscv/riscv_core.h"
#include "hpm_csr_regs.h"

static const char *mcause_str[] = {
    "Instruction address misaligned",
    "Instruction access fault",
    "Illegal instruction",
    "Breakpoint",
    "Load address misaligned",
    "Load access fault",
    "Store/AMO address misaligned",
    "Store/AMO access fault",
    "Environment call from U-mode",
    "Environment call from S-mode",
    "RSVD",
    "Environment call from M-mode",
    "Instruction page fault",
    "Load page fault",
    "RSVD",
    "Store/AMO page fault",
};

void exception_entry(uintptr_t *regs)
{
    uint32_t cause;
    uint32_t epc;
    uint32_t tval;

    (void)regs;

    printf("\r\n\r\n======== exception_entry ========\r\n");

    cause = read_csr(CSR_MCAUSE);
    printf("mcause : %08x (%s)\r\n", (int)cause, mcause_str[cause & 0xf]);
    epc = read_csr(CSR_MEPC);
    printf("mepc   : %08x\r\n", (int)epc);
    tval = read_csr(CSR_MTVAL);
    printf("mtval  : %08x\r\n", (int)tval);

    while (1)
        ;
}