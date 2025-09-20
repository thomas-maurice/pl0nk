// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keycodes.h"
#include "keymap_us.h"
#include "process_tap_dance.h"
#include "unicode.h"

#include QMK_KEYBOARD_H

enum {
    _BASE,
    _LOWER,
    _RAISE,
    _FUNC,
    _CONFIG,
};

enum unicode_names {
    CACA,
};

const uint32_t PROGMEM unicode_map[] = {
    [CACA]  = 0x1F4A9
};

tap_dance_action_t tap_dance_actions[] = {
};

const rgblight_segment_t PROGMEM func_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_MAGENTA},
    {1, 1, HSV_PINK},
    {2, 1, HSV_MAGENTA},
    {3, 1, HSV_PINK},
    {4, 1, HSV_MAGENTA},
    {5, 1, HSV_PINK},
    {6, 1, HSV_MAGENTA},
    {7, 1, HSV_PINK},
    {8, 1, HSV_MAGENTA},
    {9, 1, HSV_PINK}
);

const rgblight_segment_t PROGMEM raise_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_ORANGE},
    {2, 5, HSV_PURPLE},
    {7, 3, HSV_ORANGE}
);

const rgblight_segment_t PROGMEM lower_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_PURPLE},
    {2, 5, HSV_ORANGE},
    {7, 3, HSV_PURPLE}
);

const rgblight_segment_t PROGMEM config_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_YELLOW},
    {3, 3, HSV_YELLOW},
    {8, 2, HSV_YELLOW}
);

const rgblight_segment_t* const PROGMEM pl0nk_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    func_layer,
    raise_layer,
    lower_layer,
    config_layer
);

void keyboard_post_init_user(void) {
    rgblight_layers = pl0nk_rgb_layers;
}

