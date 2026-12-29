/* Copyright 2025 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/**
 * @file keychron_config.h
 * @brief Keychron Keyboard Project Configuration Selector
 * 
 * This file is used to select the keyboard project configuration.
 * Select a keyboard in CMake with -DKEYBOARD=<model>.
 * Builds without a model use the project macro enabled below.
 * 
 * Available projects:
 *   - KEYCHRON_Q1_HE_8K_ANSI     : Keychron Q1 HE 8K (75% ANSI US Layout)
 *   - KEYCHRON_Q1_HE_8K_ANSI_V2     : Keychron Q1 HE 8K V2 (75% ANSI US Layout)
 *   - KEYCHRON_Q1_HE_8K_ISO     : Keychron Q1 HE 8K (ISO UK Layout)
 *   - KEYCHRON_Q1_HE_8K_JIS    : Keychron Q1 HE 8K (75% JIS Layout)
 *   - KEYCHRON_Q1_HE_8K_ABNT2  : Keychron Q1 HE 8K (75% ABNT2 Layout)
 *   - KEYCHRON_Q2_HE_8K_ANSI     : Keychron Q2 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_Q2_HE_8K_ANSI_V2     : Keychron Q2 HE 8K (65% ANSI V2 Layout)
 *   - KEYCHRON_Q3_HE_8K_ANSI     : Keychron Q3 HE 8K (TKL 80% ANSI US Layout)
 *   - KEYCHRON_Q3_HE_8K_ANSI_V3     : Keychron Q3 HE 8K V3 (TKL 80% ANSI US Layout)
 *   - KEYCHRON_Q3_HE_8K_ISO     : Keychron Q3 HE 8K (TKL 80% ISO UK Layout)
 *   - KEYCHRON_Q3_HE_8K_JIS     : Keychron Q3 HE 8K (TKL 80% JIS JP Layout)
 *   - KEYCHRON_Q5_HE_8K_ANSI_V3     : Keychron Q5 HE 8K V3 (Full-size ANSI US Layout with Numpad)
 *   - KEYCHRON_Q6_HE_8K_ANSI     : Keychron Q6 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_Q6_HE_8K_ANSI_V3     : Keychron Q6 HE 8K V3 (Full-size ANSI US Layout)
 *   - KEYCHRON_Q6_HE_8K_ISO     : Keychron Q6 HE 8K (Full-size ISO UK Layout)
 *   - KEYCHRON_Q6_HE_8K_JIS    : Keychron Q6 HE 8K (Full-size JIS Layout)
 *   - KEYCHRON_Q1_HE_MARBLE_8K_ANSI : Keychron Q1 HE Marble 8K (75% ANSI Layout)
 *   - KEYCHRON_J8_HE_8K_ISO     : Keychron J8 HE 8K (UK Layout)
 *   - KEYCHRON_J8_HE_8K_ANSI_QNXJ   : Keychron J8 HE 8K (QNXJ)
 *   - KEYCHRON_J8_HE_8K_ANSI_JY     : Keychron J8 HE 8K (JY)
 *   - KEYCHRON_Q20_HE_8K_ANSI    : Keychron Q20 HE 8K (ANSI US Layout)
 *   - KEYCHRON_Q1_SE_8K_ANSI     : Keychron Q1 SE 8K (ANSI US Layout)
 *   - KEYCHRON_C75_TMR_8K_JIS   : Keychron C75 TMR 8K (JIS JP Layout with Knob)
 *   - KEYCHRON_Q16_HE_8K_ANSI    : Keychron Q16 HE 8K (ANSI US Layout)
 *   - KEYCHRON_Q16_HE_8K_ISO    : Keychron Q16 HE 8K (ISO UK Layout)
 *   - KEYCHRON_C3_HE_8K_ANSI : Keychron C3 HE 8K ANSI
 *   - KEYCHRON_C75_HE_8K_ANSI : Keychron C75 HE 8K ANSI
 *   - KEYCHRON_C3_HE_8K_JIS    : Keychron C3 HE 8K JIS
 *   - KEYCHRON_Q18_HE_8K_ANSI : Keychron Q18 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_Q19_HE_8K_ANSI       : Keychron Q19 HE 8K (60% ANSI Layout, CHYT6028 LED)
 *   - KEYCHRON_C4_HE_8K_ANSI         : Keychron C4 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_J2_HE_8K_ANSI         : Keychron J2 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_C100_HE_8K_ANSI    : Keychron C100 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_J5_HE_8K_ISO      : Keychron J5 HE 8K (75% ISO UK Layout)
 *   - KEYCHRON_EX67_HE_8K_ANSI        : Keychron eX67 HE 8K (65% ANSI Layout, SN3734 LED)
 *   - KEYCHRON_EX99_HE_8K_ANSI        : Keychron eX99 HE 8K (Full-size ANSI Layout)
 *   - KEYCHRON_EX99_HE_8K_ANSI_QNJY : Keychron eX99 QNJY HE 8K (Full-size ANSI Layout)
 *   - KEYCHRON_CARBON60_HE_8K_ANSI    : Keychron Carbon60 HE 8K (60% ANSI Layout)
 *   - KEYCHRON_CARBON68_HE_8K_ANSI    : Keychron Carbon68 HE 8K (68% ANSI Layout)
 *   - KEYCHRON_Q16_HE_8K_ANSI_V2    : Keychron Q16 HE 8K V2 (68% ANSI Layout)
 *   - KEYCHRON_C6_HE_8K_ANSI       : Keychron C6 HE 8K
 *   - KEYCHRON_V4_HE_8K_ANSI     : Keychron V4 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_V12_HE_8K_ANSI       : Keychron V12 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_Z2_60_HE_8K_ANSI       : Keychron Z2-60 HE 8K (60% ANSI Layout)
 *   - KEYCHRON_V15_HE_8K_ANSI        : Keychron V15 HE 8K
 *   - KEYCHRON_Q6_HE_8K_ANSI_QNJY : Keychron Q6 QNJY HE 8K (ANSI US Layout)
 *   - KEYCHRON_CARBON75_HE_8K_ANSI    : Keychron Carbon 75 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_C100_HE_8K_ISO       : Keychron C100 HE 8K ISO UK Layout
 */

