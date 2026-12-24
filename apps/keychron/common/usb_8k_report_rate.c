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

#include "config.h"
#include "usb_8k_report_rate.h"

#ifdef HSUSB_8K_ENABLE

#include "eeconfig.h"
#include "eeprom.h"
#include "keychron_common.h"
#include "log.h"
#include "usb_config.h"
#include "interface.h"
#include "raw_config.h"
#include "timer.h"
#include "matrix.h"
#include "rgb_matrix.h"
#include "action.h"
#include "usr_gpio.h"
#include "keychron_raw_hid.h"

#define MAX_REPORT_RATE_8K
#define CAP_REPORT_RATE      0b01111111 // Bitmask of supported report rates.
#define READ_ONLY            0x00             // 0 allows writes; 1 marks the setting read-only.

#ifdef DIP_3POS_FUNC_ENABLE
static uint8_t dip_report_rates[3] = {3, 2, 0}; //default:8k 2k 1k
static uint8_t dip_index = 0;
#endif

static uint8_t report_rate = 0;
static uint8_t poll_rating_set_val = 0;
static uint8_t sof_cnt[CONFIG_USBDEV_MAX_BUS] = {0};
uint8_t rate_combo = 0;
static uint8_t rate_ind_state = 0;
static uint32_t rate_ind_timer = 0;
static uint8_t rate_rgb_color = 0;
static bool rate_ind_rgb_was_enabled = false;
#ifdef MAX_REPORT_RATE_8K
uint8_t max_report_rate[2] = {0x40, 0x1f};
#endif

void report_rate_update_interval(void)
{

    uint8_t data[HID_RAW_USAGE_IN_SIZE] = {0xa7, 0x0d, 0, max_report_rate[0], max_report_rate[1],
                                            CAP_REPORT_RATE, 0, READ_ONLY};
    data[6] = report_rate;
    poll_rating_set_val = (0x01U << report_rate) - 1;
#ifdef KB_DIP_FIXED_1K_8K
    (void)interface_raw_try_notify(data);
#else
    interface_raw_send(data, sizeof(data));
#endif
}

void report_rate_reset(void)
{
#ifdef DIP_3POS_FUNC_ENABLE
    dip_index = 0;
    dip_report_rates[0] = 3;
    dip_report_rates[1] = 2;
    dip_report_rates[2] = 0;
    eeprom_update_block(dip_report_rates, (uint8_t *)(EECONFIG_BASE_3DIP_DATE), 3);
#endif
#ifdef KB_DEFAULT_REPORT_RATE
    report_rate = KB_DEFAULT_REPORT_RATE;
#elif defined(USB_LOG_ENABLE) && !defined(DIP_3POS_FUNC_ENABLE)
    report_rate = 0; /* 8 kHz */
#else
    report_rate = 3; /* 1 kHz */
#endif
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE), report_rate);
    report_rate_update_interval();
}

#ifdef DIP_3POS_FUNC_ENABLE
static uint8_t dip_selected_rate(void)
{
#ifdef KB_DIP_FIXED_1K_8K
    /* Physical positions override rates saved by older firmware. */
    return dip_index == 0 ? 3 : 0;
#else
    return dip_report_rates[dip_index];
#endif
}
#endif

void report_rate_init(void)
{
#ifdef DIP_3POS_FUNC_ENABLE
    uint8_t dip_sw_state = 0;
    if (dip_3pos_func_val_get() == DIP_REPORT_RATE) {
        dip_sw_state = get_3pos_dip_sw_state();
        switch (dip_sw_state) {
            case 1:
                dip_index = 0; //1kHz
                break;
            case 2:
#ifdef DIP_2POS_FUNC_ENABLE
                dip_index = 2; //8kHz
#else
                dip_index = 1; //2kHz
#endif
                break;
            case 3:
                dip_index = 2; //8kHz
                break;
            default:
                break;
        }
        if (!eeconfig_is_enabled()) {
            eeconfig_init();
        }
        eeprom_read_block(dip_report_rates, (uint8_t *)(EECONFIG_BASE_3DIP_DATE), 3);
        report_rate = dip_selected_rate();
        LOG_RF("report_rate_init %d\r\n", report_rate);
    } else {
        report_rate = eeprom_read_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE));
    }
#else
    if (!eeconfig_is_enabled()) {
        eeconfig_init();
    }
    report_rate = eeprom_read_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE));
