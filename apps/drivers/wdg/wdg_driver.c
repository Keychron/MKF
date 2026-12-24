/*
 * Copyright (c) 2023-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "hpm_ewdg_drv.h"
#include "wdg_driver.h"
#include "log.h"

/***********************************************************************************
 *
 *  Definitions
 *
 **********************************************************************************/
#define RESET_SOURCE_WDG0 (1UL << 16)
#define RESET_SOURCE_WDG1 (1UL << 17)
#define RESET_SOURCE_WDG2 (1UL << 18)
#define RESET_SOURCE_WDG3 (1UL << 19)
#define RESET_SOURCE_WDG4 (1UL << 20)

#define EWDG_CNT_CLK_FREQ 32768UL

/***********************************************************************************
 *
 *  Prototypes
 *
 **********************************************************************************/

SDK_DECLARE_EXT_ISR_M(IRQn_EWDG0, ewdg_isr);

/***********************************************************************************
 *
 *  Variables
 *
 **********************************************************************************/
static volatile bool has_interrupt;

void ewdg_reset_init(uint16_t wtime)
{
    ewdg_config_t config;
    ewdg_get_default_config(HPM_EWDG0, &config);

    config.enable_watchdog = true;
    config.int_rst_config.enable_timeout_reset = true;
    config.ctrl_config.use_lowlevel_timeout = false;
    uint32_t ewdg_src_clk_freq = EWDG_CNT_CLK_FREQ;
    config.ctrl_config.cnt_clk_sel = ewdg_cnt_clk_src_ext_osc_clk;

    /* Set the EWDG reset timeout to 1 second */
    config.cnt_src_freq = ewdg_src_clk_freq;
    config.ctrl_config.timeout_reset_us = 1000UL * wtime;

    /* Initialize the WDG */
    hpm_stat_t status = ewdg_init(HPM_EWDG0, &config);
    if (status != status_success) {
        LOG_RW(" EWDG initialization failed, error_code=%d\n", status);
    }
    ewdg_refresh(HPM_EWDG0);
}

void ewdg_window_init(void)
{
    ewdg_config_t config;
    ewdg_get_default_config(HPM_EWDG0, &config);

    /* Enable EWDG */
    config.enable_watchdog = true;
    /* Enable EWDG Timeout Reset */
    config.int_rst_config.enable_timeout_reset = true;
    config.int_rst_config.enable_refresh_violation_reset = true;
    config.int_rst_config.enable_refresh_unlock_fail_reset = true;
    config.ctrl_config.use_lowlevel_timeout = false;
    /* Set EWDG Count clock source to OSC32 */
    config.ctrl_config.cnt_clk_sel = ewdg_cnt_clk_src_ext_osc_clk;

    /** The EWDG window works in the following manner:
     *  - start = window_lower_limit
     *  - end = window_lower_limit + window_upper_limit
     *
     *  In the example, the allowed EWDG service window is [1/2, 1] EWDG timeout interval
     *
     */
    config.ctrl_config.enable_window_mode = true;
    config.ctrl_config.window_lower_limit = ewdg_window_lower_timeout_period_8_div_16;
    config.ctrl_config.window_upper_limit = ewdg_window_upper_timeout_period_8_div_16;

    /* Set the EWDG reset timeout to 101ms */
    uint32_t ewdg_src_clk_freq = EWDG_CNT_CLK_FREQ;

    config.cnt_src_freq = ewdg_src_clk_freq;
    /* EWDG reset timeout interval = 100us */
    config.ctrl_config.timeout_reset_us = 100UL * 1000UL;

    /* Initialize the WDG */
    hpm_stat_t status = ewdg_init(HPM_EWDG0, &config);
    if (status != status_success) {
        LOG_RW(" EWDG initialization failed, error_code=%d\n", status);
    }
    ewdg_refresh(HPM_EWDG0);
}

void ewdg_interrupt_init(void)
{
    uint32_t ewdg_src_clk_freq = EWDG_CNT_CLK_FREQ;
    ewdg_config_t config;
    hpm_stat_t status;
    ewdg_get_default_config(HPM_EWDG0, &config);
    /* Enable EWDG */
    config.enable_watchdog = true;
    config.ctrl_config.use_lowlevel_timeout = false;
    /* Enable EWDG Timeout interrupt */
    config.int_rst_config.enable_timeout_interrupt = true;
    /* Enable EWDG Timeout Reset */
    config.int_rst_config.enable_timeout_reset = true;
    /* Set EWDG Count clock source to OSC32 */
    config.ctrl_config.cnt_clk_sel = ewdg_cnt_clk_src_ext_osc_clk;

    /* Set the EWDG timeout interrupt interval to 100ms
     * Set the EWDG timeout reset interval to 101ms
     */
    config.cnt_src_freq = ewdg_src_clk_freq;
    config.ctrl_config.timeout_reset_us = 101UL * 1000UL;
    config.ctrl_config.timeout_interrupt_us = 100UL * 1000UL;

    /* Initialize the EWDG */
    status = ewdg_init(HPM_EWDG0, &config);
    if (status != status_success) {
        LOG_RW(" EWDG initialization failed, error_code=%d\n", status);
        return;
    }

#if defined(EWDG_TIMEOUT_INTERRUPT_REQUIRE_EDGE_TRIGGER) && (EWDG_TIMEOUT_INTERRUPT_REQUIRE_EDGE_TRIGGER == 1)
    __plic_enable_irq_edge_trigger(HPM_PLIC_BASE, IRQn_EWDG0);
#endif
    intc_m_enable_irq_with_priority(IRQn_EWDG0, 1);
    /* Service EWDG */
    ewdg_refresh(HPM_EWDG0);
}

void wdg_refresh(void)
{
    ewdg_refresh(HPM_EWDG0);
}

void ewdg_isr(void)
{
    uint32_t ewdg_stat = ewdg_get_status_flags(HPM_EWDG0);
    has_interrupt = true;
    if ((ewdg_stat & EWDG_INT_TIMEOUT) != 0) {
        ewdg_refresh(HPM_EWDG0);
    }
    ewdg_clear_status_flags(HPM_EWDG0, ewdg_stat);
}

#include "hpm_ppor_drv.h"

void sw_rst(void)
{
    ppor_sw_reset(HPM_PPOR, 10);
}

void wdg_disable(void)
{
    ewdg_disable(HPM_EWDG0);
}
