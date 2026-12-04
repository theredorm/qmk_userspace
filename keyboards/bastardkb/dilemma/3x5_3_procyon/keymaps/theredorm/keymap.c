/**
 * Copyright 2022 Charly Delay <charly@codesink.dev> (@0xcharly)
 * Copyright 2023 casuanoob <casuanoob@hotmail.com> (@casuanoob)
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

#include QMK_KEYBOARD_H
#ifdef COMMUNITY_MODULE_BK_POINTING_DEVICE_ENABLE
#    include "bk_pointing_device.h"
#endif

enum dilemma_keymap_layers {
    LAYER_BASE = 0,
    LAYER_NUMERAL,
    LAYER_NAVIGATION,
    LAYER_BASE_MAC,
    LAYER_NUMERAL_MAC,
    LAYER_NAVIGATION_MAC,
    LAYER_SYSTEM,
};


#define ESC_ESC KC_ESC
#define MO_NUM MO(LAYER_NUMERAL)
#define MO_NAV MO(LAYER_NAVIGATION)
#define MO_NAV_MAC MO(LAYER_NAVIGATION_MAC)
#define MO_NUM_MAC MO(LAYER_NUMERAL_MAC)

#define TAB_TAB KC_TAB
#define BSP_BSP KC_BSPC
#define SPC_NAV LT(LAYER_NAVIGATION, KC_SPC)
#define PT_SLSH LT(LAYER_SYSTEM, KC_SLSH)

#define KC_ENT_NUM LT(LAYER_NUMERAL, KC_ENT)
#define KC_ENT_NUM_MAC LT(LAYER_NUMERAL_MAC, KC_ENT)

#define SPC_NMC LT(LAYER_NAVIGATION_MAC, KC_SPC)

#ifndef POINTING_DEVICE_ENABLE
#    define DRGSCRL KC_NO
#    define DPI_MOD KC_NO
#    define S_D_MOD KC_NO
#    define SNIPING KC_NO
#endif // !POINTING_DEVICE_ENABLE

// Custom keycodes.
// SFT_COLN: Left Shift on hold, a clean colon on tap. A plain SFT_COLN
// mod-tap is broken here because KC_COLN already embeds Shift (Shift+;); the
// mod-tap's shift bookkeeping cancels that embedded shift on tap and emits a
// bare ';'. Handling the tap explicitly via tap_code16() sidesteps the clash.
//
// PT_TILD: LAYER_SYSTEM on hold, '~' on bare tap, '`' on shift+tap. A plain
// LT(LAYER_SYSTEM, KC_TILD) plus a ko_make_basic(MOD_MASK_SHIFT, KC_TILD, ...)
// override is broken because KC_TILD already embeds Shift (Shift+`); the
// override matches that embedded shift on every tap and strips it, so a bare
// tap emits '`' instead of '~'. Handle the tap explicitly instead.
enum custom_keycodes {
    SFT_COLN = QK_USER,
    PT_TILD,
};

enum combos {
  UI_RPRN,
  ER_LPRN,
  JK_WIN_EQUAL,
  JK_MAC_EQUAL,
};

const uint16_t PROGMEM ui_combo[] = {KC_U, KC_I, COMBO_END};
const uint16_t PROGMEM jk_win_combo[] = {LCTL_T(KC_J), LGUI_T(KC_K), COMBO_END};
const uint16_t PROGMEM jk_mac_combo[] = {LGUI_T(KC_J), LCTL_T(KC_K), COMBO_END};

combo_t key_combos[] = {
  [UI_RPRN] = COMBO(ui_combo, KC_RIGHT_PAREN),
  [JK_WIN_EQUAL] = COMBO(jk_win_combo, KC_EQUAL),
  [JK_MAC_EQUAL] = COMBO(jk_mac_combo, KC_EQUAL),
};

// Restrict the colon->semicolon override to layers that have a *bare* KC_COLN.
// It must not cover the numeral layers (which now use SFT_COLN): the override
// matches KC_COLN's embedded shift and would otherwise strip it on tap.
#define COLON_OVERRIDE_LAYERS ((1 << LAYER_NAVIGATION) | (1 << LAYER_NAVIGATION_MAC))
const key_override_t semicolon_colon_key_override = ko_make_with_layers(MOD_MASK_SHIFT, KC_COLN, KC_SCLN, COLON_OVERRIDE_LAYERS);
const key_override_t underscore_minus_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_UNDS, KC_MINUS);
const key_override_t pipe_backslash_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_PIPE, KC_BSLS);

// This globally defines all key overrides to be used
const key_override_t *key_overrides[] = {
    &semicolon_colon_key_override,
    &underscore_minus_key_override,
    &pipe_backslash_key_override
};

// clang-format off
/** \brief QWERTY layout (3 rows, 10 columns). */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [LAYER_BASE] = LAYOUT_split_3x5_3(
    KC_Q,            KC_W,            KC_E,            KC_R,            KC_T,              KC_Y,            KC_U,            KC_I,            KC_O,            KC_P,
    LSFT_T(KC_A),    LALT_T(KC_S),    LGUI_T(KC_D),    LCTL_T(KC_F),    KC_G,              KC_H,            LCTL_T(KC_J),    LGUI_T(KC_K),    LALT_T(KC_L),    LSFT_T(KC_QUOT),
    KC_Z,            RALT_T(KC_X),    KC_C,            KC_V,            KC_B,              KC_N,            KC_M,            KC_COMM,         KC_DOT,          KC_SLSH,
                                      MO_NAV,          TAB_TAB,         KC_SPC,            KC_ENT_NUM,      BSP_BSP,         ESC_ESC
  ),

  [LAYER_NUMERAL] = LAYOUT_split_3x5_3(
    KC_1,            KC_2,            KC_3,            KC_4,            KC_5,              KC_6,            KC_7,            KC_8,            KC_9,            KC_0,
    KC_LSFT,         KC_LALT,         KC_LGUI,         KC_LCTL,         XXXXXXX,           KC_MINUS,        XXXXXXX,         XXXXXXX,         KC_LALT,         SFT_COLN,
    PT_TILD,         KC_PIPE,         XXXXXXX,         XXXXXXX,         XXXXXXX,           KC_EQUAL,        XXXXXXX,         KC_COMM,         KC_DOT,          PT_SLSH,
                                      MO_NAV,          KC_LBRC,         KC_RBRC,           KC_ENT_NUM,      BSP_BSP,         ESC_ESC
  ),

  [LAYER_NAVIGATION] = LAYOUT_split_3x5_3(
    XXXXXXX,         XXXXXXX,         XXXXXXX,         KC_VOLD,         KC_VOLU,           MS_WHLU,         LCTL(KC_LEFT),   XXXXXXX,         LCTL(KC_RGHT),   XXXXXXX,
    KC_LSFT,         KC_LALT,         KC_LGUI,         KC_LCTL,         MS_BTN1,           KC_LEFT,         KC_DOWN,         KC_UP,           KC_RGHT,         KC_COLN,
    PT_TILD,         KC_RALT,         XXXXXXX,         XXXXXXX,         DRGSCRL,           MS_WHLD,         KC_HOME,         XXXXXXX,         KC_END,          PT_SLSH,
                                      MO_NAV,          TAB_TAB,         _______,           KC_ENT_NUM,      BSP_BSP,         ESC_ESC
  ),

  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  [LAYER_SYSTEM] = LAYOUT_split_3x5_3(
    XXXXXXX,         XXXXXXX,         DF(LAYER_BASE),  XXXXXXX,         QK_BOOT,           QK_BOOT,         XXXXXXX,         DF(LAYER_BASE_MAC), XXXXXXX,      XXXXXXX,
    EE_CLR,          DT_DOWN,         DT_UP,           DT_PRNT,         XXXXXXX,           XXXXXXX,         XXXXXXX,         XXXXXXX,            XXXXXXX,      EE_CLR,
    XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,           XXXXXXX,         XXXXXXX,         XXXXXXX,            XXXXXXX,      XXXXXXX,
                                      XXXXXXX,         XXXXXXX,         KC_CAPS,           KC_CAPS,         XXXXXXX,         XXXXXXX
  ),
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  [LAYER_BASE_MAC] = LAYOUT_split_3x5_3(
    KC_Q,            KC_W,            KC_E,            KC_R,            KC_T,              KC_Y,            KC_U,            KC_I,            KC_O,            KC_P,
    LSFT_T(KC_A),    LALT_T(KC_S),    LGUI_T(KC_D),    LCTL_T(KC_F),    KC_G,              KC_H,            LCTL_T(KC_J),    LGUI_T(KC_K),    LALT_T(KC_L),    LSFT_T(KC_QUOT),
    KC_Z,            RALT_T(KC_X),    KC_C,            KC_V,            KC_B,              KC_N,            KC_M,            KC_COMM,         KC_DOT,          KC_SLSH,
                                      MO_NAV_MAC,      TAB_TAB,         SPC_NMC,           KC_ENT_NUM_MAC,  BSP_BSP,         ESC_ESC
  ),

  [LAYER_NUMERAL_MAC] = LAYOUT_split_3x5_3(
    KC_1,            KC_2,            KC_3,            KC_4,            KC_5,              KC_6,            KC_7,            KC_8,            KC_9,            KC_0,
    KC_LSFT,         KC_LALT,         KC_LGUI,         KC_LCTL,         XXXXXXX,           KC_MINUS,        XXXXXXX,         XXXXXXX,         KC_LALT,         SFT_COLN,
    PT_TILD,         KC_PIPE,         XXXXXXX,         XXXXXXX,         XXXXXXX,           KC_EQUAL,        XXXXXXX,         KC_COMM,         KC_DOT,          PT_SLSH,
                                      MO_NAV_MAC ,     KC_LBRC,         KC_RBRC,           KC_ENT_NUM_MAC,  BSP_BSP,         ESC_ESC
  ),

  [LAYER_NAVIGATION_MAC] = LAYOUT_split_3x5_3(
    XXXXXXX,         XXXXXXX,         XXXXXXX,         KC_VOLD,         KC_VOLU,           MS_WHLU,         LGUI(KC_LEFT),   XXXXXXX,         LGUI(KC_RGHT),   XXXXXXX,
    KC_LSFT,         KC_LALT,         KC_LGUI,         KC_LCTL,         MS_BTN1,           KC_LEFT,         KC_DOWN,         KC_UP,           KC_RGHT,         KC_COLN,
    PT_TILD,         KC_RALT,         XXXXXXX,         XXXXXXX,         DRGSCRL,           MS_WHLD,         KC_HOME,         XXXXXXX,         KC_END,          PT_SLSH,
                                      MO_NAV_MAC,      TAB_TAB,         _______,           KC_ENT_NUM_MAC,  BSP_BSP,         ESC_ESC
  ),
};
// clang-format off