#pragma once

/*==============================================================================
 * Project Selection - Uncomment ONE of the following project macros
 *============================================================================*/
#ifndef KEYCHRON_CONFIG_FROM_BUILD
// Verify the keyboard model and travel curve profile before flashing.
// #define KEYCHRON_Q1_HE_8K_ANSI       /* Keychron Q1 HE 8K ANSI US Layout */
// #define KEYCHRON_Q1_HE_8K_ANSI_V2       /* Keychron Q1 HE 8K V2 ANSI US Layout */
// #define KEYCHRON_Q1_HE_8K_ISO       /* Keychron Q1 HE 8K ISO UK Layout */
// #define KEYCHRON_Q1_HE_8K_JIS      /* Keychron Q1 HE 8K JIS Layout */
// #define KEYCHRON_Q1_HE_8K_ABNT2    /* Keychron Q1 HE 8K ABNT2 Layout */
// #define KEYCHRON_Q2_HE_8K_ANSI       /* Keychron Q2 HE 8K 65% ANSI US Layout */
//  #define KEYCHRON_Q2_HE_8K_ANSI_V2       /* Keychron Q2 HE 8K 65% ANSI V2 Layout */
// #define KEYCHRON_Q3_HE_8K_ANSI       /* Keychron Q3 HE 8K TKL ANSI US Layout */
// #define KEYCHRON_Q3_HE_8K_ANSI_V3       /* Keychron Q3 HE 8K V3 TKL ANSI US Layout */
// #define KEYCHRON_Q3_HE_8K_ISO       /* Keychron Q3 HE 8K TKL ISO UK Layout */
// #define KEYCHRON_Q3_HE_8K_JIS       /* Keychron Q3 HE 8K TKL JIS JP Layout */
// #define KEYCHRON_Q5_HE_8K_ANSI_V3       /* Keychron Q5 HE 8K Full-size ANSI US Layout */
// #define KEYCHRON_Q6_HE_8K_ANSI       /* Keychron Q6 HE 8K ANSI US Layout */
// #define KEYCHRON_Q6_HE_8K_ISO       /* Keychron Q6 HE 8K ISO UK Layout */
// #define KEYCHRON_Q6_HE_8K_JIS      /* Keychron Q6 HE 8K JIS Layout */
// #define KEYCHRON_Q6_HE_8K_ANSI_V3         /* Keychron Q6 HE 8K V3 ANSI US Layout */
// #define KEYCHRON_Q1_HE_MARBLE_8K_ANSI  /* Keychron Q1 HE Marble 8K ANSI Layout */
// #define KEYCHRON_C3_HE_8K_ANSI /* Keychron C3 HE 8K ANSI */
// #define KEYCHRON_C75_HE_8K_ANSI /* Keychron C75 HE 8K ANSI */
// #define KEYCHRON_C3_HE_8K_JIS     /* Keychron C3 HE 8K JIS */
// #define KEYCHRON_J8_HE_8K_ISO      /* Keychron J8 HE 8K UK Layout */
// #define KEYCHRON_J8_HE_8K_ANSI_QNXJ    /* Keychron J8 HE 8K QNXJ */
// #define KEYCHRON_J8_HE_8K_ANSI_JY      /* Keychron J8 HE 8K JY */
// #define KEYCHRON_Q20_HE_8K_ANSI     /* Keychron Q20 HE 8K 65% ANSI US Layout */
// #define KEYCHRON_Q1_SE_8K_ANSI     /* Keychron Q1 SE 8K ANSI US Layout */
// #define KEYCHRON_C75_TMR_8K_JIS     /* Keychron C75 TMR 8K 75% JIS JP Layout with Knob */
// #define KEYCHRON_Q16_HE_8K_ANSI     /* Keychron Q16 HE 8K ANSI US Layout */
// #define KEYCHRON_Q16_HE_8K_ISO     /* Keychron Q16 HE 8K ISO UK Layout */
// #define KEYCHRON_Q18_HE_8K_ANSI              /* Keychron Q18 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_Q19_HE_8K_ANSI        /* Keychron Q19 HE 8K 60% ANSI Layout */
// #define KEYCHRON_C4_HE_8K_ANSI          /* Keychron C4 HE 8K (Full-size ANSI US Layout) */
// #define KEYCHRON_J2_HE_8K_ANSI         /* Keychron J2 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_C100_HE_8K_ANSI    /* Keychron C100 HE 8K (Full-size ANSI US Layout) */
// #define KEYCHRON_J5_HE_8K_ISO      /* Keychron J5 HE 8K (75% ISO UK Layout) */
// #define KEYCHRON_EX67_HE_8K_ANSI        /* Keychron eX67 HE 8K (65% ANSI Layout, SN3734 LED) */
#define KEYCHRON_EX99_HE_8K_ANSI        /* Keychron eX99 HE 8K (Full-size ANSI Layout) */
// #define KEYCHRON_EX99_HE_8K_ANSI_QNJY  /* Keychron eX99 QNJY HE 8K (Full-size ANSI Layout) */
// #define KEYCHRON_CARBON60_HE_8K_ANSI    /* Keychron Carbon60 HE 8K (60% ANSI Layout) */
// #define KEYCHRON_CARBON68_HE_8K_ANSI    /* Keychron Carbon68 HE 8K (68% ANSI Layout) */
// #define KEYCHRON_Q16_HE_8K_ANSI_V2    /* Keychron Q16 HE 8K V2 (68% ANSI Layout) */
// #define KEYCHRON_C6_HE_8K_ANSI          /* Keychron C6 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_V4_HE_8K_ANSI     /* Keychron V4 HE 8K (65% ANSI US Layout) */
// #define KEYCHRON_V12_HE_8K_ANSI       /* Keychron V12 HE 8K (65% ANSI US Layout) */
// #define KEYCHRON_Z2_60_HE_8K_ANSI       /* Keychron Z2-60 HE 8K (60% ANSI Layout) */
// #define KEYCHRON_V15_HE_8K_ANSI        /* Keychron V15 HE 8K */
// #define KEYCHRON_Q6_HE_8K_ANSI_QNJY       /* Keychron Q6 QNJY HE 8K (ANSI US Layout) */
// #define KEYCHRON_CARBON75_HE_8K_ANSI    /* Keychron Carbon 75 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_C100_HE_8K_ISO       /* Keychron C100 HE 8K ISO UK Layout */
#endif
/*==============================================================================
 * Include the selected project configuration
 *============================================================================*/

