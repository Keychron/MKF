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

#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "main.h"
#include "log.h"
#include "config.h"
#include "hpm_soc.h"
#include "hpm_gpio_drv.h"
#include "hpm_spi_drv.h"
#include "hpm_dmamux_drv.h"
#include "hpm_dmav2_drv.h"
#include "hpm_clock_drv.h"
#include "hall_driver.h"
#ifdef CHYT6028_DRIVER
#include "chyt6028_spi.h"
#else
#include "chyt_3810.h"
#endif
#include "spi_master.h"

#define APP_SPI_BASE HPM_SPI1
#define APP_SPI_CLK_NAME clock_spi1
#define APP_SPI_IRQ IRQn_SPI1
#define APP_SPI_SCLK_FREQ (6000000UL) // 6MHZ 1tick=160ns, 0:160*2=320ns, 11000000= 0xC0; 1:160*4= 640ns, 11110000=0xF0
#define APP_SPI_ADDR_LEN_IN_BYTES (1U)
#define APP_SPI_DATA_LEN_IN_BITS (8U)
#define APP_SPI_DATA_LEN_IN_BYTE (1U)
#define APP_SPI_RX_DMA HPM_DMA_SRC_SPI1_RX
#define APP_SPI_TX_DMA HPM_DMA_SRC_SPI1_TX

#define SPI_DMA HPM_HDMA
#define SPI_DMAMUX HPM_DMAMUX
#define SPI_TX_DMA_REQ HPM_DMA_SRC_SPI1_TX
#ifdef SNLED27351_DRIVER
#define SPI_TX_DMA_CH 11
#define APP_SPI_CLK_DIVIDER 168U
#define APP_SPI_TARGET_FREQ (3976006UL)
#define APP_SPI_CPOL spi_sclk_low_idle
#define APP_SPI_CPHA spi_sclk_sampling_odd_clk_edges
#elif defined(WB20144P_DRIVER)
#define SPI_TX_DMA_CH 0
#define APP_SPI_CLK_DIVIDER 56U
#define APP_SPI_TARGET_FREQ (11928571UL)
#define APP_SPI_CPOL spi_sclk_low_idle
#define APP_SPI_CPHA spi_sclk_sampling_even_clk_edges
#else
#define SPI_TX_DMA_CH 0
#define APP_SPI_CLK_DIVIDER 111U
#define APP_SPI_TARGET_FREQ (6006006UL)
#define APP_SPI_CPOL spi_sclk_high_idle
#define APP_SPI_CPHA spi_sclk_sampling_even_clk_edges
#endif
#define SPI_TX_DMAMUX_CH DMA_SOC_CHN_TO_DMAMUX_CHN(HPM_HDMA, SPI_TX_DMA_CH)
#define RGB_BIT 24

#define APP_SPI2_CLK_NAME clock_spi2
#define SPI2_TX_DMA_REQ HPM_DMA_SRC_SPI2_TX
#define SPI2_TX_DMA_CH 10
#define SPI2_TX_DMAMUX_CH DMA_SOC_CHN_TO_DMAMUX_CHN(HPM_HDMA, SPI2_TX_DMA_CH)

static uint8_t send_buff[(RGB_BIT * RGB_MATRIX_LED_COUNT) + 1] = {0};
#ifdef CHYT6028_DRIVER
static uint8_t send_6028_buff[PREAMBLE_SIZE + DATA_SIZE + RESET_SIZE] = {0};
#elif defined(SIDE_LED_VDD)
//static uint8_t send_3810_buff[CHYT3810_LED_COUNT * 30];
static uint8_t send_3810_buff[PREAMBLE_SIZE + DATA_SIZE + RESET_SIZE] = {0};
#endif

// Completion flag for each SPI DMA transmit channel.
static volatile bool spi1_dma_transfer_complete = false;
static volatile bool spi2_dma_transfer_complete = false;

static gpio_pin_t currentSlavePin = {0, 0, 0, 0, NO_PIN};
void spi_stop(void);

