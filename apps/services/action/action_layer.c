#define DBG_TAG "svc action_layer"

#include <limits.h>
#include <stdint.h>

#include "log.h"

#include "config.h"
#include "keyboard.h"
#include "action.h"
#include "encoder.h"
#include "util.h"
#include "action_layer.h"
#include "keychron_raw_hid.h"
#include "raw_config.h"
#include "interface.h"
#include "keychron_tap_dance.h"
#include "user_hooks.h"

bool debug_action_layer_print = false;
#ifdef KC_OSSW_ENABLE
layer_state_t default_layer_state = DEFAULT_BASE_LAYER_STATE;
#else
layer_state_t default_layer_state = 0;
#endif
/* Queries and asynchronous reports share the host's 0xFF capability probe. */
void layer_status_build(uint8_t *data)
{
    data[0] = KC_GET_DEFAULT_LAYER;
    data[1] = get_highest_layer(default_layer_state);
    data[2] = get_highest_layer(default_layer_state | layer_state);
#ifndef KB_WIN_ONLY
    const uint32_t mac = LAYER_STATE_BIT(MAC_BASE) | LAYER_STATE_BIT(MAC_FN);
    const uint32_t win = LAYER_STATE_BIT(WIN_BASE) | LAYER_STATE_BIT(WIN_FN);
    const uint32_t base = LAYER_STATE_BIT(data[1]);
    const uint32_t layers = UINT32_MAX >> (32 - DYNAMIC_KEYMAP_LAYER_COUNT);
    if (base & (mac | win)) {
        const uint32_t visible = layers & ~((base & mac) ? win : mac);
        data[3] = (base & mac) ? 1 : 2;
        for (uint8_t i = 0; i < 4; i++) {
            data[4 + i] = (uint8_t)(visible >> (8 * i));
        }
    }
#endif
}

static void layer_update_interval(void)
{
    uint8_t data[HID_RAW_USAGE_IN_SIZE];
    memset(data, 0xFF, sizeof(data));
    layer_status_build(data);
#ifdef KB_DIP_SHARED_PROFILE_LAYER
    (void)interface_raw_try_notify(data);
#else
    interface_raw_send(data, sizeof(data));
#endif
}

static void default_layer_state_set(layer_state_t state)
{
    if (debug_action_layer_print) {
        LOG_RF("default_layer_state: 0x%08x(%u) to 0x%08x(%u)\r\n", default_layer_state,
               get_highest_layer(default_layer_state), state, get_highest_layer(state));
    }
    default_layer_state = state;
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
    layer_update_interval();
#endif
#if defined(STRICT_LAYER_RELEASE)
    clear_keyboard_but_mods(); // To avoid stuck keys
#elif defined(SEMI_STRICT_LAYER_RELEASE)
    clear_keyboard_but_mods_and_keys(); // Don't reset held keys
#endif
}

/** \brief Default Layer Set
 *
 * Sets the default layer state.
 */
void default_layer_set(layer_state_t state)
{
    default_layer_state_set(state);
}

/** \brief Default Layer Or
 *
 * Turns on the default layer based on matching bits between specified layer and existing layer state
 */
void default_layer_or(layer_state_t state)
{
    default_layer_state_set(default_layer_state | state);
}
/** \brief Default Layer And
 *
 * Turns on default layer based on matching enabled bits between specified layer and existing layer state
 */
void default_layer_and(layer_state_t state)
{
    default_layer_state_set(default_layer_state & state);
}
/** \brief Default Layer Xor
 *
 * Turns on default layer based on non-matching bits between specified layer and existing layer state
 */
void default_layer_xor(layer_state_t state)
{
    default_layer_state_set(default_layer_state ^ state);
}

/** \brief Keymap Layer State
 */
layer_state_t layer_state = 0;

/** \brief Layer state set
 *
 * Sets the layer to match the specified state (a bitmask)
 */
void layer_state_set(layer_state_t state)
{
    state = layer_state_set_user(state);
    if (debug_action_layer_print) {
        LOG_RF("layer_state: 0x%08x(%u) to 0x%08x(%u)\r\n", layer_state, get_highest_layer(layer_state), state,
               get_highest_layer(state));
    }

    layer_state = state;
#if defined(STRICT_LAYER_RELEASE)
    clear_keyboard_but_mods(); // To avoid stuck keys
#elif defined(SEMI_STRICT_LAYER_RELEASE)
    clear_keyboard_but_mods_and_keys(); // Don't reset held keys
#endif
#ifdef SETTINGS_CHANGED_NOTIFY_ENABLE
    layer_update_interval();
#endif
}

