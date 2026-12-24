#pragma once

// Each target defines LAYOUT_wrapper for its physical layout.
// clang-format off
#ifdef PAULLEMMENS_REDOX_KEYMAP

#define LAYOUT_redox_base( \
    K01, K02, K03, K04, K05, K06, K07, K08, K09, K0A, \
    K11, K12, K13, K14, K15, K16, K17, K18, K19, K1A, K1B, \
    K21, K22, K23, K24, K25, K26, K27, K28, K29, K2A \
  ) \
  LAYOUT_wrapper( \
      KC_ESC,   KC_1,    KC_2,    KC_3,    KC_4,  KC_5,                                             KC_6, KC_7, KC_8,    KC_9,   KC_0,     KC_BSPC, \
      KC_TAB,   K01,     K02,     K03,     K04,   K05,  KC_ADJ6,                           KC_ADSL, K06,  K07,  K08,     K09,    K0A,      KC_BSPC, \
      KC_ESC,   K11,     K12,     K13,     K14,   K15,  KC_RALB,                           KC_RARB, K16,  K17,  K18,     K19,    K1A,      KC_QUOT, \
      KC_LSFT,  K21,     K22,     K23,     K24,   K25,  T_RAI_L,  TO(_RAISE),    DEL_RAI,  BS_LALT, K26,  K27,  K28,     K29,    K2A,      KC_RSFT, \
      KC_LCTL,  RAISE_L, KC_LGUI, KC_LOPT,   SPC_LWR,   KC_LCMD,  OSX_DSP,       KC_RCMD,  ENT_RSF,   KC_SPC,   KC_ROPT, KC_APP, KC_RCTL,  RAISE_L \
    )

#define LAYOUT_redox_base_wrapper(...) LAYOUT_redox_base(__VA_ARGS__)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_MOD_QWERTY] = LAYOUT_redox_base_wrapper(
        _____________MOD_QWERTY_L1_________________, _____________MOD_QWERTY_R1_________________,
        _____________MOD_QWERTY_L2_________________, _____________MOD_QWERTY_R2_________________,
        _____________MOD_QWERTY_L3_________________, _____________MOD_QWERTY_R3_________________
    ),
    [_LOWER] = LAYOUT_wrapper(
        _______, _________________LOWER_L1__________________,                                     _________________LOWER_R1__________________, _______,
        _______, _________________LOWER_L1__________________, _______,                          _______, _________________LOWER_R1__________________, KC_EQL,
        _______, _________________LOWER_L2__________________, _______,                          _______, _________________LOWER_R2__________________, KC_BSLS,
        _______, _________________LOWER_L3__________________, _______, _______,        _______, _______, _________________LOWER_R3__________________, _______,
        _______, _______, _______, _______, _______, _______, _______,        _______, _______, _______, _______, _______, _______, _______
    ),
    [_RAISE] = LAYOUT_wrapper(
        _______, _________________RAISE_L1__________________,                                     _________________RAISE_R1__________________, _______,
        _______, _________________RAISE_L1__________________, _______,                          _______, _________________RAISE_R1__________________, _______,
        _______, _________________RAISE_L2__________________, _______,                          _______, _________________RAISE_R2__________________, KC_PAST,
        _______, _________________RAISE_L3__________________, KC_LBRC, KC_RBRC,        _______, _______, _________________RAISE_R3__________________, KC_COLN,
        _______, _______, _______, _______, TO(0),   _______, TO(0),          _______, _______, KC_0,    KC_PDOT, _______, _______, _______
    ),
    [_ADJUST] = LAYOUT_wrapper(
        _______, _________________FUNC_LEFT_________________,                                     _________________FUNC_RIGHT________________, _______,
        VK_TOGG, _________________ADJUST_L1_________________, _______,                          _______, _________________ADJUST_R1_________________, KC_UNDS,
        CW_TOGG, _________________ADJUST_L2_________________, _______,                          _______, _________________ADJUST_R2_________________, _______,
        RGB_TOG, _________________ADJUST_L3_________________, RGB_M_P, RGB_M_B,        RGB_M_R, RGB_M_SW, _________________ADJUST_R3_________________, _______,
        KC_MUTE, KC_VOLD, KC_VOLU, KC_MUTE, _______, KC_NUM, KC_SCRL,        KC_INS, MACOS_L, DEFAU_L, _______, _______, _______, _______
    )
};

#else

