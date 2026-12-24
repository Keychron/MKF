/* Copyright 2024 @ Keychron (https://www.keychron.com)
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

#include "kb_log.h"
#include "interface.h"
#include "raw_config.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

#if USB_LOG_ENABLE

/* USB logging state. */
static bool usb_log_enabled = false;

/* Scratch buffer for formatted log messages. */
static char log_buffer[256];

void usb_log_init(void)
{
    usb_log_enabled = true;
}

bool usb_log_is_ready(void)
{
    return usb_log_enabled;
}

bool usb_log_send(const char *data, uint8_t length)
{
    if (!usb_log_enabled || data == NULL || length == 0) {
        return false;
    }

    /* Reserve three bytes in each report for the header. */
    const uint8_t max_payload = HID_RAW_USAGE_IN_SIZE - 3;

    uint8_t report[HID_RAW_USAGE_IN_SIZE];
    memset(report, 0, sizeof(report));

    /* Write the report ID, command, and payload length. */
    report[0] = 0x00;                                          /* Report ID */
    report[1] = USB_LOG_CMD_DATA;                              /* Command */
    report[2] = (length > max_payload) ? max_payload : length; /* Data Size */

    memcpy(&report[3], data, report[2]);

    interface_raw_send(report, HID_RAW_USAGE_IN_SIZE);

    return true;
}

void usb_log_printf(const char *fmt, ...)
{
    if (!usb_log_enabled || fmt == NULL) {
        return;
    }

    va_list args;
    va_start(args, fmt);

    int written = vsnprintf(log_buffer, sizeof(log_buffer), fmt, args);
    va_end(args);

    if (written <= 0) {
        return;
    }

    /* The formatted string may have been truncated to fit the buffer. */
    size_t length = (written < sizeof(log_buffer)) ? written : sizeof(log_buffer) - 1;

    /* Split the text into report-sized chunks. */
    const uint8_t max_payload = HID_RAW_USAGE_IN_SIZE - 3;
    size_t offset = 0;

    while (offset < length) {
        size_t chunk_size = (length - offset > max_payload) ? max_payload : length - offset;
        usb_log_send(&log_buffer[offset], chunk_size);
        offset += chunk_size;

        /* Pace successive reports to give the host time to process them. */
        if (offset < length) {

            for (volatile int i = 0; i < 10000; i++)
                ;
        }
    }
}

#endif /* USB_LOG_ENABLE */
