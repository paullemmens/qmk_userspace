/* Copyright 2021 Paul Lemmens (paul.lemmens@mailbox.org)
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

#include "paullemmens.h"
#include "persistent.h"

#ifdef CALLUM_ONESHOT
  #include "callum_oneshot.h"
#endif

#ifdef CONSOLE_ENABLE
#include "print.h"
#endif


#ifdef ENCODER_ENABLE
bool is_alt_tab_active = false;
uint16_t alt_tab_timer = 0;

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
    else if (index == 1) { // Old kyria rev1 rev2 right-hand soldered encoder
#endif
#if defined(KEYBOARD_splitkb_halcyon_kyria_rev4) 
    /* else if (index == 1) // Left half, halcyon module encoder */
    else if (index == 2) { // Right-hand soldered encoder
#endif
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
    /* else if (index == 3) { // Right-hand halcyon module encoder */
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
#endif // defined(ENCODER_ENABLE)

#if defined(TAPPING_TERM_PER_KEY)
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // Reducing tapping term gives more chance of hitting the hold because
        // I have lower chance to already lift the tap-hold key. That lifting
        // would result in two taps.
        //
        // With permissive hold, shorter tapping terms tend more towards hold
        // of the tap-hold key:
        /* case U_ADJST: */
        /*     return TAPPING_TERM - 25; */
        /* case J_RAISE: */
            /* return TAPPING_TERM - 50; */
        //
        // With permissive hold, longer tapping terms tend more towards tap.
        /* case F_RAISE: */
        /*     return TAPPING_TERM + 25; */
        case H_LOWER:
        case V__LCMD:
        case N_RCTRL: // NO permissive hold!
            return TAPPING_TERM + 50;
        case K_RSHFT:
            return TAPPING_TERM + 75;
        default:
            return TAPPING_TERM;
    }
}
#endif

#if defined(PERMISSIVE_HOLD_PER_KEY)
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case F_RAISE:
        case H_LOWER:
        case J_RAISE:
        case K_RSHFT:
        /* case M__RCMD: */
//        case N_RCTRL:
        case R_ADJST:
        case U_ADJST:
        case V__LCMD:
            return true;
        default:
            return false;
    }
}
#endif

#if defined(HOLD_ON_OTHER_KEY_PRESS)
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch(keycode) {
        // Capture all mod-tap keycodes.
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
            {
                switch(keycode) {
                    case M__RCMD:
                        return true;
                    default:
                        return false;
                }
            }
        default:
            return false;
    }
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

#ifdef CALLUM_ONESHOT
    update_oneshot(&os_shft_state, KC_LSFT, OS_SHFT, keycode, record);
    update_oneshot(&os_ctrl_state, KC_LCTL, OS_CTRL, keycode, record);
    update_oneshot(&os_alt_state, KC_LALT, OS__ALT, keycode, record);
    update_oneshot(&os_cmd_state, KC_LCMD, OS__CMD, keycode, record);
