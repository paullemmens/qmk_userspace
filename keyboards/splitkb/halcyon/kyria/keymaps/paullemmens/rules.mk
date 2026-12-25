RGB_MATRIX_ENABLE = yes
RGBLIGHT_ENABLE = no

# This adds module functionality to your keyboard (files found in users/halcyon_modules)
USER_NAME := halcyon_modules

# Include this keymap's shared userspace rules and sources. Setting USER_NAME
# to halcyon_modules means QMK will not load users/paullemmens/rules.mk itself.
include $(QMK_USERSPACE)/users/paullemmens/rules.mk
