#include QMK_KEYBOARD_H

#include "dynamic_keymap.h"
#include "vial.h"

_Static_assert(CORNE_TAP_HOLD_INDEX < VIAL_TAP_DANCE_ENTRIES,
               "Shared tap/hold Vial slot exceeds available entries");

void td_accent_init(void) {
    vial_tap_dance_entry_t entry = {
        .on_tap = CORNE_TAP_HOLD_TAP,
        .on_hold = CORNE_TAP_HOLD_HOLD,
        .on_double_tap = 0,
        .on_tap_hold = 0,
        .custom_tapping_term = CORNE_TAP_HOLD_TERM,
    };

    dynamic_keymap_set_tap_dance(CORNE_TAP_HOLD_INDEX, &entry);
}
