// Copyright 2023 JoyLee (@itarze)
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Lucky65 V2 "via" keymap - 4-layer rebuild:
//
//   [_BASE]     daily driver
//   [_FUNCTION] Fn: F-keys, numpad, media, ` and ~
//   [_RGB]      RGB matrix control (bottom-row MO)
//   [_SYSTEM]   Caps double-hold: mode switch/pairing (IM_*), OS switch,
//               version info, bootloader, factory reset (Esc hold 5 s)
//
// The immobile/multimode library keeps handling BT/2.4G/USB tap switching,
// 3 s hold-pairing and 5 s factory reset on any layer (weak lkey_define).
// Battery bargraph/blink, charging state machine and 0% auto power-off kept.

#include QMK_KEYBOARD_H
#include "immobile.h"
#include "color.h"
#include "version.h"

enum layer_names {
    _BASE = 0,
    _FUNCTION,
    _RGB,
    _SYSTEM
};

//============Tap Dance============//
#ifdef TAP_DANCE_ENABLE
typedef enum {
    TD_NONE,
    TD_UNKNOWN,
    TD_SINGLE_TAP,
    TD_SINGLE_HOLD,
    TD_DOUBLE_TAP,
    TD_DOUBLE_HOLD
} td_state_t;

typedef struct {
    bool is_press_action;
    uint8_t state;
} td_tap_t;

// Tap dance keycodes
enum {
    TD_CAPS
};

td_state_t cur_dance(tap_dance_state_t *state);
void ql_finished(tap_dance_state_t *state, void *user_data);
void ql_reset(tap_dance_state_t *state, void *user_data);

// Determine the current tap dance state
td_state_t cur_dance(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (!state->pressed) return TD_SINGLE_TAP;
        else return TD_SINGLE_HOLD;
    } else if (state->count == 2) {
        if (!state->pressed) return TD_DOUBLE_TAP;
        else return TD_DOUBLE_HOLD;
    } else return TD_UNKNOWN;
}

static td_tap_t ql_tap_state = {
    .is_press_action = true,
    .state = TD_NONE
};

// Caps lock dance: tap = caps-off-if-on, double-tap = toggle,
// double-hold = _SYSTEM layer (released by ql_reset)
void ql_finished(tap_dance_state_t *state, void *user_data) {
    ql_tap_state.state = cur_dance(state);
    switch (ql_tap_state.state) {
        case TD_SINGLE_TAP:
            if (host_keyboard_led_state().caps_lock) {
                tap_code(KC_CAPS); // Disable caps if it's enabled
            }
            break;
        case TD_SINGLE_HOLD:
            break;
        case TD_DOUBLE_TAP:
            tap_code(KC_CAPS);
            break;
        case TD_DOUBLE_HOLD:
            layer_on(_SYSTEM);
            break;
    }
}

void ql_reset(tap_dance_state_t *state, void *user_data) {
    // If the key was held down and now is released then switch off the layer
    if (ql_tap_state.state >= TD_DOUBLE_HOLD) {
        layer_off(_SYSTEM);
    }
    ql_tap_state.state = TD_NONE;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, ql_finished, ql_reset),
};
#endif
//============Tap Dance End============//