void spi_cs_set(gpio_pin_t pin, uint8_t sta)
{
    HPM_IOC->PAD[pin.io_pad_index].FUNC_CTL = pin.io_fun_ctrl;
    gpio_set_pin_output(pin.ptr, pin.io_port_index, pin.io_pin_index);
    gpio_write_pin_extra(pin.io_port_index, pin.io_pin_index, sta);
    gpio_write_pin(pin.ptr, pin.io_port_index, pin.io_pin_index, sta); //spi cs disable
}

static void spi_pin_init(void)
{
    // RGB MOSI PA29
    HPM_IOC->PAD[IOC_PAD_PA29].FUNC_CTL = IOC_PA29_FUNC_CTL_SPI1_MOSI;
    // RGB SCK PA27
    HPM_IOC->PAD[IOC_PAD_PA27].FUNC_CTL = IOC_PA27_FUNC_CTL_SPI1_SCLK;
    //    HPM_IOC->PAD[IOC_PAD_PA26].FUNC_CTL = IOC_PA26_FUNC_CTL_SPI1_CS_0;

    /* PA23 (SPI2 MOSI) and PA22 (side-LED VDD) are auxiliary pins used only
     * by the SPI2 LED-strip drivers.  Do not claim them for SPI1-only
     * keyboards such as V4/V12, where they may be regular GPIOs. */
#if !defined(KB_SPI_AUX_PINS_DISABLE) && (defined(CHYT6028_DRIVER) || defined(SIDE_LED_VDD))
    HPM_IOC->PAD[IOC_PAD_PA23].FUNC_CTL = IOC_PA23_FUNC_CTL_SPI2_MOSI;
#ifndef SN3734_DRIVER
    // LED VDD
    HPM_IOC->PAD[IOC_PAD_PA22].FUNC_CTL = IOC_PA22_FUNC_CTL_GPIO_A_22;
    gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOA, 22);
#ifdef CHYT6028_DRIVER
    gpio_write_pin_extra(GPIO_DO_GPIOA, 22, 0);
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 22, 0);
#else
    gpio_write_pin_extra(GPIO_DO_GPIOA, 22, 1);
    gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOA, 22, 1);
#endif
#endif
#endif
}

/**
 * @brief Handle SPI DMA completion and error status.
 * 
 * The SPI and Hall drivers share the HDMA interrupt vector.
 * The vector is registered by the Hall driver.
 * Its ISR calls this function to service the SPI channels.
 */
void spi_dma_irq_handler(void)
{
    // Check SPI1 transmit DMA status.
    hpm_stat_t stat1 = dma_check_transfer_status(SPI_DMA, SPI_TX_DMA_CH);
    if (stat1 & DMA_CHANNEL_STATUS_TC) {
        spi1_dma_transfer_complete = true;
        LOG_W("SPI1 DMA transfer complete\r\n");
    } else if (stat1 & DMA_CHANNEL_STATUS_ERROR) {
        LOG_E("SPI1 DMA error!\r\n");
    } else if (stat1 & DMA_CHANNEL_STATUS_ABORT) {
        LOG_E("SPI1 DMA abort!\r\n");
    }

    // Check SPI2 transmit DMA status.
    hpm_stat_t stat2 = dma_check_transfer_status(SPI_DMA, SPI2_TX_DMA_CH);
    if (stat2 & DMA_CHANNEL_STATUS_TC) {
        spi2_dma_transfer_complete = true;
        LOG_W("SPI2 DMA transfer complete\r\n");
    } else if (stat2 & DMA_CHANNEL_STATUS_ERROR) {
        LOG_E("SPI2 DMA error!\r\n");
    } else if (stat2 & DMA_CHANNEL_STATUS_ABORT) {
        LOG_E("SPI2 DMA abort!\r\n");
    }
}