// Try to detect with OS we are running and set the
// unicode input mode accordingly
bool process_detected_host_os_kb(os_variant_t detected_os) {
    if (!process_detected_host_os_user(detected_os)) {
        return false;
    }
    switch (detected_os) {
        case OS_MACOS:
            set_unicode_input_mode(UNICODE_MODE_MACOS);
            break;
        case OS_IOS:
            set_unicode_input_mode(UNICODE_MODE_MACOS);
            break;
        case OS_WINDOWS:
            set_unicode_input_mode(UNICODE_MODE_WINCOMPOSE);
            break;
        case OS_LINUX:
            set_unicode_input_mode(UNICODE_MODE_LINUX);
            break;
        case OS_UNSURE:
            set_unicode_input_mode(UNICODE_MODE_WINCOMPOSE);
            break;
    }

    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, layer_state_cmp(state, _FUNC));
    rgblight_set_layer_state(1, layer_state_cmp(state, _RAISE));
    rgblight_set_layer_state(2, layer_state_cmp(state, _LOWER));
    rgblight_set_layer_state(3, layer_state_cmp(state, _CONFIG));
    return state;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┐
     * │ESC│ Q │ W │ E │ R │ T │ Y │ U │ I │ O │ P │BSP│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │TAB│ A │ S │ D │ F │ G │ H │ J │ K │ L │ ; │ ' │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │SFT│ Z │ X │ C │ V │ B │ N │ M │ , │ . │ / │RET│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │CRL│WIN│ALT│FTN│LDN│ SPACE │LUP│ ← │ ↓ │ ↑ │ → │
     * └───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┘
     */
    [_BASE] = LAYOUT_ortho_4x12(
        KC_ESC,       KC_Q,    KC_W,    KC_E,      KC_R,      KC_T,    KC_Y,     KC_U,       KC_I,    KC_O,    KC_P,      KC_BSPC,
        KC_TAB,       KC_A,    KC_S,    KC_D,      KC_F,      KC_G,    KC_H,     KC_J,       KC_K,    KC_L,    KC_SCLN,   KC_QUOTE,
        KC_LSFT,      KC_Z,    KC_X,    KC_C,      KC_V,      KC_B,    KC_N,     KC_M,       KC_COMM, KC_DOT,  KC_SLSH,   KC_ENTER,
        KC_LEFT_CTRL, KC_LWIN, KC_LALT, TT(_FUNC), MO(_LOWER),     KC_SPC,       MO(_RAISE), KC_LEFT, KC_DOWN, KC_UP,     KC_RIGHT
    ),
    /* Blank keys are transparent
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┐
     * │ ` │ 1 │ 2 │ 3 │ 4 │ 5 │ 6 │ 7 │ 8 │ 9 │ 0 │DEL│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │   │   │ - │ = │ [ │ ] │ \ │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │   │   │   │   │   │   │SFT│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │       │   │CTL│PDN│PUP│   │
     * └───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┘
     */
    [_LOWER] = LAYOUT_ortho_4x12(
        KC_GRV,       KC_1,    KC_2,    KC_3,      KC_4,      KC_5,    KC_6,     KC_7,       KC_8,    KC_9,    KC_0,     KC_DEL,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   KC_TRNS,   KC_TRNS, KC_TRNS,  KC_MINS,    KC_EQL,  KC_LBRC, KC_RBRC,  KC_BSLS,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   KC_TRNS,   KC_TRNS, KC_TRNS,  KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS,  KC_RSFT,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   KC_TRNS,       KC_ENTER,      KC_TRNS,    KC_RCTL, KC_PGDN, KC_PGUP,  KC_TRNS
    ),
    /* Blank keys are transparent
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┐
     * │ ` │ 1 │ 2 │ 3 │ 4 │ 5 │ 6 │ 7 │ 8 │ 9 │ 0 │DEL│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │   │   │ - │ = │ [ │ ] │ \ │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │   │   │   │   │   │   │   │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │CFG│       │   │ALT│PDN│PUP│   │
     * └───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┘
     */
    [_RAISE] = LAYOUT_ortho_4x12(
        KC_GRV,       KC_1,    KC_2,    KC_3,      KC_4,      KC_5,    KC_6,     KC_7,       KC_8,    KC_9,    KC_0,     KC_DEL,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   KC_TRNS,   KC_TRNS, KC_TRNS,  KC_MINS,    KC_EQL,  KC_LBRC, KC_RBRC,  KC_BSLS,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   KC_TRNS,   KC_TRNS, KC_TRNS,  KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS,
        KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS,   TT(_CONFIG),     KC_ENTER,    KC_TRNS,    KC_RALT, KC_PGDN, KC_PGUP,  KC_TRNS
    ),
    /* Blank keys are inactive
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┐
     * │ESC│F1 │F2 │F3 │F4 │F5 │F6 │F7 │F8 │F9 │F10│DEL│
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │F11│F12│F13│F14│F15│F16│F17│F18│F19│F10│   │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │   │   │   │   │   │   │   │   │   │BRD│BRU│   │
     * ├───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┼───┤
     * │EXT│   │   │   │   │       │   │   │VDN│VUP│   │
     * └───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┴───┘
     * EXT exits the layer is persistent
     */
    [_FUNC] = LAYOUT_ortho_4x12(
        KC_ESC,       KC_F1,   KC_F2,   KC_F3,     KC_F4,     KC_F5,   KC_F6,    KC_F7,      KC_F8,   KC_F9,   KC_F10,   KC_DEL,
        KC_NO,        KC_F11,  KC_F12,  KC_F13,    KC_F14,    KC_F15,  KC_F16,   KC_F17,     KC_F18,  KC_F19,  KC_F20,   KC_NO,
        KC_NO,        KC_NO,   KC_NO,   KC_NO,     KC_NO,     KC_NO,   KC_NO,    KC_NO,      KC_NO,   KC_BRID, KC_BRIU,  KC_NO,
        TG(_FUNC),    KC_NO,   KC_NO,   KC_NO,     KC_NO,         KC_NO,         KC_NO,      KC_NO,   KC_VOLD, KC_VOLU,  KC_MUTE
    ),
    [_CONFIG] = LAYOUT_ortho_4x12(
        TG(_CONFIG),  KC_NO,   KC_NO,   KC_NO,     KC_NO,     KC_NO,   KC_NO,    KC_NO,      KC_NO,   KC_NO,   KC_NO,    QK_BOOT,
        KC_NO,        KC_NO,   KC_NO,   KC_NO,     KC_NO,     KC_NO,   KC_NO,    KC_NO,      KC_NO,   KC_NO,   UM(CACA), UC_NEXT,
        KC_NO,        KC_NO,   KC_NO,   KC_NO,     KC_NO,     KC_NO,   KC_NO,    KC_NO,      KC_NO,   UG_SPDD, UG_SPDU,  UC_PREV,
        TG(_CONFIG),  KC_NO,   KC_NO,   KC_NO,     KC_NO,         UG_TOGG,       KC_NO,      UG_PREV, UG_VALD, UG_VALU,  UG_NEXT
    )
};