#endif
    if (report_rate > 6) {
#ifdef KB_DEFAULT_REPORT_RATE
        report_rate = KB_DEFAULT_REPORT_RATE;
#else
        report_rate = 0; /* 0 = 8kHz (fallback) */
#endif
    }
    report_rate_update_interval();
}

static bool report_rate_get(uint8_t *data)
{
    data[1] = max_report_rate[0];
    data[2] = max_report_rate[1];
    data[3] = CAP_REPORT_RATE;
    data[4] = report_rate;
    for (uint8_t i = 5; i <= 15; i++) {
        data[i] = 0;
    }
    return true;
}

static bool report_rate_set(uint8_t *data, bool indcationt)
{
    if (data[0] > 6)
        return false;

    report_rate = data[0];
    eeprom_update_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE), report_rate);
    report_rate_update_interval();
    if (indcationt == true) {
        if (!rate_ind_timer) {
            rate_ind_rgb_was_enabled = rgb_matrix_is_enabled();
        }
        switch (report_rate) {
            case 3: /* 1K */
                rate_rgb_color = 1;
                break;
            case 2: /* 2K */
            case 1: /* 4K */
                rate_rgb_color = 2;
                break;
            case 0: /* 8K */
                rate_rgb_color = 3;
                break;
            default:
                rate_rgb_color = 1;
                break;
        }
        if (!rgb_matrix_is_enabled()) {
            rgb_matrix_enable_noeeprom();
        }
        rate_ind_timer = timer_read32();
        rate_ind_state = 0x80;
    }

    return true;
}

#ifdef REPORT_RATE_SWITCH_ENABLE
#define REPORT_RATE_SWITCH_DEBOUNCE_MS 50U

static gpio_pin_t report_rate_switch_pins[] = REPORT_RATE_SWITCH_PINS;
static uint8_t report_rate_switch_stable_raw;
static uint8_t report_rate_switch_candidate_raw;
static uint32_t report_rate_switch_timer;

static uint8_t report_rate_switch_read_raw(void)
{
    uint8_t z1 = gpio_state_read(report_rate_switch_pins[0]);
    uint8_t z2 = gpio_state_read(report_rate_switch_pins[1]);
    return (z2 << 1) | z1;
}

static bool report_rate_switch_decode(uint8_t raw, uint8_t *rate)
{
    switch (raw) {
        case 1: /* Z1 high, Z2 low; physical position is keyboard-specific. */
            *rate = REPORT_RATE_SWITCH_RAW_1_RATE;
            break;
        case 2: /* Z1 low, Z2 high; physical position is keyboard-specific. */
            *rate = REPORT_RATE_SWITCH_RAW_2_RATE;
            break;
        case 0: /* Both inputs low; physical position is keyboard-specific. */
            *rate = REPORT_RATE_SWITCH_RAW_0_RATE;
            break;
        case 3: /* Both inputs high; validity is keyboard-specific. */
            *rate = REPORT_RATE_SWITCH_RAW_3_RATE;
            break;
        default:
            return false;
    }

    return *rate <= 6;
}

static void report_rate_switch_apply(uint8_t raw, bool indication)
{
    uint8_t rate;

    if (!report_rate_switch_decode(raw, &rate)) {
        return;
    }

    report_rate_set(&rate, indication);
}

void report_rate_switch_init(void)
{
    for (uint8_t i = 0; i < sizeof(report_rate_switch_pins) / sizeof(report_rate_switch_pins[0]); i++) {
        gpio_pin_input_init(report_rate_switch_pins[i]);
    }

    report_rate_switch_stable_raw = report_rate_switch_read_raw();
    report_rate_switch_candidate_raw = report_rate_switch_stable_raw;
    report_rate_switch_timer = timer_read32();
    report_rate_switch_apply(report_rate_switch_stable_raw, false);
}

void report_rate_switch_task(void)
{
    uint8_t raw = report_rate_switch_read_raw();

    if (raw != report_rate_switch_candidate_raw) {
        report_rate_switch_candidate_raw = raw;
        report_rate_switch_timer = timer_read32();
    }

    if (report_rate_switch_candidate_raw != report_rate_switch_stable_raw &&
        timer_elapsed32(report_rate_switch_timer) >= REPORT_RATE_SWITCH_DEBOUNCE_MS) {
        report_rate_switch_stable_raw = report_rate_switch_candidate_raw;
        report_rate_switch_apply(report_rate_switch_stable_raw, rgb_matrix_is_enabled());
    }
}
#endif

