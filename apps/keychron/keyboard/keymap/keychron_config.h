/**
 * @file keychron_config.h
 * @brief Keychron Keyboard Project Configuration Selector
 * 
 * This file is used to select the keyboard project configuration.
 * Select a keyboard in CMake with -DKEYBOARD=<model>.
 * Builds without a model use the project macro enabled below.
 * 
 * Available projects:
 *   - KEYCHRON_Q1_HE_8K_US     : Keychron Q1 HE 8K (75% ANSI US Layout)
 *   - KEYCHRON_Q1_HE_8K_V2     : Keychron Q1 HE 8K V2 (75% ANSI US Layout)
 *   - KEYCHRON_Q1_HE_8K_UK     : Keychron Q1 HE 8K (ISO UK Layout)
 *   - KEYCHRON_Q1_HE_8K_JIS    : Keychron Q1 HE 8K (75% JIS Layout)
 *   - KEYCHRON_Q1_HE_8K_ABNT2  : Keychron Q1 HE 8K (75% ABNT2 Layout)
 *   - KEYCHRON_Q2_HE_8K_US     : Keychron Q2 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_Q2_HE_8K_V2     : Keychron Q2 HE 8K (65% ANSI V2 Layout)
 *   - KEYCHRON_Q3_HE_8K_US     : Keychron Q3 HE 8K (TKL 80% ANSI US Layout)
 *   - KEYCHRON_Q3_HE_8K_V3     : Keychron Q3 HE 8K V3 (TKL 80% ANSI US Layout)
 *   - KEYCHRON_Q3_HE_8K_UK     : Keychron Q3 HE 8K (TKL 80% ISO UK Layout)
 *   - KEYCHRON_Q3_HE_8K_JP     : Keychron Q3 HE 8K (TKL 80% JIS JP Layout)
 *   - KEYCHRON_Q5_HE_8K_V3     : Keychron Q5 HE 8K V3 (Full-size ANSI US Layout with Numpad)
 *   - KEYCHRON_Q6_HE_8K_US     : Keychron Q6 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_Q6_HE_8K_V3     : Keychron Q6 HE 8K V3 (Full-size ANSI US Layout)
 *   - KEYCHRON_Q6_HE_8K_UK     : Keychron Q6 HE 8K (Full-size ISO UK Layout)
 *   - KEYCHRON_Q6_HE_8K_JIS    : Keychron Q6 HE 8K (Full-size JIS Layout)
 *   - KEYCHRON_Q1_HE_MARBLE_8K : Keychron Q1 HE Marble 8K (75% ANSI Layout)
 *   - KEYCHRON_J8_HE_8K_UK     : Keychron J8 HE 8K (UK Layout)
 *   - KEYCHRON_J8_HE_8K_QNXJ   : Keychron J8 HE 8K (QNXJ)
 *   - KEYCHRON_J8_HE_8K_JY     : Keychron J8 HE 8K (JY)
 *   - KEYCHRON_Q20_HE_8K_US    : Keychron Q20 HE 8K (ANSI US Layout)
 *   - KEYCHRON_Q1_SE_8K_US     : Keychron Q1 SE 8K (ANSI US Layout)
 *   - KEYCHRON_C75_TMR_8K_JP   : Keychron C75 TMR 8K (JIS JP Layout with Knob)
 *   - KEYCHRON_Q16_HE_8K_US    : Keychron Q16 HE 8K (ANSI US Layout)
 *   - KEYCHRON_Q16_HE_8K_UK    : Keychron Q16 HE 8K (ISO UK Layout)
 *   - KEYCHRON_C3_HE_8K        : Keychron C3 HE 8K
 *   - KEYCHRON_C3_HE_8K_JIS    : Keychron C3 HE 8K JIS
 *   - KEYCHRON_C75_HE_8K       : Keychron C75 HE 8K
 *   - KEYCHRON_X60_HE_8K       : Keychron X60 HE 8K (60% ANSI Layout, CHYT6028 LED)
 *   - KEYCHRON_Q18_HE_8K : Keychron Q18 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_Q19_HE_8K       : Keychron Q19 HE 8K (60% ANSI Layout, CHYT6028 LED)
 *   - KEYCHRON_C4_HE_8K         : Keychron C4 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_J2_HE_8K         : Keychron J2 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_C100_HE_8K_US    : Keychron C100 HE 8K (Full-size ANSI US Layout)
 *   - KEYCHRON_J5_HE_8K_UK      : Keychron J5 HE 8K (75% ISO UK Layout)
 *   - KEYCHRON_EX67_HE_8K        : Keychron eX67 HE 8K (65% ANSI Layout, SN3734 LED)
 *   - KEYCHRON_EX99_HE_8K        : Keychron eX99 HE 8K (Full-size ANSI Layout)
 *   - KEYCHRON_EX99_QNJY_HE_8K : Keychron eX99 QNJY HE 8K (Full-size ANSI Layout)
 *   - KEYCHRON_CARBON60_HE_8K    : Keychron Carbon60 HE 8K (60% ANSI Layout)
 *   - KEYCHRON_CARBON68_HE_8K    : Keychron Carbon68 HE 8K (68% ANSI Layout)
 *   - KEYCHRON_Q16_HE_8K_V2    : Keychron Q16 HE 8K V2 (68% ANSI Layout)
 *   - KEYCHRON_C6_HE_8K       : Keychron C6 HE 8K
 *   - KEYCHRON_V4_HE_8K     : Keychron V4 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_V12_HE_8K       : Keychron V12 HE 8K (65% ANSI US Layout)
 *   - KEYCHRON_Z2_60_HE_8K       : Keychron Z2-60 HE 8K (60% ANSI Layout)
 *   - KEYCHRON_V15_HE_8K        : Keychron V15 HE 8K
 *   - KEYCHRON_Q6_QNJY_HE_8K_US : Keychron Q6 QNJY HE 8K (ANSI US Layout)
 *   - KEYCHRON_J2_HE_8K_US     : Keychron J2 HE 8K (75% ANSI US Layout)
 *   - KEYCHRON_CARBON75_HE_8K    : Keychron Carbon 75 HE 8K (75% ANSI Layout)
 *   - KEYCHRON_C100_HE_8K_UK       : Keychron C100 HE 8K ISO UK Layout
 */