#endif

    switch (keycode) {
        case MAC_TOG:  // This allows me to toggle macOS relevant adjusting of modifiers
            if (record->event.pressed) {
                user_config.macos_enabled ^= 1; // Toggles the status
                eeconfig_update_user(user_config.raw); // Writes the new status to EEPROM
            }
            break;
        case WINDO_L: // Catch the windows layer to also disable macOS in eeprom.
            if (record->event.pressed) {
                user_config.macos_enabled = false;
                eeconfig_update_user(user_config.raw); // Writes the new status to EEPROM

                tap_code16(PDF(_MOD_QW_WIN));
                return false;
            }
            break;
        case DEFAU_L: // Catch the default layer to also enable macOS in eeprom.
            if (record->event.pressed) {
                user_config.macos_enabled = true;
                eeconfig_update_user(user_config.raw); // Writes the new status to EEPROM

                tap_code16(PDF(_MOD_QWERTY));
                return false;
            }
            break;
#ifdef REDOX_MAP
        case ALT_TAB:
            if (record->event.pressed) {
              if (user_config.macos_enabled) {
                tapcode16(LCMD(KC_TAB));
              } else {
                tapcode16(LALT(KC_TAB));
              }
              return false;
            }
            break;
#endif
        case OU_LCTL:
            if (record->tap.count && record->event.pressed) {
                // send advanced keycode, etc.
                // the 16 bit version of the `tap_code` function is used here
                // because KC_HASH is a non-basic keycode.
                if (user_config.macos_enabled) {
                    tap_code16(ROPT(KC_U));
                    return false;
                } else {
                    tap_code16(ALGR(S(KC_QUOTE)));
                    return false;
                }
            }
            // do not continue with default tap action
            // if the MT was pressed or released, but not held
            break;
        case EA_LSFT:
            if (record->tap.count && record->event.pressed) {
                // send advanced keycode, etc.
                if (user_config.macos_enabled) {
                    tap_code16(ROPT(KC_E));
                    tap_code16(KC_E);
                    return false;
                } else {
                    // the 16 bit version of the `tap_code` function is used here
                    // because KC_HASH is a non-basic keycode.
                    tap_code16(ALGR(KC_E));
                    return false;
                }
            }
            break;
        case E_UMLAU:
            if (record->tap.count && record->event.pressed) {
                // send advanced keycode, etc.
                if (user_config.macos_enabled) {
                    tap_code16(ROPT(KC_U));
                    tap_code16(KC_E);
                    return false;
                } else {
                    // the 16 bit version of the `tap_code` function is used here
                    // because KC_HASH is a non-basic keycode.
                    tap_code16(ALGR(KC_E));
                    return false;
                }
            }
            break;
        case EURO:
            if (record->tap.count && record->event.pressed) {
                if (user_config.macos_enabled) {
                    /* SEND_STRING(SS_LEFT(SS_LOPT("2"))); */
                    tap_code16(ROPT(S(KC_2)));
                    return false;
                } else {
                    tap_code16(ALGR(KC_5));
                    return false;
                }
            }
            break;
        case _ACUTE_:
            if (record->tap.count && record->event.pressed) {
                if (user_config.macos_enabled) {
                    tap_code16(ROPT(KC_E));
                    return false;
                } else {
                    // the 16 bit version of the `tap_code` function is used here
                    // because KC_HASH is a non-basic keycode.
                    tap_code16(ALGR(KC_QUOTE));
                    return false;
                }
            }
            break;
        case _CIRCFL:
            if (record->tap.count && record->event.pressed) {
                // send advanced keycode, etc.
                if (user_config.macos_enabled) {
                    tap_code16(ROPT(KC_U));
                    tap_code16(KC_I);
                    return false;
                } else {
                    // the 16 bit version of the `tap_code` function is used here
                    // because KC_HASH is a non-basic keycode.
                    tap_code16(ALGR(KC_CIRC));
                    return false;
                }
            }
            break;
        case RB_LCTL:
            if (record->tap.count && record->event.pressed) {
                // send advanced keycode, etc.
                // the 16 bit version of the `tap_code` function is used here
                // because KC_HASH is a non-basic keycode.
                tap_code16(KC_RCBR);
                return false;
            }
            break;
        case KC_HOME:
            if (user_config.macos_enabled) {
                if (record->event.pressed) {
                    tap_code16(LCMD(KC_LEFT));
                }
                return false;
            }
            break;
        case KC_END:
            if (user_config.macos_enabled) {
                if (record->event.pressed) {
                    tap_code16(LCMD(KC_RIGHT));
                }
                return false;
            }
            break;
        default:
            return true;
    }

#ifdef CONSOLE_ENABLE
    uprintf("KL: kc: 0x%04X, col: %u, row: %u, pressed: %b, time: %u, interrupt: %b, count: %u\n", keycode, record->event.key.col, record->event.key.row, record->event.pressed, record->event.time, record->tap.interrupted, record->tap.count);
#endif

    return true;
};

// https://docs.splitkb.com/hc/en-us/articles/5799711553820-Power-LED
#if defined(KEYBOARD_splitkb_kyria_rev2) || defined(KEYBOARD_splitkb_kyria_rev1)
    void keyboard_pre_init_user(void) {
    // Set our LED pin as output
    gpio_set_pin_output(24);
    // Turn the LED off
    // (Due to technical reasons, high is off and low is on)
    gpio_write_pin_high(24);
    };
#endif
