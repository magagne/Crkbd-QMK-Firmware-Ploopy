/* Generated from common and QMK-specific macro YAML. */
static void run_defined_macro(uint16_t keycode) {
    switch (keycode) {
        case Macro_M00_Outline_CollapseAll:
            tap_code16(LCTL(KC_M));
            tap_code16(LCTL(KC_A));
            break;
        case Macro_M01_Outline_ToggleCurrent:
            tap_code16(LCTL(KC_M));
            tap_code16(LCTL(KC_M));
            break;
        case Macro_M02_Outline_ExpandAll:
            tap_code16(LCTL(KC_M));
            tap_code16(LCTL(KC_L));
            break;
        case Macro_M03_Bookmark_Previous:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_P));
            break;
        case Macro_M04_Bookmark_Toggle:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_K));
            break;
        case Macro_M05_Bookmark_ClearAll:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_L));
            break;
        case Macro_M06_Bookmark_Next:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_N));
            break;
        case Macro_M07_Comment:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_C));
            break;
        case Macro_M08_UnComment:
            tap_code16(LCTL(KC_K));
            tap_code16(LCTL(KC_U));
            break;
        case Macro_M10:
            dynamic_keymap_macro_send(10);
            break;
        case Macro_M11:
            dynamic_keymap_macro_send(11);
            break;
        case Macro_M12:
            dynamic_keymap_macro_send(12);
            break;
        case Macro_M13:
            dynamic_keymap_macro_send(13);
            break;
    }
}