#pragma once

/*==============================================================================
 * Project Selection - Uncomment ONE of the following project macros
 *============================================================================*/
#ifndef KEYCHRON_CONFIG_FROM_BUILD
// Verify the keyboard model and travel curve profile before flashing.
// #define KEYCHRON_Q1_HE_8K_US       /* Keychron Q1 HE 8K ANSI US Layout */
// #define KEYCHRON_Q1_HE_8K_V2       /* Keychron Q1 HE 8K V2 ANSI US Layout */
// #define KEYCHRON_Q1_HE_8K_UK       /* Keychron Q1 HE 8K ISO UK Layout */
// #define KEYCHRON_Q1_HE_8K_JIS      /* Keychron Q1 HE 8K JIS Layout */
// #define KEYCHRON_Q1_HE_8K_ABNT2    /* Keychron Q1 HE 8K ABNT2 Layout */
// #define KEYCHRON_Q2_HE_8K_US       /* Keychron Q2 HE 8K 65% ANSI US Layout */
//  #define KEYCHRON_Q2_HE_8K_V2       /* Keychron Q2 HE 8K 65% ANSI V2 Layout */
// #define KEYCHRON_Q3_HE_8K_US       /* Keychron Q3 HE 8K TKL ANSI US Layout */
// #define KEYCHRON_Q3_HE_8K_V3       /* Keychron Q3 HE 8K V3 TKL ANSI US Layout */
// #define KEYCHRON_Q3_HE_8K_UK       /* Keychron Q3 HE 8K TKL ISO UK Layout */
// #define KEYCHRON_Q3_HE_8K_JP       /* Keychron Q3 HE 8K TKL JIS JP Layout */
// #define KEYCHRON_Q5_HE_8K_V3       /* Keychron Q5 HE 8K Full-size ANSI US Layout */
// #define KEYCHRON_Q6_HE_8K_US       /* Keychron Q6 HE 8K ANSI US Layout */
// #define KEYCHRON_Q6_HE_8K_UK       /* Keychron Q6 HE 8K ISO UK Layout */
// #define KEYCHRON_Q6_HE_8K_JIS      /* Keychron Q6 HE 8K JIS Layout */
// #define KEYCHRON_Q6_HE_8K_V3         /* Keychron Q6 HE 8K V3 ANSI US Layout */
// #define KEYCHRON_Q1_HE_MARBLE_8K  /* Keychron Q1 HE Marble 8K ANSI Layout */
// #define KEYCHRON_C3_HE_8K         /* Keychron C3 HE 8K */
// #define KEYCHRON_C3_HE_8K_JIS     /* Keychron C3 HE 8K JIS */
// #define KEYCHRON_C75_HE_8K        /* Keychron C75 HE 8K */
// #define KEYCHRON_J8_HE_8K_UK      /* Keychron J8 HE 8K UK Layout */
// #define KEYCHRON_J8_HE_8K_QNXJ    /* Keychron J8 HE 8K QNXJ */
// #define KEYCHRON_J8_HE_8K_JY      /* Keychron J8 HE 8K JY */
// #define KEYCHRON_Q20_HE_8K_US     /* Keychron Q20 HE 8K 65% ANSI US Layout */
// #define KEYCHRON_Q1_SE_8K_US     /* Keychron Q1 SE 8K ANSI US Layout */
// #define KEYCHRON_C75_TMR_8K_JP     /* Keychron C75 TMR 8K 75% JIS JP Layout with Knob */
// #define KEYCHRON_Q16_HE_8K_US     /* Keychron Q16 HE 8K ANSI US Layout */
// #define KEYCHRON_Q16_HE_8K_UK     /* Keychron Q16 HE 8K ISO UK Layout */
// #define KEYCHRON_X60_HE_8K        /* Keychron X60 HE 8K 60% ANSI Layout */
// #define KEYCHRON_Q18_HE_8K              /* Keychron Q18 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_Q19_HE_8K        /* Keychron Q19 HE 8K 60% ANSI Layout */
// #define KEYCHRON_C4_HE_8K          /* Keychron C4 HE 8K (Full-size ANSI US Layout) */
// #define KEYCHRON_J2_HE_8K         /* Keychron J2 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_C100_HE_8K_US    /* Keychron C100 HE 8K (Full-size ANSI US Layout) */
// #define KEYCHRON_J5_HE_8K_UK      /* Keychron J5 HE 8K (75% ISO UK Layout) */
// #define KEYCHRON_EX67_HE_8K        /* Keychron eX67 HE 8K (65% ANSI Layout, SN3734 LED) */
#define KEYCHRON_EX99_HE_8K        /* Keychron eX99 HE 8K (Full-size ANSI Layout) */
// #define KEYCHRON_EX99_QNJY_HE_8K  /* Keychron eX99 QNJY HE 8K (Full-size ANSI Layout) */
// #define KEYCHRON_CARBON60_HE_8K    /* Keychron Carbon60 HE 8K (60% ANSI Layout) */
// #define KEYCHRON_CARBON68_HE_8K    /* Keychron Carbon68 HE 8K (68% ANSI Layout) */
// #define KEYCHRON_Q16_HE_8K_V2    /* Keychron Q16 HE 8K V2 (68% ANSI Layout) */
// #define KEYCHRON_C6_HE_8K          /* Keychron C6 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_V4_HE_8K     /* Keychron V4 HE 8K (65% ANSI US Layout) */
// #define KEYCHRON_V12_HE_8K       /* Keychron V12 HE 8K (65% ANSI US Layout) */
// #define KEYCHRON_Z2_60_HE_8K       /* Keychron Z2-60 HE 8K (60% ANSI Layout) */
// #define KEYCHRON_V15_HE_8K        /* Keychron V15 HE 8K */
// #define KEYCHRON_Q6_QNJY_HE_8K_US       /* Keychron Q6 QNJY HE 8K (ANSI US Layout) */
// #define KEYCHRON_J2_HE_8K_US       /* Keychron J2 HE 8K (75% ANSI US Layout) */
// #define KEYCHRON_CARBON75_HE_8K    /* Keychron Carbon 75 HE 8K (75% ANSI Layout) */
// #define KEYCHRON_C100_HE_8K_UK       /* Keychron C100 HE 8K ISO UK Layout */
#endif
/*==============================================================================
 * Include the selected project configuration
 *============================================================================*/

