/* Copyright 2021 @ Keychron (https://www.keychron.com)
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

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "util.h"
#include "config.h"

#ifdef SNLED27351_DRIVER

typedef struct snled27351_led_t {
    uint8_t driver : 2;
    uint8_t r;
    uint8_t g;
    uint8_t b;
} __attribute__((__packed__)) snled27351_led_t;

extern const snled27351_led_t g_snled27351_leds[SNLED27351_LED_COUNT];

void snled27351_init_drivers(void);
void snled27351_init(uint8_t index);
bool snled27351_write_register(uint8_t index, uint8_t page, uint8_t reg, uint8_t data);
bool snled27351_write_pwm_buffer(uint8_t index, uint8_t *pwm_buffer);

void snled27351_set_color(int index, uint8_t red, uint8_t green, uint8_t blue);
void snled27351_set_color_all(uint8_t red, uint8_t green, uint8_t blue);

void snled27351_set_led_control_register(uint8_t index, bool red, bool green, bool blue);

// This should not be called from an interrupt
// (eg. from a timer interrupt).
// Call this while idle (in between matrix scans).
// If the buffer is dirty, it will update the driver with the buffer.
void snled27351_update_pwm_buffers(uint8_t index);
void snled27351_update_led_control_registers(uint8_t index);
void snled27351_flush(void);
void snled27351_shutdown(void);
void snled27351_exit_shutdown(void);
void snled27351_sw_return_normal(uint8_t index);
void snled27351_sw_shutdown(uint8_t index);

#endif /* SNLED27351_DRIVER */

// Registers Page Define
#define CONFIGURE_CMD_PAGE 0xFD
#define LED_CONTROL_PAGE 0x00
#define LED_PWM_PAGE 0x01
#define FUNCTION_PAGE 0x03
#define CURRENT_TUNE_PAGE 0x04

// Function Register: address 0x00
#define CONFIGURATION_REG 0x00
#define MSKSW_SHUT_DOWN_MODE (0x0 << 0)
#define MSKSW_NORMAL_MODE (0x1 << 0)

#define DRIVER_ID_REG 0x11
#define SNLED27351_ID 0x8A

#define PDU_REG 0x13
#define MSKSET_CA_CB_CHANNEL 0xAA
#define MSKCLR_CA_CB_CHANNEL 0x00

#define SCAN_PHASE_REG 0x14
#define MSKPHASE_12CHANNEL 0x00
#define MSKPHASE_11CHANNEL 0x01
#define MSKPHASE_10CHANNEL 0x02
#define MSKPHASE_9CHANNEL 0x03
#define MSKPHASE_8CHANNEL 0x04
#define MSKPHASE_7CHANNEL 0x05
#define MSKPHASE_6CHANNEL 0x06
#define MSKPHASE_5CHANNEL 0x07
#define MSKPHASE_4CHANNEL 0x08
#define MSKPHASE_3CHANNEL 0x09
#define MSKPHASE_2CHANNEL 0x0A
#define MSKPHASE_1CHANNEL 0x0B

#define SLEW_RATE_CONTROL_MODE1_REG 0x15
#define MSKPWM_DELAY_PHASE_ENABLE 0x04
#define MSKPWM_DELAY_PHASE_DISABLE 0x00

#define SLEW_RATE_CONTROL_MODE2_REG 0x16
#define MSKDRIVING_SINKING_CHHANNEL_SLEWRATE_ENABLE 0xC0
#define MSKDRIVING_SINKING_CHHANNEL_SLEWRATE_DISABLE 0x00

#define OPEN_SHORT_ENABLE_REG 0x17
#define MSKOPEN_DETECTION_ENABLE (0x01 << 7)
#define MSKOPEN_DETECTION_DISABLE (0x00)

#define MSKSHORT_DETECTION_ENABLE (0x01 << 6)
#define MSKSHORT_DETECTION_DISABLE (0x00)

#define OPEN_SHORT_DUTY_REG 0x18
#define OPEN_SHORT_FLAG_REG 0x19