#ifdef DIP_3POS_FUNC_ENABLE
static bool dip_report_rate_set(uint8_t *data, uint8_t index)
{
    if (data[0] > 6)
        return false;
    if (dip_3pos_func_val_get() == DIP_REPORT_RATE) {
        if (index > 2)
            return false;
        dip_report_rates[index] = data[0];
        report_rate = dip_report_rates[index];
        eeprom_update_byte((uint8_t *)(EECONFIG_BASE_3DIP_DATE + index), dip_report_rates[index]);
        eeprom_update_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE), report_rate);

    } else {
        report_rate = data[0];
        eeprom_update_byte((uint8_t *)(EECONFIG_BASE_HSUSB_REPORT_RATE), report_rate);
    }
    report_rate_update_interval();
    return true;
}
#endif

void report_rate_hid_rx(uint8_t *data, uint8_t length)
{
    (void)length;
    uint8_t cmd = data[1];
    bool success = true;

    switch (cmd) {
        case REPORT_RATE_GET:
            success = report_rate_get(&data[2]);
            break;

        case REPORT_RATE_SET:
#ifdef DIP_3POS_FUNC_ENABLE
            success = dip_report_rate_set(&data[2], dip_index);
#else
            success = report_rate_set(&data[2], false);
#endif
            break;

        default:
            data[0] = 0xFF;
            break;
    }

    data[2] = success ? 0 : 1;
}

#ifdef DIP_3POS_FUNC_ENABLE
static dip_switch_state_t report_rate_switch_state = {0, 0, 0, 300, get_3pos_dip_sw_state};

void report_rate_dip_set_task(void)
{
    uint8_t dip_sta = 0;
    static uint8_t dip_fun_sta_pre = DIP_REPORT_RATE;
    uint8_t dip_fun_sta = dip_3pos_func_val_get();
    if (dip_fun_sta == DIP_REPORT_RATE) {
        if (dip_fun_sta_pre != dip_fun_sta) {
            dip_sta = get_3pos_dip_sw_state();
            eeprom_read_block(dip_report_rates, (uint8_t *)(EECONFIG_BASE_3DIP_DATE), 3);
#ifdef KB_DIP_FIXED_1K_8K
            report_rate_switch_state.state_old = dip_sta;
            report_rate_switch_state.debounce_active = false;
#else
            report_rate = dip_selected_rate();
#endif
        } else {
            dip_sta = get_dip_state_debounce(&report_rate_switch_state);
        }
        if (dip_sta != 0xff) {
            switch (dip_sta) {
                case 1:
                    dip_index = 0; //1kHz
                    break;
                case 2:
#ifdef DIP_2POS_FUNC_ENABLE
                    dip_index = 2; //8kHz
#else
                    dip_index = 1; //2kHz
#endif
                    break;
                case 3:
                    dip_index = 2; //8kHz
                    break;
                default:
                    break;
            }
            uint8_t rate = dip_selected_rate();
            dip_report_rate_set(&rate, dip_index);
        }
    }
    dip_fun_sta_pre = dip_fun_sta;
}
#endif

extern void sof_cnt_triger_send(void);
void sof_fun_handle(uint8_t usbid)
{
    if (usbid >= CONFIG_USBDEV_MAX_BUS) {
        return;
    }
    sof_cnt[usbid]++;
    if (sof_cnt[usbid] > poll_rating_set_val) {
        sof_cnt_triger_send();
        sof_cnt[usbid] = 0;
    }
}

void sof_cnt_clear(uint8_t usbid)
{
    if (usbid >= CONFIG_USBDEV_MAX_BUS)
        return;
    //    sof_cnt[usbid] = 0;
}

/**********KC_K********************/
#ifndef RATE_TRIG_KEY_ROW
#define RATE_TRIG_KEY_ROW 3
#endif

#ifndef RATE_TRIG_KEY_COL
#define RATE_TRIG_KEY_COL 8
#endif
/**********KC_Z********************/
#ifndef RATE_1_KEY_ROW
#define RATE_1_KEY_ROW 4
#endif

#ifndef RATE_1_KEY_COL
#define RATE_1_KEY_COL 2
#endif
/**********KC_X********************/
#ifndef RATE_2_KEY_ROW
#define RATE_2_KEY_ROW 4
#endif

