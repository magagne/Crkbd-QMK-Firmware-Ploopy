#include QMK_KEYBOARD_H

#include "dynamic_keymap.h"
#include "eeconfig.h"
#include "modules/Ploopy/behavior_mouse_layer.h"
#include "modules/tap_dance/tap_dance.h"
#include "print.h"
#include "process_combo.h"
#include "vial.h"
#include "macro_defaults.generated.h"
#include "media_actions.generated.h"

_Static_assert(sizeof(corne_vial_macro_defaults) == CORNE_VIAL_DEFAULTS_SIZE,
               "Generated macro size does not match its contents");

#define LEGACY_COMBO_DEFAULTS_MAGIC 0x5A4D4B43UL
#define VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC 0x5A4D4B44UL

enum combo_internal_keycodes {
    ACTION_BRIGHTNESS_UP = QK_USER + 0x182,
    ACTION_BRIGHTNESS_DOWN,
};

enum vial_combo_indices {
#define VIAL_COMBO(name, input_0, input_1, output) name,
#include "combos.generated.def"
#undef VIAL_COMBO
    VIAL_COMBO_COUNT,
};

#include "keymap_layers.generated.h"
#include "combo_layers.generated.h"

_Static_assert(VIAL_COMBO_COUNT == VIAL_COMBO_ENTRIES,
               "combos.generated.def entry count must match VIAL_COMBO_ENTRIES");

static const vial_combo_entry_t vial_combo_defaults[VIAL_COMBO_COUNT] = {
#define VIAL_COMBO(name, input_0, input_1, keycode) \
    [name] = {.input = {input_0, input_1}, .output = keycode},
#include "combos.generated.def"
#undef VIAL_COMBO
};

extern combo_t key_combos[VIAL_COMBO_ENTRIES];
extern uint16_t key_combos_keys[VIAL_COMBO_ENTRIES][5];

static uint8_t current_keymap_layer(void) {
    return get_highest_layer(layer_state | default_layer_state);
}

static bool vial_macro_buffer_is_empty(void) {
    uint16_t buffer_size = dynamic_keymap_macro_get_buffer_size();
    uint8_t buffer[16];

    for (uint16_t offset = 0; offset < buffer_size;) {
        uint16_t chunk_size = buffer_size - offset;
        if (chunk_size > sizeof(buffer)) {
            chunk_size = sizeof(buffer);
        }

        dynamic_keymap_macro_get_buffer(offset, chunk_size, buffer);
        for (uint16_t i = 0; i < chunk_size; i++) {
            if (buffer[i] != 0) {
                return false;
            }
        }

        offset += chunk_size;
    }

    return true;
}

static bool vial_combo_entries_are_empty(void) {
    for (uint8_t combo_index = 0; combo_index < VIAL_COMBO_ENTRIES;
         combo_index++) {
        vial_combo_entry_t entry;
        if (dynamic_keymap_get_combo(combo_index, &entry) != 0) {
            uprintf("Failed to read Vial combo %u\n", combo_index);
            return false;
        }

        if (entry.output != KC_NO) {
            return false;
        }
        for (uint8_t input_index = 0; input_index < 4; input_index++) {
            if (entry.input[input_index] != KC_NO) {
                return false;
            }
        }
    }

    return true;
}

static bool install_vial_macro_defaults(void) {
    uint16_t default_size = sizeof(corne_vial_macro_defaults);

    if (dynamic_keymap_macro_get_count() < CORNE_VIAL_MACRO_SLOT_COUNT) {
        uprintf("Vial macro defaults require more macro slots\n");
        return false;
    }
    if (dynamic_keymap_macro_get_buffer_size() < default_size) {
        uprintf("Insufficient EEPROM space for Vial macro defaults\n");
        return false;
    }
    if (!vial_macro_buffer_is_empty()) {
        return true;
    }

    dynamic_keymap_macro_set_buffer(0, default_size, corne_vial_macro_defaults);
    return true;
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo,
                          uint16_t keycode, keyrecord_t *record) {
    uint8_t layer = current_keymap_layer();

    (void)combo;
    (void)keycode;
    (void)record;

    return corne_combo_allowed(combo_index, layer);
}

