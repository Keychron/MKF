/* Copyright 2025 @ Keychron (https://www.keychron.com)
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
// bootloader_confirm.c
// Hold Esc+Tab for three seconds, then send a second host request to enter the bootloader.
// Locate the chord keys in the active keyboard layout at runtime.

#include "timer.h"
#include <string.h>
#include "bootloader_confirm.h"
#include "matrix.h"
#include "config.h"
#include "keychron_raw_hid.h"
#include "interface.h"
#include "log.h"
#include "action.h"
#include "hpm_romapi.h"
#include "eeprom_driver.h"
#include "rgb_matrix.h"
#include "keychron_common.h"
#include "raw_config.h"

#define BL_CONFIRM_HOLD_TIME_MS 3000 // Minimum chord hold time.
#define BL_CONFIRM_TIMEOUT_MS 60000  // Time allowed to complete the physical confirmation.
#define BL_CONFIRM_MAX_TRIGGERS 3
#define BL_AWAIT_CONFIRM_TIMEOUT_MS 1000 // Time allowed for the second host request.

#ifndef RAW_EPSIZE
#define RAW_EPSIZE HID_RAW_USAGE_OUT_SIZE
#endif

static bl_state_t bl_state = BL_IDLE;

// Matrix masks for the Esc and Tab positions.
static matrix_row_t esc_mask[MATRIX_ROWS];
static matrix_row_t tab_mask[MATRIX_ROWS];

static uint32_t hold_start = 0;
static uint32_t wait_start = 0;
static uint32_t host_confirm_start = 0;
static uint8_t bl_trigger_count = 0;

/*
 * Default implementation: notify host of state changes via raw HID and
 * perform the bootloader jump when confirmed.
 */
void bootloader_confirm_event(bl_state_t state)
{
    uint8_t resp[RAW_EPSIZE];
    memset(resp, 0, sizeof(resp));

    resp[0] = KC_MISC_CMD_GROUP;
    resp[1] = BOOTLOADER_JUMP;
    resp[2] = KC_SUCCESS;
    resp[3] = (uint8_t)state;

    interface_raw_send(resp, RAW_EPSIZE);
}

extern const uint16_t keymaps[][MATRIX_ROWS][MATRIX_COLS];
static void find_esc_tab_positions(void)
{
    memset(esc_mask, 0, sizeof(esc_mask));
    memset(tab_mask, 0, sizeof(tab_mask));

    for (int row = 0; row < MATRIX_ROWS; row++) {
        for (int col = 0; col < MATRIX_COLS; col++) {
            // Must use raw version to avoid keymap change
            uint16_t kc = keymaps[0][row][col];

            if (kc == KC_ESC) {
                esc_mask[row] |= (1u << col);
                LOG_I("esc r%d c%d\r\n", row, col);
            } else if (kc == KC_TAB) {
                tab_mask[row] |= (1u << col);
                LOG_I("tab r%d c%d\r\n", row, col);
            }
        }
    }
}

/* forward declarations for functions used below */
static bool esc_pressed(void);
static bool tab_pressed(void);

// ─────────────────────────────────────────────
// Enter the state that waits for the physical confirmation chord.
// The Raw HID BOOTLOADER_JUMP request starts confirmation.
// ─────────────────────────────────────────────
void bootloader_confirm_start(void)
{
    if (bl_state == BL_IDLE || bl_state == BL_TIMEOUT) {
        if (bl_trigger_count >= BL_CONFIRM_MAX_TRIGGERS) {
            bl_state = BL_EXCEEDED;
            bootloader_confirm_event(BL_EXCEEDED);
            LOG_I("BL_EXCEEDED\r\n");
        } else {
            find_esc_tab_positions();

            bl_trigger_count++;
            bl_state = BL_WAITING;
            wait_start = timer_read32();

            bootloader_confirm_event(BL_WAITING);
            LOG_I("bl_trigger_count %d\r\n", bl_trigger_count);
        }

        return;
    }

    bootloader_confirm_event(bl_state);
}

/*
 * Decide whether to block a key event while the confirmation flow is active.
 * Returns true to suppress the key event (both press and release).
 * Usage: call from process_record early and return false when this returns true.
 */