static hpm_stat_t sn3734_driver_trigger_dma(DMA_Type *dma_ptr, uint8_t ch_num, SPI_Type *spi_ptr, uint32_t src,
                                            uint8_t data_width, uint32_t size)
{
    dma_handshake_config_t config;

    dma_default_handshake_config(dma_ptr, &config);
    config.ch_index = ch_num;
    config.dst = (uint32_t)&spi_ptr->DATA;
    config.dst_fixed = true;
    config.src = src;
    config.src_fixed = false;
    config.data_width = data_width;
    config.size_in_byte = size;
    config.interrupt_mask = DMA_INTERRUPT_MASK_NONE; // Leave all DMA interrupt sources unmasked.

    return dma_setup_handshake(dma_ptr, &config, true);
}

static void spi_config_init(void)
{
    spi_timing_config_t timing_config = {0};
    spi_format_config_t format_config = {0};
    uint32_t spi_clcok;
    /**************************sn27351********************************/
    // GRB DATA, spi
    clock_add_to_group(APP_SPI_CLK_NAME, 0);
    clock_set_source_divider(APP_SPI_CLK_NAME, clk_src_pll1_clk1, APP_SPI_CLK_DIVIDER);
    spi_clcok = clock_get_frequency(APP_SPI_CLK_NAME);

    /* set SPI sclk frequency for master */
    spi_master_get_default_timing_config(&timing_config);
    timing_config.master_config.clk_src_freq_in_hz = spi_clcok;
    timing_config.master_config.sclk_freq_in_hz = APP_SPI_TARGET_FREQ;

    KBD_ASSERT_EQUAL_FUNC(status_success, spi_master_timing_init(HPM_SPI1, &timing_config));

    /* set SPI format config for master */
    spi_master_get_default_format_config(&format_config);
    format_config.master_config.addr_len_in_bytes = APP_SPI_ADDR_LEN_IN_BYTES;
    format_config.common_config.data_len_in_bits = APP_SPI_DATA_LEN_IN_BITS;
    format_config.common_config.data_merge = false;
    format_config.common_config.mosi_bidir = false;
    format_config.common_config.lsb = false;
    format_config.common_config.mode = spi_master_mode;
    format_config.common_config.cpol = APP_SPI_CPOL;
    format_config.common_config.cpha = APP_SPI_CPHA;
    spi_format_init(HPM_SPI1, &format_config);

    memset(send_buff, 0, sizeof(send_buff));
    // Configure the SPI1 transmit DMA channel.
    dma_channel_config_t dma_config = {0};
    dma_default_channel_config(HPM_HDMA, &dma_config);
    dma_config.priority = DMA_CHANNEL_PRIORITY_LOW;            /* Low priority. */
    dma_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T; /* One transfer per burst. */
    dma_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;           /* Read the source without a handshake. */
    dma_config.dst_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;        /* Use a handshake for writes to the destination. */
    dma_config.src_width = DMA_TRANSFER_WIDTH_BYTE;            /* 8-bit source transfers. */
    dma_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;            /* 8-bit destination transfers. */
    dma_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;  /* Increment the source address. */
    dma_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;      /* Keep the destination address fixed. */
    dma_config.interrupt_mask = DMA_INTERRUPT_MASK_NONE;       // Leave all DMA interrupt sources unmasked.
    dma_config.src_addr =
        core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_buff); /* Start at the transmit buffer. */
    dma_config.dst_addr = (uint32_t)&HPM_SPI1->DATA;                   /* Write to the SPI data register. */
    dma_config.linked_ptr = 0;                                         /* No linked DMA descriptor. */
    dma_config.size_in_byte = sizeof(send_buff);                       /* Total transfer size in bytes. */
#ifdef DMA_MGR_HAS_INFINITE_LOOP
    dma_config.en_infiniteloop = false; /* Disable infinite looping. */
#endif
#ifdef DMA_MGR_HAS_HANDSHAKE_OPT
    dma_config.handshake_opt = DMA_HANDSHAKE_OPT_ONE_BURST; /* Transfer one burst per handshake. */
#endif
#ifdef DMA_MGR_HAS_BURST_OPT
    dma_config.burst_opt = DMA_SRC_BURST_OPT_STANDAND_SIZE; /* Use the configured burst size. */