static void install_vial_defaults(void) {
    uint32_t user_magic = eeconfig_read_user();
    bool known_magic = user_magic == LEGACY_COMBO_DEFAULTS_MAGIC ||
                       user_magic == VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC;

    if (!known_magic || vial_combo_entries_are_empty()) {
        for (uint8_t combo_index = 0; combo_index < VIAL_COMBO_ENTRIES;
             combo_index++) {
            if (dynamic_keymap_set_combo(combo_index,
                                         &vial_combo_defaults[combo_index]) != 0) {
                uprintf("Failed to initialize Vial combo %u\n", combo_index);
                return;
            }

            for (uint8_t input_index = 0; input_index < 4; input_index++) {
                key_combos_keys[combo_index][input_index] =
                    vial_combo_defaults[combo_index].input[input_index];
            }
            key_combos_keys[combo_index][4] = COMBO_END;
            key_combos[combo_index].keys = key_combos_keys[combo_index];
            key_combos[combo_index].keycode =
                vial_combo_defaults[combo_index].output;
        }
    }

    if (!install_vial_macro_defaults()) {
        return;
    }

    eeconfig_update_user(VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC);
}

#include "macros.generated.h"

static void run_mac_brightness_hotkey(uint16_t keycode) {
    uint8_t mods = QK_MODS_GET_MODS(keycode);
    if (mods & 0x10) {
        mods = (mods & 0x0F) << 4;
    }
    register_mods(mods);
    tap_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
    unregister_mods(mods);
}

static void run_brightness_up(void) {
    if (get_highest_layer(default_layer_state) == PLOOPY_MAC_BASE_LAYER) {
        run_mac_brightness_hotkey(CORNE_QMK_MAC_BRIGHT_UP);
    } else {
        tap_code16(CORNE_QMK_WIN_BRIGHT_UP);
    }
}

static void run_brightness_down(void) {
    if (get_highest_layer(default_layer_state) == PLOOPY_MAC_BASE_LAYER) {
        run_mac_brightness_hotkey(CORNE_QMK_MAC_BRIGHT_DOWN);
    } else {
        tap_code16(CORNE_QMK_WIN_BRIGHT_DOWN);
    }
}

/* ---------------------------------------------------------------------------
 * Custom keycode processing
 * ------------------------------------------------------------------------- */

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!mouse_layer_process_record(keycode, record)) {
        return false;
    }

    if (behavior_raw_drag_scroll_process_record(keycode, record) ||
        behavior_raw_temporary_dpi_process_record(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case Macro_LCLKx2:
        case Macro_M00:
        case Macro_M01:
        case Macro_M02:
        case Macro_M03:
        case Macro_M04:
        case Macro_M05:
        case Macro_M06:
        case Macro_M07:
        case Macro_M08:
        case Macro_M09:
        case Macro_M10:
        case Macro_M11:
        case Macro_M12:
        case Macro_M13:
            if (record->event.pressed) {
                run_defined_macro(keycode);
            }
            return false;
        case ACTION_BRIGHTNESS_UP:
            if (record->event.pressed) {
                run_brightness_up();
            }
            return false;
        case ACTION_BRIGHTNESS_DOWN:
            if (record->event.pressed) {
                run_brightness_down();
            }
            return false;
        default:
            return true;
    }
}


/* ---------------------------------------------------------------------------
 * Drag-scroll initialization and task
 * ------------------------------------------------------------------------- */

void keyboard_post_init_user(void) {

    drag_scroll_init();
    td_accent_init();
    if (is_keyboard_master()) {
        install_vial_defaults();
    }

}


void housekeeping_task_user(void) {

    drag_scroll_task();
    auto_mouse_layer_task();

}


/*
===========================================================================
The default layer array is generated from the shared Corne YAML map.
Vial can override this compiled default layout using its EEPROM keymap.
===========================================================================
*/

#ifdef ENCODER_MAP_ENABLE

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {

    [0] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [1] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [2] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [3] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [4] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [5] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [6] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [7] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [8] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [9] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },

    [10] = {
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
        ENCODER_CCW_CW(KC_NO, KC_NO),
    },
};

#endif
