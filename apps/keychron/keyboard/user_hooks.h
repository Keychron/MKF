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
 * @file user_hooks.h
 * @brief Hooks for keyboard initialization, key events, layer changes and periodic tasks.
 *
 * Define each hook at most once per build, in keyboard.c or keymap.c.
 */

#pragma once

#include "action.h"
#include "action_layer.h"

/** Called once near the end of keyboard initialization, after layer setup. */
void keyboard_post_init_user(void);

/** Called for presses and releases that pass keyboard preprocessing.
 * Return false to consume the event and skip normal processing and the post hook. */
bool process_record_user(uint16_t keycode, keyrecord_t *record);

/** Called after normal action processing. Mouse keys and events consumed
 * by earlier handlers do not reach this hook. */
void post_process_record_user(uint16_t keycode, keyrecord_t *record);

/** Runs each keyboard task iteration before the watchdog refresh. Keep it nonblocking. */
void housekeeping_task_user(void);

/** Return the layer mask to apply before the new state becomes active. */
layer_state_t layer_state_set_user(layer_state_t state);

/** Called by eeconfig_init() to initialize user settings, not on every boot. */
void eeconfig_init_user(void);
