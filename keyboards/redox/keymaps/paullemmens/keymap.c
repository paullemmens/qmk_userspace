#include QMK_KEYBOARD_H
#include "paullemmens.h"

#ifdef VELOCIKEY_ENABLE
#include "velocikey.h"
#endif

// Redox-specific keys supplement the shared 30-key Kyria letter layout.
#define RAISE_L MO(_RAISE)
#define T_RAI_L TT(_RAISE)
#define KC_RALB LT(_RAISE, KC_LBRC)
#define KC_RARB LT(_RAISE, KC_RBRC)
#define KC_ADJ6 LT(_ADJUST, KC_6)
#define KC_ADSL LT(_ADJUST, KC_BSLS)

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)
#define PAULLEMMENS_REDOX_KEYMAP
#include "keymap.inc"
