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

#ifndef KB_LOG_H
#define KB_LOG_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* USB log command IDs. */
#define USB_LOG_CMD_DATA    0x01 /* Data report. */
#define USB_LOG_CMD_ACK     0x02  /* Acknowledgment report. */

/* Set to 1 to enable USB HID log output, 0 to disable (zero overhead). */
#define USB_LOG_ENABLE  0

/* USB log data report layout
 * [0]: Report ID (0x00).
 * [1]: Command (USB_LOG_CMD_DATA)
 * [2]: Payload length (up to 29 bytes in a 32-byte report).
 * [3 onward]: Log payload (ASCII text).
 */

#if USB_LOG_ENABLE
void usb_log_init(void);
bool usb_log_send(const char *data, uint8_t length);
void usb_log_printf(const char *fmt, ...);
bool usb_log_is_ready(void);
#define KB_LOG(fmt, ...) usb_log_printf(fmt, ##__VA_ARGS__)
#define KB_LOG_STR(str)  usb_log_send(str, strlen(str))
#else
static inline void usb_log_init(void)
{
}
static inline bool usb_log_is_ready(void)
{
    return false;
}
static inline bool usb_log_send(const char *d, uint8_t l)
{
    (void)d;
    (void)l;
    return false;
}
#define KB_LOG(...)      ((void)0)
#define KB_LOG_STR(str)  ((void)0)
#endif

#endif /* KB_LOG_H */
