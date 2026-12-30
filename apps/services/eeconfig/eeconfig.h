/*
Copyright 2013 Jun Wako <wakojun@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef __EECONFIG_H__
#define __EECONFIG_H__

#include <stdint.h>
#include <stdbool.h>
#include "eemap.h"

void eeconfig_init(void);
void eeconfig_init_post(void);
bool eeconfig_prepare_layout(bool force_reset);
bool eeconfig_layout_pending(void);
bool eeconfig_commit_layout(void);

void eeconfig_enable(void);
void eeconfig_disable(void);

bool eeconfig_is_enabled(void);
bool eeconfig_is_disabled(void);

uint32_t eeconfig_read_debug(void);
void eeconfig_update_debug(uint32_t val);

uint8_t eeconfig_read_audio(void);
void eeconfig_update_audio(uint8_t val);

uint8_t eeconfig_read_default_layer(void);
void eeconfig_update_default_layer(uint8_t val);

uint16_t eeconfig_read_keymap(void);
void eeconfig_update_keymap(uint16_t val);

uint32_t eeconfig_read_haptic(void);
void eeconfig_update_haptic(uint32_t val);

bool eeconfig_read_handedness(void);
void eeconfig_update_handedness(bool val);

bool eeconfig_is_enabled(void);
bool eeconfig_is_disabled(void);

void eeconfig_init(void);
void eeconfig_init_quantum(void);
void eeconfig_init_kb(void);
void eeconfig_init_user(void);

void eeconfig_enable(void);
void eeconfig_disable(void);

uint32_t eeconfig_read_kb(void);
void eeconfig_update_kb(uint32_t val);

uint32_t eeconfig_read_user(void);
void eeconfig_update_user(uint32_t val);

bool eeconfig_is_kb_datablock_valid(void);
void eeconfig_read_kb_datablock(void *data);
void eeconfig_update_kb_datablock(const void *data);
void eeconfig_init_kb_datablock(void);

bool eeconfig_is_user_datablock_valid(void);
void eeconfig_read_user_datablock(void *data);
void eeconfig_update_user_datablock(const void *data);
void eeconfig_init_user_datablock(void);

// Any "checked" debounce variant used requires implementation of:
//    -- bool eeconfig_check_valid_##name(void)
//    -- void eeconfig_post_flush_##name(void)
#define EECONFIG_DEBOUNCE_HELPER_CHECKED(name, offset, config)        \
    static uint8_t dirty_##name = false;                              \
                                                                      \
    static bool eeconfig_check_valid_##name(void);                    \
    static void eeconfig_post_flush_##name(void);                     \
                                                                      \
    static inline void eeconfig_init_##name(void)                     \
    {                                                                 \
        dirty_##name = true;                                          \
        if (eeconfig_check_valid_##name())                            \
        {                                                             \
            eeprom_read_block(&config, offset, sizeof(config));       \
            dirty_##name = false;                                     \
        }                                                             \
    }                                                                 \
    static inline void eeconfig_flush_##name(bool force)              \
    {                                                                 \
        if (force || dirty_##name)                                    \
        {                                                             \
            eeprom_update_block(&config, offset, sizeof(config));     \
            eeconfig_post_flush_##name();                             \
            dirty_##name = false;                                     \
        }                                                             \
    }                                                                 \
    static inline void eeconfig_flush_##name##_task(uint16_t timeout) \
    {                                                                 \
        static uint16_t flush_timer = 0;                              \
        if (timer_elapsed(flush_timer) > timeout)                     \
        {                                                             \
            eeconfig_flush_##name(false);                             \
            flush_timer = timer_read();                               \
        }                                                             \
    }                                                                 \
    static inline void eeconfig_flag_##name(bool v)                   \
    {                                                                 \
        dirty_##name |= v;                                            \
    }                                                                 \
    static inline void eeconfig_write_##name(typeof(config) *conf)    \
    {                                                                 \
        if (memcmp(&config, conf, sizeof(config)) != 0)               \
        {                                                             \
            memcpy(&config, conf, sizeof(config));                    \
            eeconfig_flag_##name(true);                               \
        }                                                             \
    }

#define EECONFIG_DEBOUNCE_HELPER(name, offset, config)     \
    EECONFIG_DEBOUNCE_HELPER_CHECKED(name, offset, config) \
                                                           \
    static bool eeconfig_check_valid_##name(void)          \
    {                                                      \
        return true;                                       \
    }                                                      \
    static void eeconfig_post_flush_##name(void) {}

#endif