void rgb_matrix_disable_user(void);
void rgb_matrix_enable_user(void);

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_ESC,      KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_DEL,  KC_MUTE,
        KC_TAB,      KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL,
        TD(TD_CAPS), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT,  KC_CALC,
        KC_LSFT,     KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   WIN_CPY,
        KC_LCTL,     KC_LGUI, KC_LALT, KC_SPC,  MO(_FUNCTION), KC_SPC, MO(_RGB), MO(_FUNCTION), KC_LEFT, KC_DOWN, KC_RGHT),

    [_FUNCTION] = LAYOUT(
        KC_TILD, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  ___ ,  ___ , KC_MPLY,
        KC_GRV,  ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    KC_P7,   KC_P8,   KC_P9,   ___ ,    ___ ,    ___ ,    WIN_VER, ___ ,
        ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    KC_P4,   KC_P5,   KC_P6,   ___ ,    ___ ,    KC_ENT,  KC_MYCM,
        ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    KC_P1,   KC_P2,   KC_P3,   ___ ,    ___ ,    KC_NUM,  KC_PGUP,
        ___ ,    ___ ,    ___ ,    ___ ,    ___ ,    KC_P0,   KC_PDOT, ___ ,    KC_HOME, KC_PGDN, KC_END),

    [_RGB] = LAYOUT(
        ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , RGB_TOG,
        ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , RGB_MOD,
        ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , RGB_SPI,
        ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , RGB_SPD,  RGB_VAI,
        ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , RGB_SAD, RGB_VAD, RGB_SAI),

    [_SYSTEM] = LAYOUT(
        EE_CLR,  ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , KC_SLEP,
        ___ ,    IM_BT1, IM_BT2, IM_BT3, IM_2G4, IM_USB, ___ , ___ , ___ , ___ , ___ , ___ , ___ , VRSN,   ___ ,
        ___ ,    ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , ___ , QK_MAKE, ___ ,
        ___ ,    ___ , ___ , MAC_VER, WIN_VER, QK_BOOT, NK_TOGG, ___ , ___ , ___ , ___ , ___ , KC_SCRL, ___ ,
        ___ ,    GU_TOGG, ___ , IM_BATQ, OS_WIN, ___ , ___ , OS_MAC, ___ , ___ , ___ ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [_BASE]     = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_FUNCTION] = { ENCODER_CCW_CW(KC_MPRV, KC_MNXT) },
    [_RGB]      = { ENCODER_CCW_CW(RGB_HUD, RGB_HUI) },
    [_SYSTEM]   = { ENCODER_CCW_CW(KC_NO,   KC_NO)   },
};
#endif
// clang-format on

#ifdef RGB_MATRIX_BLINK_ENABLE
void bat_indicators_hook(uint8_t index);

blink_rgb_t blink_rgbs[RGB_MATRIX_BLINK_COUNT] = {
    {.index = IM_MM_RGB_BLINK_INDEX_BT1, .interval = 250, .times = 1, .color = {.r = 0x00, .g = 0xFF, .b = 0x00}, .blink_cb = im_mm_rgb_blink_cb},
    {.index = IM_MM_RGB_BLINK_INDEX_BT2, .interval = 250, .times = 1, .color = {.r = 0x00, .g = 0xFF, .b = 0x00}, .blink_cb = im_mm_rgb_blink_cb},
    {.index = IM_MM_RGB_BLINK_INDEX_BT3, .interval = 250, .times = 1, .color = {.r = 0x00, .g = 0xFF, .b = 0x00}, .blink_cb = im_mm_rgb_blink_cb},
    {.index = IM_MM_RGB_BLINK_INDEX_2G4, .interval = 250, .times = 1, .color = {.r = 0x00, .g = 0xFF, .b = 0x00}, .blink_cb = im_mm_rgb_blink_cb},
    {.index = IM_MM_RGB_BLINK_INDEX_USB, .interval = 250, .times = 1, .color = {.r = 0xFF, .g = 0xFF, .b = 0xFF}, .blink_cb = im_mm_rgb_blink_cb},
    {.index = RGB_MATRIX_BLINK_INDEX_BAT, .interval = 500, .times = 3, .color = {.r = 0xFF, .g = 0x00, .b = 0x00}, .blink_cb = bat_indicators_hook},
    {.index = RGB_MATRIX_BLINK_INDEX_ALL, .interval = 500, .times = 5, .color = {.r = 100, .g = 100, .b = 100}, .blink_cb = NULL},
};
#endif

typedef enum {
    BAT_NORMAL,
    BAT_LOW,
    BAT_CHRGING,
    BAT_FULL,
} bat_statue_t;

static bat_statue_t bat_statue        = BAT_NORMAL;
static bool         bat_blink         = false;
static uint8_t      battery_full_flag = 1;
static uint8_t      battery_chrg_flag = 1;
static bool         full_flag         = false;
static bool         chrg_flag         = false;
static uint32_t     last_low_bat_time = 0;

