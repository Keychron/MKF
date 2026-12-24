/*
 * Copyright (c) 2022 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#define DBG_TAG "svc dyn_keyconfig"

#include "log.h"
#include "config.h"
#include "eeprom.h"
#include "eeconfig.h"
#include "linear.h"
#include "dynamic_keyconfig.h"
#include "keyconfig.c"
#include "util.h"
#if 0
#define THD_LIMIT 2

static uint8_t dynamic_keyconfigs[MATRIX_ROWS][MATRIX_COLS][KEYCFG_IDX_MAX];

static volatile bool cmd_debug_dynamic_keyconfig_print;

static void dynamic_keyconfig_print(void)
{
    LOG_RF("\r\n");
}

void *dynamic_keyconfig_key_to_eeprom_address(uint8_t row, uint8_t col, uint8_t index)
{
    return ((void *)DYNAMIC_KEYCONFIG_EEPROM_ADDR) + (row * (MATRIX_COLS) * (KEYCFG_IDX_MAX)) + (col * (KEYCFG_IDX_MAX)) + index;
}

uint8_t dynamic_keyconfig_get_flag(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG];
}

bool dynamic_keyconfig_get_flag_global(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return true;
    }

    return ((keyconfig_flag_t)dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]).global;
}

bool dynamic_keyconfig_get_flag_pole(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return true;
    }

    return ((keyconfig_flag_t)dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]).pole;
}

bool dynamic_keyconfig_get_flag_type(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return true;
    }

    return ((keyconfig_flag_t)dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]).type;
}

uint8_t dynamic_keyconfig_get_flag_model(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return 7;
    }

    return ((keyconfig_flag_t)dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]).model;
}

uint8_t dynamic_keyconfig_get_flag_mode(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return 3;
    }

    return ((keyconfig_flag_t)dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]).mode;
}

uint8_t dynamic_keyconfig_get_noise_avg(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_NOISE_AVG];
}

uint8_t dynamic_keyconfig_get_full_release_avg(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_RELEASE_AVG];
}

uint8_t dynamic_keyconfig_get_full_pressed_avg(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_PRESSED_AVG];
}

uint8_t dynamic_keyconfig_get_release_abs_thd(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_ABS_THD] > DYNAMIC_KEYCONFIG_THD_MAX ? DYNAMIC_KEYCONFIG_THD_MAX : dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_ABS_THD];
}

uint8_t dynamic_keyconfig_get_pressed_abs_thd(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_ABS_THD] > DYNAMIC_KEYCONFIG_THD_MAX ? DYNAMIC_KEYCONFIG_THD_MAX : dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_ABS_THD];
}

uint8_t dynamic_keyconfig_get_release_rel_thd(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_REL_THD] > DYNAMIC_KEYCONFIG_THD_MAX ? DYNAMIC_KEYCONFIG_THD_MAX : dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_REL_THD];
}

uint8_t dynamic_keyconfig_get_pressed_rel_thd(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    return dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_REL_THD] > DYNAMIC_KEYCONFIG_THD_MAX ? DYNAMIC_KEYCONFIG_THD_MAX : dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_REL_THD];
}

uint8_t dynamic_keyconfig_get_release_abs_thd_limit(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    uint8_t val = dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_ABS_THD];

    val = MIN(val, (DYNAMIC_KEYCONFIG_THD_MAX - THD_LIMIT));
    val = MAX(val, THD_LIMIT);
    return val;
}

uint8_t dynamic_keyconfig_get_pressed_abs_thd_limit(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    uint8_t val = dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_ABS_THD];

    val = MIN(val, (DYNAMIC_KEYCONFIG_THD_MAX - THD_LIMIT));
    val = MAX(val, THD_LIMIT);
    return val;
}

uint8_t dynamic_keyconfig_get_release_rel_thd_limit(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    uint8_t val = dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_REL_THD];

    val = MIN(val, (DYNAMIC_KEYCONFIG_THD_MAX - THD_LIMIT));
    val = MAX(val, THD_LIMIT);
    return val;
}

uint8_t dynamic_keyconfig_get_pressed_rel_thd_limit(uint8_t row, uint8_t col)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return KCFG_NO;
    }

    uint8_t val = dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_REL_THD];

    val = MIN(val, (DYNAMIC_KEYCONFIG_THD_MAX - THD_LIMIT));
    val = MAX(val, THD_LIMIT);
    return val;
}

void dynamic_keyconfig_set_flag(uint8_t row, uint8_t col, uint8_t flag)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG] = flag;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_flag_global(uint8_t row, uint8_t col, bool global)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    ((keyconfig_flag_t *)&dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG])->global = global;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_flag_pole(uint8_t row, uint8_t col, bool pole)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    ((keyconfig_flag_t *)&dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG])->pole = pole;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_flag_type(uint8_t row, uint8_t col, bool type)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    ((keyconfig_flag_t *)&dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG])->type = type;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_flag_model(uint8_t row, uint8_t col, uint8_t model)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    ((keyconfig_flag_t *)&dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG])->model = model;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_flag_mode(uint8_t row, uint8_t col, uint8_t mode)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    ((keyconfig_flag_t *)&dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG])->mode = mode;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FLAG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FLAG]);
}

void dynamic_keyconfig_set_noise_avg(uint8_t row, uint8_t col, uint8_t noise_avg)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_NOISE_AVG] = noise_avg;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_NOISE_AVG), dynamic_keyconfigs[row][col][KEYCFG_IDX_NOISE_AVG]);
}

void dynamic_keyconfig_set_full_release_avg(uint8_t row, uint8_t col, uint8_t full_release_avg)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_RELEASE_AVG] = full_release_avg;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FULL_RELEASE_AVG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_RELEASE_AVG]);
}

void dynamic_keyconfig_set_full_pressed_avg(uint8_t row, uint8_t col, uint8_t full_pressed_avg)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_PRESSED_AVG] = full_pressed_avg;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_FULL_PRESSED_AVG), dynamic_keyconfigs[row][col][KEYCFG_IDX_FULL_PRESSED_AVG]);
}

void dynamic_keyconfig_set_release_abs_thd(uint8_t row, uint8_t col, uint8_t release_abs_thd)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_ABS_THD] = release_abs_thd;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_RELEASE_ABS_THD), dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_ABS_THD]);
}

void dynamic_keyconfig_set_pressed_abs_thd(uint8_t row, uint8_t col, uint8_t pressed_abs_thd)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_ABS_THD] = pressed_abs_thd;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_PRESSED_ABS_THD), dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_ABS_THD]);
}

void dynamic_keyconfig_set_release_rel_thd(uint8_t row, uint8_t col, uint8_t release_rel_thd)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_REL_THD] = release_rel_thd;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_RELEASE_REL_THD), dynamic_keyconfigs[row][col][KEYCFG_IDX_RELEASE_REL_THD]);
}

void dynamic_keyconfig_set_pressed_rel_thd(uint8_t row, uint8_t col, uint8_t pressed_rel_thd)
{
    if ((row >= MATRIX_ROWS) ||
        (col >= MATRIX_COLS))
    {
        return;
    }

    dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_REL_THD] = pressed_rel_thd;
    eeprom_update_byte(dynamic_keyconfig_key_to_eeprom_address(row, col, KEYCFG_IDX_PRESSED_REL_THD), dynamic_keyconfigs[row][col][KEYCFG_IDX_PRESSED_REL_THD]);
}

void dynamic_keyconfig_get_buffer(uint16_t offset, uint16_t size, uint8_t *data)
{
    uint8_t *src = (uint8_t *)dynamic_keyconfigs + offset;
    uint8_t *dst = data;

    for (uint16_t i = 0; i < size; i++)
    {
        if (offset + i < sizeof(dynamic_keyconfigs))
        {
            *dst = *src;
        }
        else
        {
            *dst = KCFG_NO;
        }
        src++;
        dst++;
    }
}

void dynamic_keyconfig_set_buffer(uint16_t offset, uint16_t size, const uint8_t *data)
{
    const uint8_t *src = data;
    uint8_t *dst = (uint8_t *)dynamic_keyconfigs + offset;
    void *eeprom_dst = (void *)DYNAMIC_KEYCONFIG_EEPROM_ADDR + offset;

    for (uint16_t i = 0; i < size; i++)
    {
        if (offset + i < sizeof(dynamic_keyconfigs))
        {
            *dst = *src;
        }
        src++;
        dst++;
    }

    if (offset + size < sizeof(dynamic_keyconfigs))
    {
        eeprom_update_block(data, eeprom_dst, size);
    }
    else
    {
        eeprom_update_block(data, eeprom_dst, sizeof(dynamic_keyconfigs) - offset);
    }
}

void dynamic_keyconfig_reset(void)
{
    void *eeprom_dst = (void *)DYNAMIC_KEYCONFIG_EEPROM_ADDR;

    for (uint8_t row = 0; row < MATRIX_ROWS; row++)
    {
        for (uint8_t col = 0; col < MATRIX_COLS; col++)
        {
            for (uint8_t index = 0; index < KEYCFG_IDX_MAX; index++)
            {
                dynamic_keyconfigs[row][col][index] = keyconfigs[index][row][col];
            }
        }
    }

    eeprom_update_block(dynamic_keyconfigs, eeprom_dst, sizeof(dynamic_keyconfigs));
    LOG_W("reset to default keyconfigs\r\n");
    dynamic_keyconfig_update();
}

void dynamic_keyconfig_update(void)
{
    void *eeprom_src = (void *)DYNAMIC_KEYCONFIG_EEPROM_ADDR;
    eeprom_read_block(dynamic_keyconfigs, eeprom_src, sizeof(dynamic_keyconfigs));
    LOG_I("update\r\n");
}

void dynamic_keyconfig_init(void)
{
    cmd_debug_dynamic_keyconfig_print = false;

    dynamic_keyconfig_update();
    LOG_I("initialize\r\n");
}

void dynamic_keyconfig_task(void)
{
    if (cmd_debug_dynamic_keyconfig_print)
    {
//        dynamic_keyconfig_print();
        cmd_debug_dynamic_keyconfig_print = false;
    }
}

#if defined(CONFIG_A_CHERRYSH) && CONFIG_A_CHERRYSH

static int cmd_dynamic_keyconfig_print(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    cmd_debug_dynamic_keyconfig_print = true;
    return 0;
}
CSH_CMD_EXPORT_ALIAS(cmd_dynamic_keyconfig_print, dynamic_keyconfig_print, );
#endif
#endif
