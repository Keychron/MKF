#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "eeprom.h"
#include "eeconfig.h"
#include "eeprom_driver.h"
#include "analog_matrix_eeconfig.h"
#include "user_hooks.h"

#if defined(VIA_ENABLE)
bool via_eeprom_is_valid(void);
void via_eeprom_set_valid(bool valid);
void eeconfig_init_via(void);
#endif

void eeconfig_init(void)
{
    eeprom_driver_erase();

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
    // Invalidate VIA eeprom config, and then reset.
    // Just in case if power is lost mid init, this makes sure that it pets
    // properly re-initialized.
    via_eeprom_set_valid(false);
    eeconfig_init_via();
#endif
    eeconfig_init_kb();
    eeconfig_init_user();
    eeconfig_init_post();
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
    uint16_t en_val = 0;
    bool is_eeprom_enabled = 0;
    en_val = eeprom_read_word(EECONFIG_MAGIC);
    if (en_val == EECONFIG_MAGIC_NUMBER) {
        is_eeprom_enabled = 1;
    } else {
        is_eeprom_enabled = 0;
    }
    //#ifdef VIA_ENABLE
    //    if (is_eeprom_enabled)
    //    {
    //        is_eeprom_enabled = via_eeprom_is_valid();
    //    }
    //#endif
    return is_eeprom_enabled;
}

bool eeconfig_is_disabled(void)
{
    bool is_eeprom_disabled = (eeprom_read_word(EECONFIG_MAGIC) == EECONFIG_MAGIC_NUMBER_OFF);
#ifdef VIA_ENABLE
    if (!is_eeprom_disabled) {
        is_eeprom_disabled = !via_eeprom_is_valid();
    }
#endif
    return is_eeprom_disabled;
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