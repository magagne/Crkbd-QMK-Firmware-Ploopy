/* Generated from Corne-Keymap-Common/corne-combo-qmk.yaml. */
static bool corne_combo_allowed(uint16_t combo_index, uint8_t layer) {
    switch (combo_index) {
        case VIAL_COMBO_MACRO_M10:
            return layer == 2 || layer == 6;
        case VIAL_COMBO_MACRO_M11:
            return layer == 2 || layer == 6;
        case VIAL_COMBO_MACRO_M12:
            return layer == 1;
        case VIAL_COMBO_MACRO_M13:
            return layer == 1 || layer == 5;
        case VIAL_COMBO_BRIGHTNESS_UP:
            return layer == 0 || layer == 4;
        case VIAL_COMBO_BRIGHTNESS_DOWN:
            return layer == 0 || layer == 4;
        case VIAL_COMBO_VOLUME_UP:
            return layer == 0 || layer == 4;
        case VIAL_COMBO_VOLUME_DOWN:
            return layer == 0 || layer == 4;
        case VIAL_COMBO_MACRO_M12_WIN:
            return layer == 5;
        default:
            return true;
    }
}