#endif
    KBD_ASSERT_EQUAL_FUNC(status_success, dma_setup_channel(SPI_DMA, SPI_TX_DMA_CH, &dma_config, false));

    dma_enable_channel_interrupt(SPI_DMA, SPI_TX_DMA_CH, DMA_INTERRUPT_MASK_NONE);
    dmamux_config(SPI_DMAMUX, SPI_TX_DMAMUX_CH, SPI_TX_DMA_REQ, true);

/**************************chyt6028********************************/
#ifdef CHYT6028_DRIVER
    // GRB DATA, spi2
    clock_add_to_group(APP_SPI2_CLK_NAME, 0);
    clock_set_source_divider(APP_SPI2_CLK_NAME, clk_src_pll1_clk1, 191U); /* 666/191 = 3.49MHz */
    spi_clcok = clock_get_frequency(APP_SPI2_CLK_NAME);

    /* set SPI sclk frequency for master */
    spi_master_get_default_timing_config(&timing_config);
    timing_config.master_config.clk_src_freq_in_hz = spi_clcok;
    timing_config.master_config.sclk_freq_in_hz = (3600000UL);

    KBD_ASSERT_EQUAL_FUNC(status_success, spi_master_timing_init(HPM_SPI2, &timing_config));

    /* set SPI format config for master */
    spi_master_get_default_format_config(&format_config);
    format_config.master_config.addr_len_in_bytes = APP_SPI_ADDR_LEN_IN_BYTES;
    format_config.common_config.data_len_in_bits = APP_SPI_DATA_LEN_IN_BITS;
    format_config.common_config.data_merge = false;
    format_config.common_config.mosi_bidir = false;
    format_config.common_config.lsb = false;
    format_config.common_config.mode = spi_master_mode;
    format_config.common_config.cpol = spi_sclk_high_idle;
    format_config.common_config.cpha = spi_sclk_sampling_even_clk_edges;
    spi_format_init(HPM_SPI2, &format_config);

    // Configure the DMA channel.
    memset(send_6028_buff, 0, sizeof(send_6028_buff));
    dma_channel_config_t dma_config2 = {0};
    dma_default_channel_config(HPM_HDMA, &dma_config2);
    dma_config2.priority = DMA_CHANNEL_PRIORITY_LOW;
    dma_config2.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
    dma_config2.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
    dma_config2.dst_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
    dma_config2.src_width = DMA_TRANSFER_WIDTH_BYTE;
    dma_config2.dst_width = DMA_TRANSFER_WIDTH_BYTE;
    dma_config2.src_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
    dma_config2.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
    dma_config2.interrupt_mask = DMA_INTERRUPT_MASK_NONE;
    dma_config2.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_6028_buff);
    dma_config2.dst_addr = (uint32_t)&HPM_SPI2->DATA;
    dma_config2.linked_ptr = 0;
    dma_config2.size_in_byte = sizeof(send_6028_buff);
#ifdef DMA_MGR_HAS_INFINITE_LOOP
    dma_config2.en_infiniteloop = false;
#endif
#ifdef DMA_MGR_HAS_HANDSHAKE_OPT
    dma_config2.handshake_opt = DMA_HANDSHAKE_OPT_ONE_BURST;
#endif
#ifdef DMA_MGR_HAS_BURST_OPT
    dma_config2.burst_opt = DMA_SRC_BURST_OPT_STANDAND_SIZE;
#endif
    KBD_ASSERT_EQUAL_FUNC(status_success, dma_setup_channel(SPI_DMA, SPI2_TX_DMA_CH, &dma_config2, false));

    dma_enable_channel_interrupt(SPI_DMA, SPI2_TX_DMA_CH, DMA_INTERRUPT_MASK_NONE);
    dmamux_config(SPI_DMAMUX, SPI2_TX_DMAMUX_CH, HPM_DMA_SRC_SPI2_TX, true);