#ifdef RGB_MATRIX_BLINK_INDEX_BAT
void bat_indicators_hook(uint8_t index) {
    if (mm_eeconfig.devs != DEVS_USB) {
        if ((!mm_eeconfig.charging) && (bts_info.bt_info.pvol > 0) && (bts_info.bt_info.pvol <= BATTERY_CAPACITY_LOW)) {
            rgb_matrix_blink_set_color(RGB_MATRIX_BLINK_INDEX_BAT, RGB_RED);
            rgb_matrix_blink_set_interval_times(index, 500, 3);
            bat_blink  = true;
            bat_statue = BAT_LOW;
        } else {
            bat_blink = false;
        }

        if ((bts_info.bt_info.pvol < 1U) && (!mm_eeconfig.charging)) {
            if (last_low_bat_time == 0) {
                last_low_bat_time = timer_read32();
            }
            if (timer_elapsed32(last_low_bat_time) > 10000) {
                last_low_bat_time = 0;
                im_set_power_off();
            }
        } else {
            last_low_bat_time = 0;
        }
    } else {
        bat_blink         = false;
        last_low_bat_time = 0;
    }

    rgb_matrix_blink_set(index);
}

bool rgb_matrix_blink_user(blink_rgb_t *blink_rgb) {
    if (blink_rgb->index == RGB_MATRIX_BLINK_INDEX_BAT) {
        return bat_blink;
    }
    return true;
}
#endif

typedef union {
    uint32_t raw;
    struct {
        uint8_t rgb_enable : 1;
        uint8_t rgb_status : 1;
        uint8_t rgb_brightness;
    };
} confinfo_t;

static confinfo_t confinfo;

#ifdef RGB_MATRIX_ENABLE
bool mm_get_rgb_enable(void) {
#    ifdef RGBLIGHT_ENABLE
    return confinfo.rgb_enable;
#    else
    return rgb_matrix_config.enable;
#    endif
}

void mm_set_rgb_enable(bool state) {
#    ifdef RGBLIGHT_ENABLE
    confinfo.rgb_enable = state;
    eeconfig_update_user(confinfo.raw);
#    else
    rgb_matrix_config.enable = state;
#    endif
}
#endif

void eeconfig_confinfo_default(void) {
    confinfo.rgb_enable     = 1;
    confinfo.rgb_status     = 0;
    confinfo.rgb_brightness = RGB_MATRIX_DEFAULT_VAL;
    eeconfig_update_user(confinfo.raw);
}

bool im_led_deinit_user(void) {
    writePin(RGB_DRIVER_EN_PIN, 0);
    writePin(POWER_DCDC_EN_PIN, 0);
    return true;
}

bool im_led_init_user(void) {
    writePin(POWER_DCDC_EN_PIN, 1);
    writePin(RGB_DRIVER_EN_PIN, 1);
    return true;
}

bool im_pre_init_user(void) {
    setPinInputHigh(CHRG_PIN);
    setPinInputHigh(FULL_PIN);
    setPinOutput(RGB_DRIVER_EN_PIN);
    setPinOutput(POWER_DCDC_EN_PIN);
    writePin(POWER_DCDC_EN_PIN, 1);
    return true;
}

static uint32_t readbat = 0;

bool im_init_user(void) {
    setPinOutput(RGB_DRIVER_EN_PIN);
    writePin(RGB_DRIVER_EN_PIN, 1);
    setPinInputHigh(CHRG_PIN);
    setPinInputHigh(FULL_PIN);

    confinfo.raw = eeconfig_read_user();
    if (!confinfo.raw) {
        eeconfig_confinfo_default();
    }

    // Sample initial charger pins immediately
    battery_chrg_flag = readPin(CHRG_PIN);
    battery_full_flag = readPin(FULL_PIN);
    readbat           = timer_read32();

#ifdef RGB_MATRIX_BLINK_INDEX_BAT
    rgb_matrix_blink_set(RGB_MATRIX_BLINK_INDEX_BAT);
#endif
    return true;
}

