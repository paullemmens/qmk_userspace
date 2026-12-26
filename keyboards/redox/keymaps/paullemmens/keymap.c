#include QMK_KEYBOARD_H
#include "paullemmens.h"

#ifdef VELOCIKEY_ENABLE
#include "velocikey.h"
#endif

// Tap dance stuff
#ifdef TAP_DANCE_ENABLE
enum {
    TD_5_6,
    TD_6_7,
    TD_PERC_CIRC,
    TD_AMPR_CIRC
};

qmk_tap_dance_action_t tap_dance_actions[] = {
    // Tap once for Escape, twice for Caps Lock
    [TD_5_6] = ACTION_TAP_DANCE_DOUBLE(KC_5, KC_6),
    [TD_6_7] = ACTION_TAP_DANCE_DOUBLE(KC_6, KC_7),
    [TD_PERC_CIRC] = ACTION_TAP_DANCE_DOUBLE(KC_PERC, KC_CIRC),
    [TD_AMPR_CIRC] = ACTION_TAP_DANCE_DOUBLE(KC_AMPR, KC_CIRC)
};
#endif

// Redox-specific keys supplement the shared 30-key Kyria letter layout.
#define RAISE_L MO(_RAISE)
#define T_RAI_L TT(_RAISE)
#define KC_RALB LT(_RAISE, KC_LBRC)
#define KC_RARB LT(_RAISE, KC_RBRC)
#define KC_ADJ6 LT(_ADJUST, KC_6)
#define KC_ADSL LT(_ADJUST, KC_BSLS)

#define LAYOUT_wrapper(...)            LAYOUT(__VA_ARGS__)
#define REDOX_KEYMAP
#include "keymaps.inc"