#elif defined(SIDE_LED_VDD)
    /**************************chyt3810********************************/
    // GRB DATA, spi2
    clock_add_to_group(APP_SPI2_CLK_NAME, 0);
    clock_set_source_divider(APP_SPI2_CLK_NAME, clk_src_pll1_clk1, 191U); /* 666/191 = 3.49MHz */
    spi_clcok = clock_get_frequency(APP_SPI2_CLK_NAME);

    /* set SPI sclk frequency for master */
    spi_master_get_default_timing_config(&timing_config);
    timing_config.master_config.clk_src_freq_in_hz = spi_clcok;
    timing_config.master_config.sclk_freq_in_hz = (3600000UL);

    KBD_ASSERT_EQUAL_FUNC(status_success, spi_master_timing_init(HPM_SPI2, &timing_config));

    /* set SPI format config for master */
    spi_master_get_default_format_config(&format_config);
    format_config.master_config.addr_len_in_bytes = APP_SPI_ADDR_LEN_IN_BYTES;
    format_config.common_config.data_len_in_bits = APP_SPI_DATA_LEN_IN_BITS;
    format_config.common_config.data_merge = false;
    format_config.common_config.mosi_bidir = false;
    format_config.common_config.lsb = false;
    format_config.common_config.mode = spi_master_mode;
    format_config.common_config.cpol = spi_sclk_high_idle;
    format_config.common_config.cpha = spi_sclk_sampling_even_clk_edges;
    spi_format_init(HPM_SPI2, &format_config);

    // Configure the DMA channel.
    memset(send_3810_buff, 0, sizeof(send_3810_buff));
    dma_channel_config_t dma_config2 = {0};
    dma_default_channel_config(HPM_HDMA, &dma_config2);
    dma_config2.priority = DMA_CHANNEL_PRIORITY_LOW;
    dma_config2.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
    dma_config2.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
    dma_config2.dst_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
    dma_config2.src_width = DMA_TRANSFER_WIDTH_BYTE;
    dma_config2.dst_width = DMA_TRANSFER_WIDTH_BYTE;
    dma_config2.src_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
    dma_config2.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
    dma_config2.interrupt_mask = DMA_INTERRUPT_MASK_NONE;
    dma_config2.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_3810_buff);
    dma_config2.dst_addr = (uint32_t)&HPM_SPI2->DATA;
    dma_config2.linked_ptr = 0;
    dma_config2.size_in_byte = sizeof(send_3810_buff);
#ifdef DMA_MGR_HAS_INFINITE_LOOP
    dma_config2.en_infiniteloop = false;
#endif
#ifdef DMA_MGR_HAS_HANDSHAKE_OPT
    dma_config2.handshake_opt = DMA_HANDSHAKE_OPT_ONE_BURST;
#endif
#ifdef DMA_MGR_HAS_BURST_OPT
    dma_config2.burst_opt = DMA_SRC_BURST_OPT_STANDAND_SIZE;
#endif
    KBD_ASSERT_EQUAL_FUNC(status_success, dma_setup_channel(SPI_DMA, SPI2_TX_DMA_CH, &dma_config2, false));

    dma_enable_channel_interrupt(SPI_DMA, SPI2_TX_DMA_CH, DMA_INTERRUPT_MASK_NONE);
    dmamux_config(SPI_DMAMUX, SPI2_TX_DMAMUX_CH, HPM_DMA_SRC_SPI2_TX, true);
#endif
    LOG_I("initialize\r\n");
}

void spi_init(void)
{
    static bool is_initialised = false;
    if (!is_initialised) {
        is_initialised = true;

        // Try releasing special pins for a short time
        spi_pin_init();
        spi_config_init();
        clock_cpu_delay_ms(10);
        spi_stop();
        currentSlavePin.io_pin_index = NO_PIN;
    }
}