#define LAYOUT_kyria_base( \
    K01, K02, K03, K04, K05, K06, K07, K08, K09, K0A, \
    K11, K12, K13, K14, K15, K16, K17, K18, K19, K1A, K1B, \
    K21, K22, K23, K24, K25, K26, K27, K28, K29, K2A  \
  ) \
  LAYOUT_wrapper( \
      KC_TAB,  K01, K02, K03,     K04,     K05,                                                 K06,     K07,     K08,     K09, K0A, KC_BSPC, \
      KC_ESC,  K11, K12, K13,     K14,     K15,                                                 K16,     K17,     K18,     K19, K1A, KC_QUOT, \
      KC_LSFT, K21, K22, K23,     K24,     K25,     CL_QWER,  _______,       DEL_RAI,  BS_LALT, K26,     K27,     K28,     K29, K2A, KC_RSFT, \
                         KC_LGUI, KC_LOPT, SPC_LWR, KC_LCMD,  TO(_RAISE),    KC_RCMD,  ENT_RSF, KC_SPC,  KC_ROPT, KC_APP \
    )

#define LAYOUT_kyria_base_wrapper(...) LAYOUT_kyria_base(__VA_ARGS__)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_MOD_QWERTY] = LAYOUT_kyria_base_wrapper(
        _____________MOD_QWERTY_L1_________________, _____________MOD_QWERTY_R1_________________,
        _____________MOD_QWERTY_L2_________________, _____________MOD_QWERTY_R2_________________,
        _____________MOD_QWERTY_L3_________________, _____________MOD_QWERTY_R3_________________
    ),
    [_QWERTY] = LAYOUT_wrapper(
        _______, _________________QWERTY_L1_________________,                                     _________________QWERTY_R1_________________, _______,
        _______, _________________QWERTY_L2_________________,                                     _________________QWERTY_R2_________________, _______,
        _______, _________________QWERTY_L3_________________, MODQWER, _______, _______, _______, _________________QWERTY_R3_________________, _______,
                                   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [_COLEMAK] = LAYOUT_wrapper(
        _______, ______________COLEMAK_MOD_DH_L1____________,                                     ______________COLEMAK_MOD_DH_R1____________, _______,
        _______, ______________COLEMAK_MOD_DH_L2____________,                                     ______________COLEMAK_MOD_DH_R2____________, _______,
        _______, ______________COLEMAK_MOD_DH_L3____________, DEFAU_L, _______, _______, _______, ______________COLEMAK_MOD_DH_R3____________, _______,
                                   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [_LOWER] = LAYOUT_wrapper(
        _______, _________________LOWER_L1__________________,                                     _________________LOWER_R1__________________, KC_EQL,
        _______, _________________LOWER_L2__________________,                                     _________________LOWER_R2__________________, KC_BSLS,
        _______, _________________LOWER_L3__________________, _______, _______, _______, _______, _________________LOWER_R3__________________, _______,
                                   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [_RAISE] = LAYOUT_wrapper(
        _______, _________________RAISE_L1__________________,                                     _________________RAISE_R1__________________, _______,
        _______, _________________RAISE_L2__________________,                                     _________________RAISE_R2__________________, KC_PAST,
        _______, _________________RAISE_L3__________________, _______, _______, _______, _______, _________________RAISE_R3__________________, KC_COLN,
                                   _______, TO(0),   _______, _______, TO(0),   _______, _______, KC_0,    KC_PDOT, _______
    ),
#ifdef RGB_MATRIX_ENABLE
    [_ADJUST] = LAYOUT_wrapper(
        VK_TOGG, _________________ADJUST_L1_________________,                                     _________________ADJUST_R1_________________, _______,
        CW_TOGG, _________________ADJUST_L2_________________,                                     _________________ADJUST_R2_________________, _______,
        RM_TOGG, _________________ADJUST_L3_________________, _______, EE_CLR,  DB_TOGG, _______, _________________ADJUST_R3_________________, _______,
                                   KC_MUTE, _______, _______, KC_NUM,  KC_SCRL, KC_INS,  MACOS_L, DEFAU_L, COLEMAK, _______
    )
#endif
#ifdef RGBLIGHT_ENABLE
    [_ADJUST] = LAYOUT_wrapper(
        VK_TOGG, _________________ADJUST_L1_________________,                                     _________________ADJUST_R1_________________, _______,
        CW_TOGG, _________________ADJUST_L2_________________,                                     _________________ADJUST_R2_________________, _______,
        UG_TOGG, _________________ADJUST_L3_________________, _______, EE_CLR,  DB_TOGG, _______, _________________ADJUST_R3_________________, _______,
                                   KC_MUTE, _______, _______, KC_NUM,  KC_SCRL, KC_INS,  MACOS_L, DEFAU_L, COLEMAK, _______
    )
#endif
};
#endif // PAULLEMMENS_REDOX_KEYMAP
// clang-format on
