#pragma once

#include QMK_KEYBOARD_H

#define PLOOPY_MAC_BASE_LAYER 0
#define PLOOPY_MAC_MOUSE_LAYER 3
#define PLOOPY_WINDOWS_BASE_LAYER 4
#define PLOOPY_WINDOWS_MOUSE_LAYER 7
#define PLOOPY_MOUSE_LAYER_TAPPING_TERM 300

#ifndef PLOOPY_AUTO_MOUSE_LAYER_TIMEOUT
#    define PLOOPY_AUTO_MOUSE_LAYER_TIMEOUT 400
#endif

#define KP_OR_MOUSE_LAYER_TAP_KEY_MAX 0x5F
#define KpOrHoldMouseLayerMac(kc) (QK_USER + (kc))
#define KpOrHoldMouseLayerWin(kc) (QK_USER + 0x60 + (kc))
#define KpOrLatchMouseLayerMac(kc) (QK_USER + 0xC0 + (kc))
#define KpOrLatchMouseLayerWin(kc) (QK_USER + 0x120 + (kc))

enum custom_keycodes {
    HID_DragScroll = QK_KB_0,
    LED_DragScroll,
    Macro_LCLKx2,
    ExitMouseLayer_mac,
    ExitMouseLayer_win,
    HoldMouseLayer_mac,
    HoldMouseLayer_win,
    LatchMouseLayer_mac,
    LatchMouseLayer_win,
    UnlatchMouseLayer_mac,
    UnlatchMouseLayer_win,
    KpOrHoldMouseLayer_mac_N,
    KpOrHoldMouseLayer_win_N,
    KpOrLatchMouseLayer_mac_N,
    KpOrLatchMouseLayer_win_N,
    HID_TempDPI,
    LED_TempDPI,
    AppleGlobe,
    Macro_M00,
    Macro_M01,
    Macro_M02,
    Macro_M03,
    Macro_M04,
    Macro_M05,
    Macro_M06,
    Macro_M07,
    Macro_M08,
    Macro_M10,
    Macro_M11,
    Macro_M12,
    Macro_M13,
    Macro_M09, // Keep M10–M13 at their existing Vial keycodes.
};

/* QMK's wired target can select base layers but cannot select ZMK Bluetooth slots. */
#define Macro_SetMac DF(PLOOPY_MAC_BASE_LAYER)
#define Macro_SetWin DF(PLOOPY_WINDOWS_BASE_LAYER)
#define Macro_SetiPad DF(PLOOPY_MAC_BASE_LAYER)
#define Macro_SetiPhone DF(PLOOPY_MAC_BASE_LAYER)

bool mouse_layer_process_record(uint16_t keycode, keyrecord_t *record);
void mouse_layer_controller_task(void);
bool behavior_mouse_layer_kp_or_hold_process(uint16_t keycode,
                                             keyrecord_t *record);
void behavior_mouse_layer_kp_or_hold_task(void);
bool behavior_mouse_layer_kp_or_latch_process(uint16_t keycode,
                                              keyrecord_t *record);
void behavior_mouse_layer_kp_or_latch_task(void);
bool behavior_mouse_layer_hold_process(uint16_t keycode, keyrecord_t *record);
bool behavior_mouse_layer_latch_process(uint16_t keycode, keyrecord_t *record);
bool behavior_mouse_layer_unlatch_process(uint16_t keycode,
                                          keyrecord_t *record);
void auto_mouse_layer_task(void);
bool behavior_mouse_layer_auto_set(bool active);
void behavior_mouse_layer_auto_cancel_timeout(void);
bool behavior_raw_drag_scroll_process_record(uint16_t keycode,
                                             keyrecord_t *record);
void drag_scroll_init(void);
void drag_scroll_task(void);
void drag_scroll_set(bool enabled);
bool behavior_raw_temporary_dpi_process_record(uint16_t keycode,
                                               keyrecord_t *record);
void behavior_hold_mouse_layer_update(uint8_t layer, bool pressed);
void behavior_latch_mouse_layer_set(uint8_t layer);
void behavior_unlatch_mouse_layer(uint8_t mouse_layer, uint8_t base_layer);
void behavior_manual_temporary_dpi_set(bool windows_host, bool active);
void behavior_temporary_dpi_set(bool windows_host, bool active);