/** \brief Layer clear
 *
 * Turn off all layers
 */
void layer_clear(void)
{
    layer_state_set(0);
}

/** \brief Layer state is
 *
 * Return whether the given state is on (it might still be shadowed by a higher state, though)
 */
bool layer_state_is(uint8_t layer)
{
    return layer_state_cmp(layer_state, layer);
}

/** \brief Layer state compare
 *
 * Used for comparing layers {mostly used for unit testing}
 */
bool layer_state_cmp(layer_state_t cmp_layer_state, uint8_t layer)
{
    if (!cmp_layer_state) {
        return layer == 0;
    }
    return (cmp_layer_state & ((layer_state_t)1 << layer)) != 0;
}

/** \brief Layer move
 *
 * Turns on the given layer and turn off all other layers
 */
void layer_move(uint8_t layer)
{
    layer_state_set((layer_state_t)1 << layer);
}

/** \brief Layer on
 *
 * Turns on given layer
 */
void layer_on(uint8_t layer)
{
    layer_state_set(layer_state | ((layer_state_t)1 << layer));
}

/** \brief Layer off
 *
 * Turns off given layer
 */
void layer_off(uint8_t layer)
{
    layer_state_set(layer_state & ~((layer_state_t)1 << layer));
}

/** \brief Layer invert
 *
 * Toggle the given layer (set it if it's unset, or unset it if it's set)
 */
void layer_invert(uint8_t layer)
{
    layer_state_set(layer_state ^ ((layer_state_t)1 << layer));
}

/** \brief Layer or
 *
 * Turns on layers based on matching bits between specified layer and existing layer state
 */
void layer_or(layer_state_t state)
{
    layer_state_set(layer_state | state);
}
/** \brief Layer and
 *
 * Turns on layers based on matching enabled bits between specified layer and existing layer state
 */
void layer_and(layer_state_t state)
{
    layer_state_set(layer_state & state);
}
/** \brief Layer xor
 *
 * Turns on layers based on non-matching bits between specified layer and existing layer state
 */
void layer_xor(layer_state_t state)
{
    layer_state_set(layer_state ^ state);
}

#if !defined(STRICT_LAYER_RELEASE)
/** \brief source layer cache
 */

uint8_t source_layers_cache[((MATRIX_ROWS * MATRIX_COLS) + (CHAR_BIT)-1) / (CHAR_BIT)][MAX_LAYER_BITS] = {{0}};
uint8_t encoder_source_layers_cache[(NUM_ENCODERS + (CHAR_BIT)-1) / (CHAR_BIT)][MAX_LAYER_BITS] = {{0}};

/** \brief update source layers cache impl
 *
 * Updates the supplied cache when changing layers
 */
void update_source_layers_cache_impl(uint8_t layer, uint16_t entry_number, uint8_t cache[][MAX_LAYER_BITS])
{
    const uint16_t storage_idx = entry_number / (CHAR_BIT);
    const uint8_t storage_bit = entry_number % (CHAR_BIT);
    for (uint8_t bit_number = 0; bit_number < MAX_LAYER_BITS; bit_number++) {
        cache[storage_idx][bit_number] ^=
            (-((layer & (1U << bit_number)) != 0) ^ cache[storage_idx][bit_number]) & (1U << storage_bit);
    }
}

/** \brief read source layers cache
 *
 * reads the cached keys stored when the layer was changed
 */
uint8_t read_source_layers_cache_impl(uint16_t entry_number, uint8_t cache[][MAX_LAYER_BITS])
{
    const uint16_t storage_idx = entry_number / (CHAR_BIT);
    const uint8_t storage_bit = entry_number % (CHAR_BIT);
    uint8_t layer = 0;

    for (uint8_t bit_number = 0; bit_number < MAX_LAYER_BITS; bit_number++) {
        layer |= ((cache[storage_idx][bit_number] & (1U << storage_bit)) != 0) << bit_number;
    }

    return layer;
}

/** \brief update encoder source layers cache
 *
 * Updates the cached encoders when changing layers
 */
void update_source_layers_cache(keypos_t key, uint8_t layer)
{
    if (key.row < MATRIX_ROWS && key.col < MATRIX_COLS) {
        const uint16_t entry_number = (uint16_t)(key.row * MATRIX_COLS) + key.col;
        update_source_layers_cache_impl(layer, entry_number, source_layers_cache);
    } else if (key.row == KEYLOC_ENCODER_CW || key.row == KEYLOC_ENCODER_CCW) {
        const uint16_t entry_number = key.col;
        update_source_layers_cache_impl(layer, entry_number, encoder_source_layers_cache);
    }
}