#if defined(KEYCHRON_Q1_HE_8K_ANSI)
#include "q1_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q1_HE_8K_ANSI_V2)
#include "q1_he_8k/ansi_v2/config.h"
#elif defined(KEYCHRON_Q1_HE_8K_ISO)
#include "q1_he_8k/iso/config.h"
#elif defined(KEYCHRON_Q1_HE_8K_JIS)
#include "q1_he_8k/jis/config.h"
#elif defined(KEYCHRON_Q1_HE_8K_ABNT2)
#include "q1_he_8k/abnt2/config.h"
#elif defined(KEYCHRON_Q2_HE_8K_ANSI)
#include "q2_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q2_HE_8K_ANSI_V2)
#include "q2_he_8k/ansi_v2/config.h"
#elif defined(KEYCHRON_Q3_HE_8K_ANSI)
#include "q3_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q3_HE_8K_ANSI_V3)
#include "q3_he_8k/ansi_v3/config.h"
#elif defined(KEYCHRON_Q3_HE_8K_ISO)
#include "q3_he_8k/iso/config.h"
#elif defined(KEYCHRON_Q3_HE_8K_JIS)
#include "q3_he_8k/jis/config.h"
#elif defined(KEYCHRON_Q5_HE_8K_ANSI_V3)
#include "q5_he_8k/ansi_v3/config.h"
#elif defined(KEYCHRON_Q6_HE_8K_ANSI)
#include "q6_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q6_HE_8K_ISO)
#include "q6_he_8k/iso/config.h"
#elif defined(KEYCHRON_Q6_HE_8K_JIS)
#include "q6_he_8k/jis/config.h"
#elif defined(KEYCHRON_Q6_HE_8K_ANSI_V3)
#include "q6_he_8k/ansi_v3/config.h"
#elif defined(KEYCHRON_Q1_HE_MARBLE_8K_ANSI)
#include "q1_he_marble_8k/ansi/config.h"
#elif defined(KEYCHRON_C3_HE_8K_ANSI)
#include "c3_he_8k/ansi/config.h"
#elif defined(KEYCHRON_C75_HE_8K_ANSI)
#include "c75_he_8k/ansi/config.h"
#elif defined(KEYCHRON_C3_HE_8K_JIS)
#include "c3_he_8k/jis/config.h"
#elif defined(KEYCHRON_J8_HE_8K_ISO)
#include "j8_he_8k/iso/config.h"
#elif defined(KEYCHRON_J8_HE_8K_ANSI_QNXJ)
#include "j8_he_8k/ansi_qnxj/config.h"
#elif defined(KEYCHRON_J8_HE_8K_ANSI_JY)
#include "j8_he_8k/ansi_jy/config.h"
#elif defined(KEYCHRON_Q20_HE_8K_ANSI)
#include "q20_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q1_SE_8K_ANSI)
#include "q1_se_8k/ansi/config.h"
#elif defined(KEYCHRON_C75_TMR_8K_JIS)
#include "c75_tmr_8k/jis/config.h"
#elif defined(KEYCHRON_Q16_HE_8K_ANSI)
#include "q16_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q16_HE_8K_ISO)
#include "q16_he_8k/iso/config.h"
#elif defined(KEYCHRON_Q18_HE_8K_ANSI)
#include "q18_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q19_HE_8K_ANSI)
#include "q19_he_8k/ansi/config.h"
#elif defined(KEYCHRON_C4_HE_8K_ANSI)
#include "c4_he_8k/ansi/config.h"
#elif defined(KEYCHRON_J2_HE_8K_ANSI)
#include "j2_he_8k/ansi/config.h"
#elif defined(KEYCHRON_C100_HE_8K_ANSI)
#include "c100_he_8k/ansi/config.h"
#elif defined(KEYCHRON_J5_HE_8K_ISO)
#include "j5_he_8k/iso/config.h"
#elif defined(KEYCHRON_EX67_HE_8K_ANSI)
#include "ex67_he_8k/ansi/config.h"
#elif defined(KEYCHRON_EX99_HE_8K_ANSI)
#include "ex99_he_8k/ansi/config.h"
#elif defined(KEYCHRON_EX99_HE_8K_ANSI_QNJY)
#include "ex99_he_8k/ansi_qnjy/config.h"
#elif defined(KEYCHRON_CARBON60_HE_8K_ANSI)
#include "carbon60_he_8k/ansi/config.h"
#elif defined(KEYCHRON_CARBON68_HE_8K_ANSI)
#include "carbon68_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q16_HE_8K_ANSI_V2)
#include "q16_he_8k/ansi_v2/config.h"
#elif defined(KEYCHRON_C6_HE_8K_ANSI)
#include "c6_he_8k/ansi/config.h"
#elif defined(KEYCHRON_V4_HE_8K_ANSI)
#include "v4_he_8k/ansi/config.h"
#elif defined(KEYCHRON_V12_HE_8K_ANSI)
#include "v12_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Z2_60_HE_8K_ANSI)
#include "z2_60_he_8k/ansi/config.h"
#elif defined(KEYCHRON_V15_HE_8K_ANSI)
#include "v15_he_8k/ansi/config.h"
#elif defined(KEYCHRON_Q6_HE_8K_ANSI_QNJY)
#include "q6_he_8k/ansi_qnjy/config.h"
#elif defined(KEYCHRON_CARBON75_HE_8K_ANSI)
#include "carbon75_he_8k/ansi/config.h"
#elif defined(KEYCHRON_C100_HE_8K_ISO)
#include "c100_he_8k/iso/config.h"
#else
#error "No keyboard project selected. Configure with -DKEYBOARD=<model>."
#endif
