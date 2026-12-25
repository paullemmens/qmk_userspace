// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#include "paullemmens.h"
#include "persistent.h"

#ifdef VELOCIKEY_ENABLE
#include "rgblight.h"
#endif

#ifdef ENCODER_ENABLE
bool is_alt_tab_active = false;
uint16_t alt_tab_timer = 0;
#endif


// There is an extra row added for the Halcyon modules. Currently only the Encoder module is
// supported but we reserve 5 keys per half for future expansion. Your personal keymap will also
// need to be updated to include this row, and the `LAYOUT` macro will need to be updated to
// `LAYOUT_split_3x6_5_hlc` in order to compile.

// clang-format off
#define LAYOUT_wrapper(...)            LAYOUT_split_3x6_5_hlc(__VA_ARGS__, \
                                KC_MUTE, KC_NO, KC_NO, KC_NO, KC_NO, KC_MUTE, KC_NO, KC_NO, KC_NO, KC_NO)
#include "keymaps.inc"

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU),  ENCODER_CCW_CW(KC_VOLD, KC_VOLU),  ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_PGUP, KC_PGDN)  },
    [1] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______)  },
    [2] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______)  },
    [3] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(LOPT(KC_LEFT), LOPT(KC_RIGHT)),  ENCODER_CCW_CW(LOPT(KC_LEFT), LOPT(KC_RIGHT))  },
    [4] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______)  },
    [5] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______)  },
    [6] = { ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______),  ENCODER_CCW_CW(_______, _______)  },
};
#endif

#ifdef ENCODER_ENABLE
// Use code from plattfot as example to make layer specifc encoder actions
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) { // Left half, soldered encoder
        switch (get_highest_layer(layer_state)) {
            // Move and move to windows in i3-wm or using Rectangle in macOS.
            case _RAISE:
                if (clockwise) {
                    if (user_config.macos_enabled) {
                        tap_code16(LCTL(LOPT(LCMD(KC_RIGHT))));
                    }
                    else {
                        tap_code16(LGUI(KC_RIGHT));
                    }
                } else {
                    if (user_config.macos_enabled) {
                        tap_code16(LCTL(LOPT(LCMD(KC_LEFT))));
                    }
                    else {
                        tap_code16(LGUI(KC_LEFT));
                    }
                }
                break;
            // Volume control on adjust
            case _ADJUST:
                if (clockwise) {
                    tap_code(KC_VOLU);
                } else {
                    tap_code(KC_VOLD);
                }
                break;
            case _LOWER:
                if (clockwise) {
                    tap_code16(RCMD(KC_TILD));
                } else {
                    tap_code16(RSFT(RCMD(KC_TILD)));
                }
                break;
            // Alt-tab code from https://docs.splitkb.com/hc/en-us/articles/360010513760-How-can-I-use-a-rotary-encoder-
            default:
                if (clockwise) {
                    if (!is_alt_tab_active) {
                        is_alt_tab_active = true;
                        if (user_config.macos_enabled) {
                            register_code(KC_LCMD);
                        }
                        else {
                            register_code(KC_LALT);
                        }
                    }
                    alt_tab_timer = timer_read();
                    tap_code16(KC_TAB);
                } else {
                    // TODO: a bit weird: first do clockwise turn so you can counter clockwise to another app, otherwise
                    // S-tab is sent in the current application. Is also convenient to some degree so ...
                    alt_tab_timer = timer_read();
                    tap_code16(S(KC_TAB));
                }
                break;
        }
    }
#if defined(KEYBOARD_splitkb_kyria_rev2) || defined(KEYBOARD_splitkb_kyria_rev1)
    else if (index == 1) // Old kyria rev1 rev2 right-hand soldered encoder
#else // if defined(KEYBOARD_splitkb_kyria_rev4) 
    /* else if (index == 1) // Left half, halcyon encoder */
    else if (index == 2) { // Right-hand soldered encoder
#endif // kyria_rev2 || kyria_rev1
        switch (get_highest_layer(layer_state)) {
            case _LOWER:
                // Ctrl+left/right to move between words
                if (user_config.macos_enabled) {
                    if (clockwise) {
                        tap_code16(LOPT(KC_RIGHT));
                    } else {
                        tap_code16(LOPT(KC_LEFT));
                    }
                } else {
                    if (clockwise) {
                        tap_code16(C(KC_RIGHT));
                    } else {
                        tap_code16(C(KC_LEFT));
                    }
                }
                break;
            default:
                // Page up/Page down
                if (clockwise) {
                    tap_code(KC_PGDN);
                } else {
                    tap_code(KC_PGUP);
                }
                break;
        }
    }
    /* else if (index == 3) { // Right-hand halcyon encoder */
    /* } */
    

    // Return true to also run the keyboard level code. In my case I think this
    // then runs the volume thing on macOS.
    return false;
}

void matrix_scan_user(void) {
  if (is_alt_tab_active) {
    if (timer_elapsed(alt_tab_timer) > 750) {
      if (user_config.macos_enabled) {
          unregister_code(KC_LCMD);
      }
      else {
          unregister_code(KC_LALT);
      }
      is_alt_tab_active = false;
    }
  }
}
#endif