/** \brief read source layers cache
 *
 * reads the cached keys stored when the layer was changed
 */
uint8_t read_source_layers_cache(keypos_t key)
{
    if (key.row < MATRIX_ROWS && key.col < MATRIX_COLS) {
        const uint16_t entry_number = (uint16_t)(key.row * MATRIX_COLS) + key.col;
        return read_source_layers_cache_impl(entry_number, source_layers_cache);
    } else if (key.row == KEYLOC_ENCODER_CW || key.row == KEYLOC_ENCODER_CCW) {
        const uint16_t entry_number = key.col;
        return read_source_layers_cache_impl(entry_number, encoder_source_layers_cache);
    }
    return 0;
}
#endif

uint16_t keycode_for_key(uint8_t layer, keypos_t key)
{
    uint16_t keycode = KC_TRANSPARENT;

    if (key.row < MATRIX_ROWS && key.col < MATRIX_COLS) {
        uint16_t dance = tap_dance_keycode(layer, key);
        if (dance != KC_NO) {
            return dance;
        }
        keycode = dynamic_keymap_get_keycode(layer, key.row, key.col);
    } else if (key.row == KEYLOC_ENCODER_CW && key.col < NUM_ENCODERS) {
        keycode = dynamic_keymap_get_encoder(layer, key.col, 0);
    } else if (key.row == KEYLOC_ENCODER_CCW && key.col < NUM_ENCODERS) {
        keycode = dynamic_keymap_get_encoder(layer, key.col, 1);
    }

    return keycode;
}

uint16_t store_or_get_keycode(bool pressed, keypos_t key)
{
#if !defined(STRICT_LAYER_RELEASE)
    // if (disable_action_cache)
    // {
    //     return layer_switch_get_action(key);
    // }

    uint8_t layer;

    if (pressed) {
        layer = layer_switch_get_layer(key);
        update_source_layers_cache(key, layer);
    } else {
        layer = read_source_layers_cache(key);
    }

    return keycode_for_key(layer, key);
#else
    return layer_switch_get_action(key);
#endif
}

/** \brief Layer switch get layer
 *
 * Gets the layer based on key info
 */
uint8_t layer_switch_get_layer(keypos_t key)
{
    layer_state_t layers = layer_state | default_layer_state;
    /* check top layer first */
    for (int8_t i = MAX_LAYER - 1; i >= 0; i--) {
        if (layers & ((layer_state_t)1 << i)) {
            uint16_t keycode = keycode_for_key(i, key);
            if (keycode != KC_TRANSPARENT) {
                return i;
            }
        }
    }
    /* fall back to layer 0 */
    return 0;
}

uint16_t layer_switch_get_keycode(keypos_t key)
{
    return keycode_for_key(layer_switch_get_layer(key), key);
}

layer_state_t update_tri_layer_state(layer_state_t state, uint8_t layer1, uint8_t layer2, uint8_t layer3)
{
    layer_state_t mask12 = ((layer_state_t)1 << layer1) | ((layer_state_t)1 << layer2);
    layer_state_t mask3 = (layer_state_t)1 << layer3;
    return (state & mask12) == mask12 ? (state | mask3) : (state & ~mask3);
}

void update_tri_layer(uint8_t layer1, uint8_t layer2, uint8_t layer3)
{
    layer_state_set(update_tri_layer_state(layer_state, layer1, layer2, layer3));
}

static uint8_t oneshot_layer_data = 0;

inline uint8_t get_oneshot_layer(void)
{
    return oneshot_layer_data >> 3;
}
inline uint8_t get_oneshot_layer_state(void)
{
    return oneshot_layer_data & 0b111;
}

void set_oneshot_layer(uint8_t layer, uint8_t state)
{
    oneshot_layer_data = layer << 3 | state;
    layer_on(layer);
}

void reset_oneshot_layer(void)
{
    oneshot_layer_data = 0;
}

void clear_oneshot_layer_state(oneshot_fullfillment_t state)
{
    uint8_t start_state = oneshot_layer_data;
    oneshot_layer_data &= ~state;
    if ((!get_oneshot_layer_state() && start_state != oneshot_layer_data)) {
        layer_off(get_oneshot_layer());
        reset_oneshot_layer();
    }
}

bool is_oneshot_layer_active(void)
{
    return get_oneshot_layer_state();
}