// SFT_COLN: Left Shift on hold, colon on tap, semicolon on (external-shift)+tap.
// Manual tap-hold so the tap goes through tap_code16() instead of a mod-tap,
// which mishandles KC_COLN's embedded shift (see enum comment above).
//   - tap, no other shift held     -> ':'  (KC_COLN)
//   - tap, with another shift held -> ';'  (KC_SCLN), shift suppressed
//   - hold                         -> Left Shift
// PT_TILD: LAYER_SYSTEM (momentary) on hold, tilde/grave on tap.
// Manual tap-hold so the tap emits the symbol directly via tap_code16(),
// avoiding KC_TILD's embedded-Shift clash with a key override (see enum above).
//   - tap, no shift held   -> '~'  (KC_TILD, i.e. Shift+`)
//   - tap, with shift held -> '`'  (KC_GRV), shift suppressed for this tap
//   - hold                 -> LAYER_SYSTEM momentary
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t sft_coln_timer    = 0;
    static uint8_t  sft_coln_ext_shift = 0; // shift held by *other* keys at press time
    static uint16_t pt_tild_timer      = 0;

    if (keycode == PT_TILD) {
        if (record->event.pressed) {
            pt_tild_timer = timer_read();
            layer_on(LAYER_SYSTEM);
        } else {
            layer_off(LAYER_SYSTEM);
            if (timer_elapsed(pt_tild_timer) < TAPPING_TERM) {
                if (get_mods() & MOD_MASK_SHIFT) {
                    // Shift held: suppress it so the host sees a bare '`',
                    // then restore it for subsequent keys.
                    uint8_t saved = get_mods();
                    del_mods(MOD_MASK_SHIFT);
                    send_keyboard_report();
                    tap_code16(KC_GRV);
                    set_mods(saved);
                    send_keyboard_report();
                } else {
                    tap_code16(KC_TILD);
                }
            }
        }
        return false;
    }

    if (keycode == SFT_COLN) {
        if (record->event.pressed) {
            sft_coln_timer     = timer_read();
            sft_coln_ext_shift = get_mods() & MOD_MASK_SHIFT;
            // Only add our own shift when none is held externally. If an external
            // shift is already down, leave it untouched so it survives our release
            // (otherwise a held shift would be cleared after the first tap).
            if (!sft_coln_ext_shift) {
                register_mods(MOD_BIT(KC_LSFT));
            }
        } else {
            if (!sft_coln_ext_shift) {
                unregister_mods(MOD_BIT(KC_LSFT));
            }
            if (timer_elapsed(sft_coln_timer) < TAPPING_TERM) {
                // Tap: pick colon vs semicolon based on externally-held shift.
                if (sft_coln_ext_shift) {
                    // Another shift is down; suppress it just for this tap so the
                    // host sees a bare ';', then restore it for subsequent keys.
                    uint8_t saved = get_mods();
                    del_mods(MOD_MASK_SHIFT);
                    send_keyboard_report();
                    tap_code16(KC_SCLN);
                    set_mods(saved);
                    send_keyboard_report();
                } else {
                    tap_code16(KC_COLN);
                }
            }
        }
        return false;
    }

    return true;
}

#ifdef COMMUNITY_MODULE_BK_POINTING_DEVICE_ENABLE
// Sniping on the navigation layer. Previously done with
// dilemma_set_pointer_sniping_enabled(); the bk_pointing_device module now
// handles it via "auto precision on mouse layer" (AUTO_MOUSE_DEFAULT_LAYER).
// Enable it once; the setting is persisted in EEPROM.
void keyboard_post_init_user(void) {
    _Static_assert(AUTO_MOUSE_DEFAULT_LAYER == LAYER_NAVIGATION, "AUTO_MOUSE_DEFAULT_LAYER must match LAYER_NAVIGATION");
    if (!bkpd_get_auto_precision_on_mouse_layer_enabled()) {
        bkpd_set_auto_precision_on_mouse_layer_enabled(true);
    }
}
#endif // COMMUNITY_MODULE_BK_POINTING_DEVICE_ENABLE