bool im_reset_settings_user(void) {
    eeconfig_confinfo_default();
    keymap_config.no_gui = 0;
    eeconfig_update_keymap(keymap_config.raw);

    rgb_matrix_blink_set_color(RGB_MATRIX_BLINK_INDEX_ALL, RGB_MATRIX_MAXIMUM_BRIGHTNESS, 0x0, 0x0);
    rgb_matrix_blink_set_interval_times(RGB_MATRIX_BLINK_INDEX_ALL, 500, 3);
    rgb_matrix_blink_set(RGB_MATRIX_BLINK_INDEX_ALL);
    return true;
}

// Battery / charging state machine (kept strictly out of RGB render loop)
bool im_loop_user(void) {
    if (timer_elapsed32(readbat) >= 1000) {
        readbat           = timer_read32();
        battery_chrg_flag = readPin(CHRG_PIN);
        battery_full_flag = readPin(FULL_PIN);

        if (!mm_eeconfig.charging) {
            // Cable unplugged: reset charging & full flags cleanly
            chrg_flag = false;
            full_flag = false;
            if ((bat_statue == BAT_CHRGING) || (bat_statue == BAT_FULL)) {
                bts_send_vendor(v_bat_stop_charging);
                bat_statue = BAT_NORMAL;
            }
        } else {
            // Cable plugged in
            if (!battery_full_flag) {
                full_flag = true;
                chrg_flag = false;
                if (bat_statue != BAT_FULL) {
                    bts_send_vendor(v_bat_full);
                    bat_statue = BAT_FULL;
                }
            } else if (!battery_chrg_flag) {
                full_flag = false;
                chrg_flag = true;
                if (bat_statue != BAT_CHRGING) {
                    bts_send_vendor(v_bat_charging);
                    bat_statue = BAT_CHRGING;
                }
            } else {
                chrg_flag = false;
            }
        }
    }
    return true;
}

void rgb_matrix_disable_user(void) {
    confinfo.rgb_status     = 1;
    confinfo.rgb_brightness = rgb_matrix_get_val();
    eeconfig_update_user(confinfo.raw);
    rgb_matrix_sethsv(rgb_matrix_get_hue(), rgb_matrix_get_sat(), 0);
}

void rgb_matrix_enable_user(void) {
    confinfo.rgb_status = 0;
    eeconfig_update_user(confinfo.raw);
    rgb_matrix_sethsv(rgb_matrix_get_hue(), rgb_matrix_get_sat(), confinfo.rgb_brightness);
}

bool im_mm_rgb_blink_hook_user(uint8_t index, mm_linker_rgb_t state) {
#if defined(RGB_MATRIX_BLINK_ENABLE) && defined(MULTIMODE_ENABLE)
    switch (state) {
        case mlrs_lback_succeed:
        case mlrs_pair_succeed: {
            im_mm_rgb_blink_set_state(mlrs_none);
            return true;
        } break;
        default:
            break;
    }
#endif
    return true;
}