#ifndef RATE_2_KEY_COL
#define RATE_2_KEY_COL 3
#endif
/**********KC_C********************/
#ifndef RATE_3_KEY_ROW
#define RATE_3_KEY_ROW 4
#endif

#ifndef RATE_3_KEY_COL
#define RATE_3_KEY_COL 4
#endif
#define KEY_MASK(r, c) (virtual_matrix[r] & (1 << c))

void process_report_rate_select_combo(void)
{
    extern matrix_row_t virtual_matrix[MATRIX_ROWS];
    uint8_t rate_val = 0;
    if (rate_combo & KEY_PRESS_FN) {
        if ((rate_combo & KEY_PRESS_K) == 0 && KEY_MASK(RATE_TRIG_KEY_ROW, RATE_TRIG_KEY_COL)) {
            rate_combo |= KEY_PRESS_K;
        } else if ((rate_combo & KEY_PRESS_K) && KEY_MASK(RATE_TRIG_KEY_ROW, RATE_TRIG_KEY_COL) == 0) {

            rate_combo &= ~KEY_PRESS_K;
        }

        if ((rate_combo & KEY_PRESS_RATE_COMBO) == KEY_PRESS_RATE_COMBO) {
            // action_clr_all_keys();
            if (COUNT_PRESSED_KEYS() < 4) {
                if (KEY_MASK(RATE_1_KEY_ROW, RATE_1_KEY_COL)) {
                    rate_val = 3;
                    report_rate_set(&rate_val, true);
                    report_rate_update_interval();
                    rate_rgb_color = 1;
                } else if (KEY_MASK(RATE_2_KEY_ROW, RATE_2_KEY_COL)) {
                    rate_val = 1;
                    report_rate_set(&rate_val, true);
                    report_rate_update_interval();
                    rate_rgb_color = 2;
                } else if (KEY_MASK(RATE_3_KEY_ROW, RATE_3_KEY_COL)) {
                    rate_val = 0;
                    report_rate_set(&rate_val, true);
                    report_rate_update_interval();
                    rate_rgb_color = 3;
                }
            }
        }
    }
}

bool process_record_report_rate(uint16_t keycode, keyrecord_t *record)
{
    extern matrix_row_t matrix[MATRIX_ROWS];
    switch (keycode) {
        case MO(0)... MO(15):
            if (record->event.pressed)
                rate_combo |= KEY_PRESS_FN;
            else
                rate_combo &= ~KEY_PRESS_FN;
            break;

        default:
            break;
    }
    // if((rate_combo & KEY_PRESS_FN) && (matrix[RATE_TRIG_KEY_ROW] & (1 << RATE_TRIG_KEY_COL)))
    // {
    //    return false;
    // }
    return true;
}

void report_rate_indication(void)
{

    if (rate_ind_timer && timer_elapsed32(rate_ind_timer) > 250) {
        rate_ind_timer = timer_read32();
        if ((rate_ind_state++) > 0x85) {
            rate_ind_timer = rate_ind_state = 0;
            eeprom_read_block(&rgb_matrix_config, EECONFIG_RGB_MATRIX, sizeof(rgb_matrix_config));
            if (!rgb_matrix_config.mode) {
                eeconfig_update_rgb_matrix_default();
            }
            if (!rate_ind_rgb_was_enabled) {
                rgb_matrix_disable_noeeprom();
            }
        } else {
            rate_ind_timer = timer_read32();
        }
    }
    if (rate_ind_state & 0x80) {
        if (rate_rgb_color == 1) //1K
        {
            rgb_matrix_set_color_all(0, 0, rate_ind_state % 2 ? 255 : 0);
        } else if (rate_rgb_color == 2) //4K
        {
            rgb_matrix_set_color_all(0, rate_ind_state % 2 ? 255 : 0, 0);
        } else if (rate_rgb_color == 3) //8K
        {
            rgb_matrix_set_color_all(rate_ind_state % 2 ? 255 : 0, 0, 0);
        }
        if (rate_ind_state > 0x80 || rate_rgb_color < 1 || rate_rgb_color > 3)
            return;
        static uint8_t report_rate_led_list[3] = REPORT_RATE_LED_MATRIX_LIST;
        rgb_matrix_set_color(report_rate_led_list[rate_rgb_color - 1], rate_ind_state % 2 ? 0 : 255,
                             rate_ind_state % 2 ? 0 : 255, rate_ind_state % 2 ? 0 : 255);
    }
}
#endif
