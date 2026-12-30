#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "eeprom.h"
#include "eeconfig.h"
#include "eeprom_driver.h"
#include "analog_matrix_eeconfig.h"
#include "user_hooks.h"

#include "analog_matrix_type.h"
#include "dynamic_keymap.h"
#include "eeconfig_tap_dance.h"
#include <stddef.h>

// Fingerprint the storage layout, not the firmware version, build date or default values.
static uint32_t layout_crc32(void)
{
    static const uint32_t layout[] = {
        MATRIX_ROWS, MATRIX_COLS, PROFILE_COUNT, OKMC_COUNT, SOCD_COUNT,
        EECONFIG_BASE_SIZE, sizeof(calibrated_value_t), OFFSET_PROFILES_START,
        sizeof(analog_matrix_profile_t), offsetof(analog_matrix_profile_t, okmc),
        offsetof(analog_matrix_profile_t, socd), offsetof(analog_matrix_profile_t, name),
        OFFSET_CURVE_PTS_START, OFFSET_GAME_CONTROLLER_MODE_START, OFFSET_CURVE_INDEX_START,
        VIA_EEPROM_LAYOUT_OPTIONS_ADDR, VIA_EEPROM_CONFIG_END,
        NUM_ENCODERS, DYNAMIC_KEYMAP_LAYER_COUNT, DYNAMIC_KEYMAP_ENCODER_EEPROM_ADDR,
        DYNAMIC_KEYMAP_EEPROM_ADDR, DYNAMIC_KEYMAP_MACRO_EEPROM_ADDR, DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE,
        EECONFIG_BASE_LATCHING_KEY, __EECONFIG_SIZE_LATCHING_KEY, REPEAT_CONFIG_END, EECONFIG_SIZE_TAP_DANCE,
        CUSTOM_RGB_EEPROM_ADDR, RGB_EEPROM_LED_COUNT, RGB_MATRIX_LED_COUNT, EECONFIG_SIZE_CUSTOM_RGB,
    };

    uint32_t crc = UINT32_MAX;
    for (size_t i = 0; i < sizeof(layout); ++i) {
        crc ^= ((const uint8_t *)layout)[i];
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320u : 0);
    }
    // The wear-leveling cache reads as zero after erase. Reserve both blank values.
    crc = ~crc;
    return (crc == 0 || crc == UINT32_MAX) ? 1 : crc;
}

static volatile bool layout_reset_pending;

bool eeconfig_layout_pending(void)
{
    return layout_reset_pending;
}

bool eeconfig_prepare_layout(bool force_reset)
{
    layout_reset_pending = force_reset || !eeconfig_is_enabled() ||
                           eeprom_read_dword(EEPROM_LAYOUT_CRC_ADDR) != layout_crc32();
    if (layout_reset_pending && !eeprom_driver_erase()) {
        layout_reset_pending = false;
        return false;
    }
    return true;
}

bool eeconfig_commit_layout(void)
{
    // Both startup and factory reset must finish restoring profiles and
    // calibration before a subsequent boot can accept the new layout.
    bool enabled = eeconfig_is_enabled();
    if (layout_reset_pending && enabled && eeprom_driver_is_ok())
        eeprom_update_dword(EEPROM_LAYOUT_CRC_ADDR, layout_crc32());
    layout_reset_pending = false;
    return enabled && eeprom_driver_is_ok();
}

void eeconfig_init(void)
{
    if (!layout_reset_pending && eeprom_driver_is_ok() && !eeprom_driver_erase())
        return;

    eeconfig_enable();
    eeprom_update_dword(EECONFIG_DEBUG, 0);
#ifdef KC_OSSW_ENABLE
    eeprom_update_byte(EECONFIG_DEFAULT_LAYER, DEFAULT_BASE_LAYER_STATE);
#else
    eeprom_update_byte(EECONFIG_DEFAULT_LAYER, 0);
#endif
    eeprom_update_word(EECONFIG_KEYMAP, 0x1400);
    eeprom_update_byte(EECONFIG_BACKLIGHT, 0);
    eeprom_update_byte(EECONFIG_AUDIO, 0xFD);
    eeprom_update_dword(EECONFIG_RGBLIGHT, 0);
    eeprom_update_byte(EECONFIG_UNICODEMODE, 0);
    eeprom_update_byte(EECONFIG_STENOMODE, 0);
#ifdef KB_DEFAULT_REPORT_RATE
    eeprom_update_byte(EECONFIG_BASE_HSUSB_REPORT_RATE, KB_DEFAULT_REPORT_RATE);
#elif defined(USB_LOG_ENABLE)
    eeprom_update_byte(EECONFIG_BASE_HSUSB_REPORT_RATE, 0); /* 0 = 8kHz */
#else
    eeprom_update_byte(EECONFIG_BASE_HSUSB_REPORT_RATE, 3);
#endif
    eeprom_update_byte(EECONFIG_BASE_DEBOUNCE, 4);
    eeprom_update_byte(EECONFIG_BASE_DEBOUNCE + 1, 0);
    eeprom_update_byte(EECONFIG_BASE_3DIP_FUNC, 2);

    eeprom_update_byte(EECONFIG_VELOCIKEY, 0);
    uint64_t dummy = 0;
    eeprom_update_block(&dummy, EECONFIG_RGB_MATRIX, sizeof(uint64_t));
    eeprom_update_dword(EECONFIG_HAPTIC, 0);
    eeprom_update_byte(EECONFIG_RGBLIGHT_EXTENDED, 0);

    uint8_t dummy88[88];
    memset(dummy88, 0, sizeof(dummy88));
    eeprom_update_block(dummy88, EECONFIG_INDICATORS, sizeof(dummy88));
#if (EECONFIG_KB_DATA_SIZE) > 0
    eeconfig_init_kb_datablock();
#endif
#ifdef KEYCHRON_RGB_ENABLE
    extern void eeconfig_reset_custom_rgb(void);
    eeconfig_reset_custom_rgb();
#endif
#if defined(VIA_ENABLE)
    eeconfig_init_via();
#endif
    eeconfig_init_kb();
    eeconfig_init_user();
    eeconfig_init_post();
    // Standalone callers do not use the prepare/commit pair.
    if (!layout_reset_pending && eeprom_driver_is_ok())
        eeprom_update_dword(EEPROM_LAYOUT_CRC_ADDR, layout_crc32());
}

