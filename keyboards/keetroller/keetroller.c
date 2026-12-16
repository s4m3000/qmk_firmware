/* License header
 *
 */

#include QMK_KEYBOARD_H
#include "mouse_2_movement.h"

g_mode_state curr_g_mode = _NORMAL; // `curr_g_mode` state is changed in `keymap.c`

report_mouse_t pointing_device_task_kb(report_mouse_t mouse_report) {
    move_player_character(mouse_report, curr_g_mode != _NORMAL);

    return mouse_report;
}

bool pointing_device_send(void) {
    static report_mouse_t old_report         = {};
    report_mouse_t        current_report     = pointing_device_get_report();
    const bool            normal_mode        = curr_g_mode == _NORMAL;
    bool                  should_send_report = has_mouse_report_changed(&current_report, &old_report) && normal_mode;

    if (should_send_report) {
        host_mouse_send(&current_report);
    }
    // send it and 0 it out except for buttons, so those stay until they are explicitly over-ridden using update_pointing_device
    uint8_t buttons = current_report.buttons;
    if (normal_mode) {
        memset(&current_report, 0, sizeof(current_report));
        current_report.buttons = buttons;
        memcpy(&old_report, &current_report, sizeof(current_report));
        pointing_device_set_report(current_report);
    }

    return should_send_report || buttons;
}