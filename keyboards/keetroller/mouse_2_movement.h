/* License header
 *
 */

#pragma once

// #include QMK_KEYBOARD_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// extern bool game_mode;
/**
 * @brief Indicate if slow movement is enabled.
 * When slow movement is enabled, moving the analog stick only half way will send send the movement keycodes modified with `RCTL`. */

typedef enum {
    _NORMAL,   // Mouse report is sent to host.
    _G_MODE_1, // No mouse report sent, stick moved half way results in slow movement.
    _G_MODE_2, // No mouse report sent, only one movement speed is handled.
} g_mode_state;

/**
 * @brief Indicate which keyboard mode is active.
 * When game mode is active, reports from the keeb's pointing device will be translated into keycodes.
 * E.g. moving the pointing device all the way to the left will then result in `KC_J`, moving it only half way will send `RCTL(KC_J)` if `curr_g_mode` is `_G_MODE_1`.
 * The mouse report it self will not be sent to the computer.
 * @note We don't use WASD for the translated movement commands but IJKL (same pattern but on the right hand side).
 **/
extern g_mode_state curr_g_mode;

extern void move_player_character(const report_mouse_t mouse_report, const g_mode_state game_mode);