bool spi_start(gpio_pin_t cs_pin)
{
    static uint32_t old_pin = NO_PIN;
    if (currentSlavePin.io_pin_index != NO_PIN || cs_pin.io_pin_index == NO_PIN) {
        return false;
    }
    if (currentSlavePin.io_pin_index != old_pin) {
        clock_cpu_delay_us(1);
    }
    old_pin = cs_pin.io_pin_index;
    currentSlavePin = cs_pin;
    spi_cs_set(cs_pin, 0);
    return true;
}

spi_status_t spi_transmit(const uint8_t *data, uint16_t length)
{
    uint32_t spi_tx_trans_count;
    uint32_t i;
    spi_control_config_t control_config = {0};
    spi_tx_trans_count = length;

    for (i = 0; i < length; i++) {
        send_buff[i] = data[i];
    }
    // Clear the completion flag before starting the transfer.
    spi1_dma_transfer_complete = false;

    spi_master_get_default_control_config(&control_config);
    control_config.master_config.cmd_enable = false;
    control_config.master_config.addr_enable = false;
    control_config.master_config.addr_phase_fmt = spi_address_phase_format_single_io_mode;
    control_config.common_config.tx_dma_enable = true;
    control_config.common_config.rx_dma_enable = false;
    control_config.common_config.trans_mode = spi_trans_write_only;
    control_config.common_config.data_phase_fmt = spi_single_io_mode;
    control_config.common_config.dummy_cnt = spi_dummy_count_1;

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          spi_setup_dma_transfer(HPM_SPI1, &control_config, NULL, NULL, spi_tx_trans_count, 1));

    //dma_enable_channel_interrupt(SPI_DMA, SPI_TX_DMA_CH, DMA_INTERRUPT_MASK_TERMINAL_COUNT | DMA_INTERRUPT_MASK_ERROR | DMA_INTERRUPT_MASK_ABORT);

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          sn3734_driver_trigger_dma(SPI_DMA, SPI_TX_DMA_CH, HPM_SPI1,
                                                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_buff),
                                                    DMA_TRANSFER_WIDTH_BYTE, spi_tx_trans_count));
#if 1
// Wait for DMA completion or timeout.
#ifdef WB20144P_DRIVER
    uint32_t timeout_us = 5000; /* Poll once per microsecond. */
    while (timeout_us > 0) {
        if (spi1_dma_transfer_complete || (dma_check_transfer_status(SPI_DMA, SPI_TX_DMA_CH) & DMA_CHANNEL_STATUS_TC)) {
            spi1_dma_transfer_complete = true;
            break;
        }
        clock_cpu_delay_us(1);
        timeout_us--;
    }
    if (timeout_us == 0) {
        LOG_W("SPI1 DMA transfer timeout\r\n");
    }
#else
    uint32_t timeout = 5; // Timeout in ThreadX ticks.
    while (!spi1_dma_transfer_complete && timeout > 0) {

        tx_thread_sleep(1);
        timeout--;
    }
    if (timeout == 0) {
        LOG_W("SPI1 DMA transfer timeout\r\n");
    }
#endif
#else
    tx_thread_sleep(1); // Allow one ThreadX tick for the transfer.
#endif
    /* DMA TC only means the TX FIFO was fed; the shift register may still be
     * sending the last byte(s). Wait for SPI idle so the caller's CS de-assert
     * cannot truncate the frame (bounded to avoid any hang). */
    uint32_t spi_drain = 2000;
    while (spi_is_active(HPM_SPI1) && spi_drain > 0) {
        spi_drain--;
    }
    spi_disable_tx_dma(HPM_SPI1);
    return SPI_STATUS_SUCCESS;
}