__attribute__((weak)) void eeconfig_init_post(void)
{
}

void eeconfig_enable(void)
{
    eeprom_update_word(EECONFIG_MAGIC, EECONFIG_MAGIC_NUMBER);
}

void eeconfig_disable(void)
{
    eeprom_driver_erase();
    eeprom_update_word(EECONFIG_MAGIC, EECONFIG_MAGIC_NUMBER_OFF);
}

bool eeconfig_is_enabled(void)
{
    return eeprom_read_word(EECONFIG_MAGIC) == EECONFIG_MAGIC_NUMBER;
}

bool eeconfig_is_disabled(void)
{
    return !eeconfig_is_enabled();
}

uint32_t eeconfig_read_debug(void)
{
    return eeprom_read_dword(EECONFIG_DEBUG);
}

void eeconfig_update_debug(uint32_t val)
{
    eeprom_update_dword(EECONFIG_DEBUG, val);
}

uint8_t eeconfig_read_default_layer(void)
{
    return eeprom_read_byte(EECONFIG_DEFAULT_LAYER);
}

void eeconfig_update_default_layer(uint8_t val)
{
    eeprom_update_byte(EECONFIG_DEFAULT_LAYER, val);
}

uint16_t eeconfig_read_keymap(void)
{
    return eeprom_read_word(EECONFIG_KEYMAP);
}

void eeconfig_update_keymap(uint16_t val)
{
    eeprom_update_word(EECONFIG_KEYMAP, val);
}

uint8_t eeconfig_read_audio(void)
{
    return eeprom_read_byte(EECONFIG_AUDIO);
}

void eeconfig_update_audio(uint8_t val)
{
    eeprom_update_byte(EECONFIG_AUDIO, val);
}

uint32_t eeconfig_read_haptic(void)
{
    return eeprom_read_dword(EECONFIG_HAPTIC);
}

void eeconfig_update_haptic(uint32_t val)
{
    eeprom_update_dword(EECONFIG_HAPTIC, val);
}

bool eeconfig_read_handedness(void)
{
    return !!eeprom_read_byte(EECONFIG_HANDEDNESS);
}

void eeconfig_update_handedness(bool val)
{
    eeprom_update_byte(EECONFIG_HANDEDNESS, !!val);
}

bool eeconfig_is_kb_datablock_valid(void)
{
    return eeprom_read_dword(EECONFIG_KEYBOARD) == (EECONFIG_KB_DATA_VERSION);
}

void eeconfig_read_kb_datablock(void *data)
{
    if (eeconfig_is_kb_datablock_valid()) {
        eeprom_read_block(data, EECONFIG_KB_DATABLOCK, (EECONFIG_KB_DATA_SIZE));
    } else {
        memset(data, 0, (EECONFIG_KB_DATA_SIZE));
    }
}

void eeconfig_update_kb_datablock(const void *data)
{
    eeprom_update_dword(EECONFIG_KEYBOARD, (EECONFIG_KB_DATA_VERSION));
    //    eeprom_update_block(data, EECONFIG_KB_DATABLOCK, (EECONFIG_KB_DATA_SIZE));
}

__attribute__((weak)) void eeconfig_init_kb_datablock(void)
{
    uint8_t dummy_kb[(EECONFIG_KB_DATA_SIZE)] = {0};
    eeconfig_update_kb_datablock(dummy_kb);
}

bool eeconfig_is_user_datablock_valid(void)
{
    return eeprom_read_dword(EECONFIG_USER) == (EECONFIG_USER_DATA_VERSION);
}

void eeconfig_read_user_datablock(void *data)
{
    if (eeconfig_is_user_datablock_valid()) {
        eeprom_read_block(data, EECONFIG_USER_DATABLOCK, (EECONFIG_USER_DATA_SIZE));
    } else {
        memset(data, 0, (EECONFIG_USER_DATA_SIZE));
    }
}

void eeconfig_update_user_datablock(const void *data)
{
    eeprom_update_dword(EECONFIG_USER, (EECONFIG_USER_DATA_VERSION));
    eeprom_update_block(data, EECONFIG_USER_DATABLOCK, (EECONFIG_USER_DATA_SIZE));
}

__attribute__((weak)) void eeconfig_init_user_datablock(void)
{
    uint8_t dummy_user[(EECONFIG_USER_DATA_SIZE)] = {0};
    eeconfig_update_user_datablock(dummy_user);
}

__attribute__((weak)) void eeconfig_keymap_read(void)
{
}
