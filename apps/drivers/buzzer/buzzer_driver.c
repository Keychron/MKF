/*
 * Copyright (c) 2021-2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define DBG_TAG "drv buzzer"

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "log.h"

#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_gptmr_drv.h"
#include "buzzer_driver.h"

#define BUZZER_GPTMR_BASE (HPM_GPTMR0)
#define BUZZER_GPTMR_CLOCK_NAME (clock_gptmr0)
#define BUZZER_GPTMR_CHANNEL (3)

static uint32_t buzzer_current_reload = 0;

static void buzzer_driver_pin_init(void)
{
    HPM_IOC->PAD[IOC_PAD_PB15].FUNC_CTL = IOC_PB15_FUNC_CTL_GPTMR0_COMP_3;
}

void buzzer_driver_init(void)
{
    buzzer_driver_pin_init();
}

/*freq:0~10000000*/
void buzzer_driver_set_freq(uint32_t freq)
{
    gptmr_channel_config_t config;
    uint32_t gptmr_freq;

    gptmr_channel_get_default_config(BUZZER_GPTMR_BASE, &config);
    gptmr_freq = clock_get_frequency(BUZZER_GPTMR_CLOCK_NAME);
    buzzer_current_reload = gptmr_freq / freq;
    config.reload = buzzer_current_reload;
    config.cmp_initial_polarity_high = false;
    gptmr_stop_counter(BUZZER_GPTMR_BASE, BUZZER_GPTMR_CHANNEL);
    gptmr_channel_config(BUZZER_GPTMR_BASE, BUZZER_GPTMR_CHANNEL, &config, false);
    gptmr_channel_reset_count(BUZZER_GPTMR_BASE, BUZZER_GPTMR_CHANNEL);
    gptmr_start_counter(BUZZER_GPTMR_BASE, BUZZER_GPTMR_CHANNEL);
}

/*duty:0~100*/
void buzzer_driver_set_duty(uint8_t duty)
{
    uint32_t cmp;
    if (duty >= 100) {
        cmp = buzzer_current_reload;
    } else if (duty == 0) {
        cmp = buzzer_current_reload + 1;
    } else {
        cmp = ((buzzer_current_reload * duty) / 100) + 1;
    }
    gptmr_update_cmp(BUZZER_GPTMR_BASE, BUZZER_GPTMR_CHANNEL, 0, cmp);
}