bool im_process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case IM_BT1:
            if (record->event.pressed && (mm_eeconfig.devs == DEVS_BT1) && (im_mm_rgb_blink_get_state() == mlrs_none)) {
                rgb_matrix_blink_set_color(IM_MM_RGB_BLINK_INDEX_BT1, IM_MM_LBACK_COLOR_BT1);
                rgb_matrix_blink_set_interval_times(IM_MM_RGB_BLINK_INDEX_BT1, 200, 2);
                rgb_matrix_blink_set(IM_MM_RGB_BLINK_INDEX_BT1);
            }
            return true;

        case IM_BT2:
            if (record->event.pressed && (mm_eeconfig.devs == DEVS_BT2) && (im_mm_rgb_blink_get_state() == mlrs_none)) {
                rgb_matrix_blink_set_color(IM_MM_RGB_BLINK_INDEX_BT2, IM_MM_LBACK_COLOR_BT2);
                rgb_matrix_blink_set_interval_times(IM_MM_RGB_BLINK_INDEX_BT2, 200, 2);
                rgb_matrix_blink_set(IM_MM_RGB_BLINK_INDEX_BT2);
            }
            return true;

        case IM_BT3:
            if (record->event.pressed && (mm_eeconfig.devs == DEVS_BT3) && (im_mm_rgb_blink_get_state() == mlrs_none)) {
                rgb_matrix_blink_set_color(IM_MM_RGB_BLINK_INDEX_BT3, IM_MM_LBACK_COLOR_BT3);
                rgb_matrix_blink_set_interval_times(IM_MM_RGB_BLINK_INDEX_BT3, 200, 2);
                rgb_matrix_blink_set(IM_MM_RGB_BLINK_INDEX_BT3);
            }
            return true;

        case IM_2G4:
            if (record->event.pressed && (mm_eeconfig.devs == DEVS_2G4) && (im_mm_rgb_blink_get_state() == mlrs_none)) {
                rgb_matrix_blink_set_color(IM_MM_RGB_BLINK_INDEX_2G4, IM_MM_LBACK_COLOR_2G4);
                rgb_matrix_blink_set_interval_times(IM_MM_RGB_BLINK_INDEX_2G4, 200, 2);
                rgb_matrix_blink_set(IM_MM_RGB_BLINK_INDEX_2G4);
            }
            return true;

        case IM_USB:
            if (record->event.pressed && (mm_eeconfig.devs == DEVS_USB) && (im_mm_rgb_blink_get_state() == mlrs_none)) {
                rgb_matrix_blink_set_color(IM_MM_RGB_BLINK_INDEX_USB, IM_MM_PAIR_COLOR_USB);
                rgb_matrix_blink_set_interval_times(IM_MM_RGB_BLINK_INDEX_USB, 200, 2);
                rgb_matrix_blink_set(IM_MM_RGB_BLINK_INDEX_USB);
            }
            return true;

        case IM_BATQ:
            return (mm_eeconfig.devs != DEVS_USB);

        case VRSN:
            if (record->event.pressed) {
                send_string_with_delay_P(PSTR(QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION ", Built on: " QMK_BUILDDATE), TAP_CODE_DELAY);
            }
            return false;

        case WIN_VER:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_PAUS));
            }
            return false;

        case MAC_VER:
            if (record->event.pressed) {
                tap_code16(LGUI(KC_F1));
            }
            return false;

        case WIN_CPY:
            if (record->event.pressed) {
                tap_code16(LALT(KC_PSCR));
            }
            return false;

        // OS switch: core-level LGUI/LALT swap, persisted in keymap_config.
        // Idempotent - pressing the already-active OS key does nothing.
        case OS_WIN:
            if (record->event.pressed && keymap_config.swap_lalt_lgui) {
                keymap_mac_toggle();
            }
            return false;

        case OS_MAC:
            if (record->event.pressed && !keymap_config.swap_lalt_lgui) {
                keymap_mac_toggle();         // Swap to macOS layout (persisted)
                keymap_config.no_gui = 0;    // Free the Win key for macOS Cmd
                eeconfig_update_keymap(keymap_config.raw);
            }
            return false;

        default:
            break;
    }

    return true;
}

#ifdef RGB_MATRIX_ENABLE
#    ifndef RGB_MATRIX_BAT_VAL
#        define RGB_MATRIX_BAT_VAL RGB_MATRIX_MAXIMUM_BRIGHTNESS
#    endif

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (host_keyboard_led_state().caps_lock) {
        RGB_MATRIX_INDICATOR_SET_COLOR(38, 0xFF, 0xFF, 0xFF); // Caps Lock (69-LED map)
    }

    if (chrg_flag && !full_flag) {
        RGB_MATRIX_INDICATOR_SET_COLOR(RGB_MATRIX_BLINK_INDEX_BAT, 0x00, 0x00, 0xFF);
    }

    if (keymap_config.no_gui) {
        RGB_MATRIX_INDICATOR_SET_COLOR(4, 0xFF, 0xFF, 0xFF); // Win-lock indicator (69-LED map)
    }

    return true;
}
#endif