#define MSKOPEN_DETECTION_INTERRUPT_ENABLE (0x01 << 7)
#define MSKOPEN_DETECTION_INTERRUPT_DISABLE (0x00)

#define MSKSHORT_DETECTION_INTERRUPT_ENABLE (0x01 << 6)
#define MSKSHORT_DETECTION_INTERRUPT_DISABLE (0x00)

#define SOFTWARE_SLEEP_REG 0x1A
#define MSKSLEEP_ENABLE 0x02
#define MSKSLEEP_DISABLE 0x00

// LED Control Registers
#define LED_CONTROL_ON_OFF_FIRST_ADDR 0x0
#define LED_CONTROL_ON_OFF_LAST_ADDR 0x17
#define LED_CONTROL_ON_OFF_LENGTH ((LED_CONTROL_ON_OFF_LAST_ADDR - LED_CONTROL_ON_OFF_FIRST_ADDR) + 1)

#define LED_CONTROL_OPEN_FIRST_ADDR 0x18
#define LED_CONTROL_OPEN_LAST_ADDR 0x2F
#define LED_CONTROL_OPEN_LENGTH ((LED_CONTROL_OPEN_LAST_ADDR - LED_CONTROL_OPEN_FIRST_ADDR) + 1)

#define LED_CONTROL_SHORT_FIRST_ADDR 0x30
#define LED_CONTROL_SHORT_LAST_ADDR 0x47
#define LED_CONTROL_SHORT_LENGTH ((LED_CONTROL_SHORT_LAST_ADDR - LED_CONTROL_SHORT_FIRST_ADDR) + 1)

#define LED_CONTROL_PAGE_LENGTH 0x48

// LED Control Registers
#define LED_PWM_FIRST_ADDR 0x00
#define LED_PWM_LAST_ADDR 0xBF
#define LED_PWM_LENGTH 0xC0

// Current Tune Registers
#define LED_CURRENT_TUNE_FIRST_ADDR 0x00
#define LED_CURRENT_TUNE_LAST_ADDR 0x0B
#define LED_CURRENT_TUNE_LENGTH 0x0C

#define SW1_1 0x00
#define SW1_2 0x01
#define SW1_3 0x02
#define SW1_4 0x03
#define SW1_5 0x04
#define SW1_6 0x05
#define SW1_7 0x06
#define SW1_8 0x07
#define SW1_9 0x08
#define SW1_10 0x09
#define SW1_11 0x0A
#define SW1_12 0x0B
#define SW1_13 0x0C
#define SW1_14 0x0D
#define SW1_15 0x0E
#define SW1_16 0x0F

#define SW2_1 0x10
#define SW2_2 0x11
#define SW2_3 0x12
#define SW2_4 0x13
#define SW2_5 0x14
#define SW2_6 0x15
#define SW2_7 0x16
#define SW2_8 0x17
#define SW2_9 0x18
#define SW2_10 0x19
#define SW2_11 0x1A
#define SW2_12 0x1B
#define SW2_13 0x1C
#define SW2_14 0x1D
#define SW2_15 0x1E
#define SW2_16 0x1F

#define SW3_1 0x20
#define SW3_2 0x21
#define SW3_3 0x22
#define SW3_4 0x23
#define SW3_5 0x24
#define SW3_6 0x25
#define SW3_7 0x26
#define SW3_8 0x27
#define SW3_9 0x28
#define SW3_10 0x29
#define SW3_11 0x2A
#define SW3_12 0x2B
#define SW3_13 0x2C
#define SW3_14 0x2D
#define SW3_15 0x2E
#define SW3_16 0x2F

#define SW4_1 0x30
#define SW4_2 0x31
#define SW4_3 0x32
#define SW4_4 0x33
#define SW4_5 0x34
#define SW4_6 0x35
#define SW4_7 0x36
#define SW4_8 0x37
#define SW4_9 0x38
#define SW4_10 0x39
#define SW4_11 0x3A
#define SW4_12 0x3B
#define SW4_13 0x3C
#define SW4_14 0x3D
#define SW4_15 0x3E
#define SW4_16 0x3F