#if defined(SIDE_LED_VDD) && !defined(CHYT6028_DRIVER)
spi_status_t spi_transmit_chyt3810(const uint8_t *data, uint16_t length)
{
    uint32_t spi_tx_trans_count;
    uint32_t i;
    spi_control_config_t control_config = {0};
    spi_tx_trans_count = length;
    for (i = 0; i < length; i++) {
        send_3810_buff[i] = data[i];
    }

    // Clear the completion flag before starting the transfer.
    spi2_dma_transfer_complete = false;

    spi_master_get_default_control_config(&control_config);
    control_config.master_config.cmd_enable = false;
    control_config.master_config.addr_enable = false;
    control_config.master_config.addr_phase_fmt = spi_address_phase_format_single_io_mode;
    control_config.common_config.tx_dma_enable = true;
    control_config.common_config.rx_dma_enable = false;
    control_config.common_config.trans_mode = spi_trans_write_only;
    control_config.common_config.data_phase_fmt = spi_single_io_mode;
    control_config.common_config.dummy_cnt = spi_dummy_count_1;

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          spi_setup_dma_transfer(HPM_SPI2, &control_config, NULL, NULL, spi_tx_trans_count, 1));

    //dma_enable_channel_interrupt(SPI_DMA, SPI2_TX_DMA_CH, DMA_INTERRUPT_MASK_TERMINAL_COUNT | DMA_INTERRUPT_MASK_ERROR | DMA_INTERRUPT_MASK_ABORT);

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          sn3734_driver_trigger_dma(SPI_DMA, SPI2_TX_DMA_CH, HPM_SPI2,
                                                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_3810_buff),
                                                    DMA_TRANSFER_WIDTH_BYTE, spi_tx_trans_count));
#if 1
    // Wait for DMA completion or timeout.
    uint32_t timeout = 100; // Timeout in ThreadX ticks.
    while (!spi2_dma_transfer_complete && timeout > 0) {
        tx_thread_sleep(1);
        timeout--;
    }

    if (timeout == 0) {
        LOG_W("SPI2 DMA transfer timeout\r\n");
    }
#else
    tx_thread_sleep(2); // Allow two ThreadX ticks for the transfer.
#endif
    spi_disable_tx_dma(HPM_SPI2);
    return SPI_STATUS_SUCCESS;
}
#endif

#ifdef CHYT6028_DRIVER
spi_status_t spi_transmit_chyt6028(const uint8_t *data, uint16_t length)
{
    uint32_t spi_tx_trans_count;
    uint32_t i;
    spi_control_config_t control_config = {0};
    spi_tx_trans_count = length;

    for (i = 0; i < length; i++) {
        send_6028_buff[i] = data[i];
    }

    // Clear the completion flag before starting the transfer.
    spi2_dma_transfer_complete = false;

    spi_master_get_default_control_config(&control_config);
    control_config.master_config.cmd_enable = false;
    control_config.master_config.addr_enable = false;
    control_config.master_config.addr_phase_fmt = spi_address_phase_format_single_io_mode;
    control_config.common_config.tx_dma_enable = true;
    control_config.common_config.rx_dma_enable = false;
    control_config.common_config.trans_mode = spi_trans_write_only;
    control_config.common_config.data_phase_fmt = spi_single_io_mode;
    control_config.common_config.dummy_cnt = spi_dummy_count_1;

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          spi_setup_dma_transfer(HPM_SPI2, &control_config, NULL, NULL, spi_tx_trans_count, 1));

    KBD_ASSERT_EQUAL_FUNC(status_success,
                          sn3734_driver_trigger_dma(SPI_DMA, SPI2_TX_DMA_CH, HPM_SPI2,
                                                    core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)send_6028_buff),
                                                    DMA_TRANSFER_WIDTH_BYTE, spi_tx_trans_count));

    // Wait for DMA completion or timeout.
    uint32_t timeout = 100;
    while (!spi2_dma_transfer_complete && timeout > 0) {
        tx_thread_sleep(1);
        timeout--;
    }
    if (timeout == 0) {
        LOG_W("SPI2 DMA transfer timeout\r\n");
    }

    spi_disable_tx_dma(HPM_SPI2);
    return SPI_STATUS_SUCCESS;
}
#endif

void spi_stop(void)
{
    if (currentSlavePin.io_pin_index != NO_PIN) {
        spi_cs_set(currentSlavePin, 1);
        currentSlavePin.io_pin_index = NO_PIN;
    }
}