bool bootloader_confirm_block_key(keyrecord_t *record)
{
    /* Only block while in WAITING or HOLDING states. */
    if (bl_state == BL_HOLDING) {
        LOG_I("B");
        return true;
    }

    return false;
}

static bool esc_pressed(void)
{
    for (int row = 0; row < MATRIX_ROWS; row++) {
        if (matrix_get_row(row) & esc_mask[row])
            return true;
    }
    return false;
}

static bool tab_pressed(void)
{
    for (int row = 0; row < MATRIX_ROWS; row++) {
        if (matrix_get_row(row) & tab_mask[row])
            return true;
    }
    return false;
}

void bootloader_confirm_scan(void)
{
    /* Apply a separate one-second deadline to the second host request. */
    if (bl_state == BL_AWAIT_CONFIRM) {
        if (timer_read32() - host_confirm_start > BL_AWAIT_CONFIRM_TIMEOUT_MS) {
            bl_state = BL_IDLE;
            bootloader_confirm_event(BL_TIMEOUT);
            LOG_I("BL_AWAIT_CONFIRM_TIMEOUT\r\n");
        }
        return; /* The chord is no longer checked while awaiting the host. */
    }

    if (bl_state != BL_WAITING && bl_state != BL_HOLDING)
        return;

    uint32_t now = timer_read32();

    if (now - wait_start > BL_CONFIRM_TIMEOUT_MS) {
        bl_state = BL_TIMEOUT;
        bootloader_confirm_event(BL_TIMEOUT);
        LOG_I("BL_TIMEOUT\r\n");
        bl_state = BL_IDLE;
        return;
    }

    bool esc = esc_pressed();
    bool tab = tab_pressed();

    if (esc && tab) {
        // Start timing the chord on its first complete press.
        if (bl_state != BL_HOLDING) {
            bl_state = BL_HOLDING;
            LOG_I("BL_HOLDING\r\n");
            hold_start = now;
            bootloader_confirm_event(BL_HOLDING);
            // Release holding keys
            action_clr_all_keys();
        }

        // LOG_TRACE(" %d ", now - hold_start );

        if (now - hold_start >= BL_CONFIRM_HOLD_TIME_MS && bl_state == BL_HOLDING) {
            /* Wait for the host once the chord has been held long enough. */
            bl_state = BL_AWAIT_CONFIRM;
            LOG_I("BL_AWAIT_CONFIRM\r\n");
            bootloader_confirm_event(BL_AWAIT_CONFIRM);
            // Release keypress during holding
            action_clr_all_keys();
            /* A second BOOTLOADER_JUMP request completes confirmation. */
            host_confirm_start = now;
            LOG_I("host_confirm_start: %d\r\n", host_confirm_start);
        }
    } else {
        // Releasing either key before the hold completes resets the chord timer.
        if (bl_state == BL_HOLDING) {
            LOG_I("BL_WAITING\r\n");
            bl_state = BL_WAITING;
            bootloader_confirm_event(BL_WAITING);
        }
    }
}

void bootloader_confirm_rx(uint8_t *data, uint8_t length)
{
    if (bl_state == BL_AWAIT_CONFIRM) {
        /* Notify the host before erasing EEPROM and entering the ROM ISP bootloader. */
        bl_state = BL_CONFIRMED;
        LOG_I("BL_CONFIRMED_BY_HOST\r\n");
        bootloader_confirm_event(BL_CONFIRMED);
        action_clr_all_keys();
        /* small delay so host/UI can process the notification */
        wait_ms(100);
        //bootloader_jump();
        rgb_matrix_driver_shutdown();
        eeprom_driver_erase();
        api_boot_arg_t boot_arg = {
            .index = 0, .peripheral = API_BOOT_PERIPH_AUTO, .src = API_BOOT_SRC_ISP, .tag = API_BOOT_TAG};

        ROM_API_TABLE_ROOT->run_bootloader(&boot_arg);
        return;
    }

    /* Other requests begin the physical confirmation flow. */
    bootloader_confirm_start();
}
//void matrix_scan_kb(void) {
//    bootloader_confirm_scan();
//}