#define SW5_1 0x40
#define SW5_2 0x41
#define SW5_3 0x42
#define SW5_4 0x43
#define SW5_5 0x44
#define SW5_6 0x45
#define SW5_7 0x46
#define SW5_8 0x47
#define SW5_9 0x48
#define SW5_10 0x49
#define SW5_11 0x4A
#define SW5_12 0x4B
#define SW5_13 0x4C
#define SW5_14 0x4D
#define SW5_15 0x4E
#define SW5_16 0x4F

#define SW6_1 0x50
#define SW6_2 0x51
#define SW6_3 0x52
#define SW6_4 0x53
#define SW6_5 0x54
#define SW6_6 0x55
#define SW6_7 0x56
#define SW6_8 0x57
#define SW6_9 0x58
#define SW6_10 0x59
#define SW6_11 0x5A
#define SW6_12 0x5B
#define SW6_13 0x5C
#define SW6_14 0x5D
#define SW6_15 0x5E
#define SW6_16 0x5F

#define SW7_1 0x60
#define SW7_2 0x61
#define SW7_3 0x62
#define SW7_4 0x63
#define SW7_5 0x64
#define SW7_6 0x65
#define SW7_7 0x66
#define SW7_8 0x67
#define SW7_9 0x68
#define SW7_10 0x69
#define SW7_11 0x6A
#define SW7_12 0x6B
#define SW7_13 0x6C
#define SW7_14 0x6D
#define SW7_15 0x6E
#define SW7_16 0x6F

#define SW8_1 0x70
#define SW8_2 0x71
#define SW8_3 0x72
#define SW8_4 0x73
#define SW8_5 0x74
#define SW8_6 0x75
#define SW8_7 0x76
#define SW8_8 0x77
#define SW8_9 0x78
#define SW8_10 0x79
#define SW8_11 0x7A
#define SW8_12 0x7B
#define SW8_13 0x7C
#define SW8_14 0x7D
#define SW8_15 0x7E
#define SW8_16 0x7F

#define SW9_1 0x80
#define SW9_2 0x81
#define SW9_3 0x82
#define SW9_4 0x83
#define SW9_5 0x84
#define SW9_6 0x85
#define SW9_7 0x86
#define SW9_8 0x87
#define SW9_9 0x88
#define SW9_10 0x89
#define SW9_11 0x8A
#define SW9_12 0x8B
#define SW9_13 0x8C
#define SW9_14 0x8D
#define SW9_15 0x8E
#define SW9_16 0x8F

#define SW10_1 0x90
#define SW10_2 0x91
#define SW10_3 0x92
#define SW10_4 0x93
#define SW10_5 0x94
#define SW10_6 0x95
#define SW10_7 0x96
#define SW10_8 0x97
#define SW10_9 0x98
#define SW10_10 0x99
#define SW10_11 0x9A
#define SW10_12 0x9B
#define SW10_13 0x9C
#define SW10_14 0x9D
#define SW10_15 0x9E
#define SW10_16 0x9F

#define SW11_1 0xA0
#define SW11_2 0xA1
#define SW11_3 0xA2
#define SW11_4 0xA3
#define SW11_5 0xA4
#define SW11_6 0xA5
#define SW11_7 0xA6
#define SW11_8 0xA7
#define SW11_9 0xA8
#define SW11_10 0xA9
#define SW11_11 0xAA
#define SW11_12 0xAB
#define SW11_13 0xAC
#define SW11_14 0xAD
#define SW11_15 0xAE
#define SW11_16 0xAF

#define SW12_1 0xB0
#define SW12_2 0xB1
#define SW12_3 0xB2
#define SW12_4 0xB3
#define SW12_5 0xB4
#define SW12_6 0xB5
#define SW12_7 0xB6
#define SW12_8 0xB7
#define SW12_9 0xB8
#define SW12_10 0xB9
#define SW12_11 0xBA
#define SW12_12 0xBB
#define SW12_13 0xBC
#define SW12_14 0xBD
#define SW12_15 0xBE
#define SW12_16 0xBF