#if defined(KEYCHRON_Q1_HE_8K_US)
#include "keychron_q1_he_8k_us.h"
#elif defined(KEYCHRON_Q1_HE_8K_V2)
#include "keychron_q1_he_8k_v2.h"
#elif defined(KEYCHRON_Q1_HE_8K_UK)
#include "keychron_q1_he_8k_uk.h"
#elif defined(KEYCHRON_Q1_HE_8K_JIS)
#include "keychron_q1_he_8k_jis.h"
#elif defined(KEYCHRON_Q1_HE_8K_ABNT2)
#include "keychron_q1_he_8k_abnt2.h"
#elif defined(KEYCHRON_Q2_HE_8K_US)
#include "keychron_q2_he_8k_us.h"
#elif defined(KEYCHRON_Q2_HE_8K_V2)
#include "keychron_q2_he_8k_v2.h"
#elif defined(KEYCHRON_Q3_HE_8K_US)
#include "keychron_q3_he_8k_us.h"
#elif defined(KEYCHRON_Q3_HE_8K_V3)
#include "keychron_q3_he_8k_v3.h"
#elif defined(KEYCHRON_Q3_HE_8K_UK)
#include "keychron_q3_he_8k_uk.h"
#elif defined(KEYCHRON_Q3_HE_8K_JP)
#include "keychron_q3_he_8k_jp.h"
#elif defined(KEYCHRON_Q5_HE_8K_V3)
#include "keychron_q5_he_8k_v3.h"
#elif defined(KEYCHRON_Q6_HE_8K_US)
#include "keychron_q6_he_8k_us.h"
#elif defined(KEYCHRON_Q6_HE_8K_UK)
#include "keychron_q6_he_8k_uk.h"
#elif defined(KEYCHRON_Q6_HE_8K_JIS)
#include "keychron_q6_he_8k_jis.h"
#elif defined(KEYCHRON_Q6_HE_8K_V3)
#include "keychron_q6_he_8k_v3.h"
#elif defined(KEYCHRON_Q1_HE_MARBLE_8K)
#include "keychron_q1_he_marble_8k.h"
#elif defined(KEYCHRON_C3_HE_8K)
#include "keychron_c3_he_8k.h"
#elif defined(KEYCHRON_C3_HE_8K_JIS)
#include "keychron_c3_he_8k_jis.h"
#elif defined(KEYCHRON_J8_HE_8K_UK)
#include "keychron_j8_he_8k_uk.h"
#elif defined(KEYCHRON_J8_HE_8K_QNXJ)
#include "keychron_j8_he_8k_qnxj.h"
#elif defined(KEYCHRON_J8_HE_8K_JY)
#include "keychron_j8_he_8k_jy.h"
#elif defined(KEYCHRON_C75_HE_8K)
#include "keychron_c75_he_8k.h"
#elif defined(KEYCHRON_Q20_HE_8K_US)
#include "keychron_q20_he_8k_us.h"
#elif defined(KEYCHRON_Q1_SE_8K_US)
#include "keychron_q1_se_8k_us.h"
#elif defined(KEYCHRON_C75_TMR_8K_JP)
#include "keychron_c75_tmr_8k_jp.h"
#elif defined(KEYCHRON_Q16_HE_8K_US)
#include "keychron_q16_he_8k_us.h"
#elif defined(KEYCHRON_Q16_HE_8K_UK)
#include "keychron_q16_he_8k_uk.h"
#elif defined(KEYCHRON_X60_HE_8K)
#include "keychron_x60_he_8k.h"
#elif defined(KEYCHRON_Q18_HE_8K)
#include "keychron_q18_he_8k.h"
#elif defined(KEYCHRON_Q19_HE_8K)
#include "keychron_q19_he_8k.h"
#elif defined(KEYCHRON_C4_HE_8K)
#include "keychron_c4_he_8k.h"
#elif defined(KEYCHRON_J2_HE_8K)
#include "keychron_j2_he_8k.h"
#elif defined(KEYCHRON_C100_HE_8K_US)
#include "keychron_c100_he_8k_us.h"
#elif defined(KEYCHRON_J5_HE_8K_UK)
#include "keychron_J5_he_8k_uk.h"
#elif defined(KEYCHRON_EX67_HE_8K)
#include "keychron_ex67_he_8k.h"
#elif defined(KEYCHRON_EX99_HE_8K)
#include "keychron_eX99_he_8k.h"
#elif defined(KEYCHRON_EX99_QNJY_HE_8K)
#include "keychron_eX99_qnjy_he_8k.h"
#elif defined(KEYCHRON_CARBON60_HE_8K)
#include "keychron_carbon60_he_8k.h"
#elif defined(KEYCHRON_CARBON68_HE_8K)
#include "keychron_carbon68_he_8k.h"
#elif defined(KEYCHRON_Q16_HE_8K_V2)
#include "keychron_q16_he_8k_v2.h"
#elif defined(KEYCHRON_C6_HE_8K)
#include "keychron_c6_he_8k.h"
#elif defined(KEYCHRON_V4_HE_8K)
#include "keychron_v4_he_8k.h"
#elif defined(KEYCHRON_V12_HE_8K)
#include "keychron_v12_he_8k.h"
#elif defined(KEYCHRON_Z2_60_HE_8K)
#include "keychron_Z2-60_he_8k.h"
#elif defined(KEYCHRON_V15_HE_8K)
#include "keychron_v15_he_8k.h"
#elif defined(KEYCHRON_Q6_QNJY_HE_8K_US)
#include "keychron_q6_qnjy_he_8k_us.h"
#elif defined(KEYCHRON_J2_HE_8K_US)
#include "keychron_j2_he_8k_us.h"
#elif defined(KEYCHRON_CARBON75_HE_8K)
#include "keychron_carbon_75_he_8k.h"
#elif defined(KEYCHRON_C100_HE_8K_UK)
#include "keychron_c100_he_8k_uk.h"
#else
#error "No keyboard project selected. Configure with -DKEYBOARD=<model>."
#endif
