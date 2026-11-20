#pragma once

#include "platform_types.h"

// this module ties the ppg framework with the btm-framework used in TheMeshProject
namespace btm::platform {
    // we hide the btm-framework behind a simple interface,
    // to avoid exposing the btm-framework to the user
    window_handle create_main_window(int width, int height, const char* title);
    bool application_active();
    void terminate_application(window_handle main_window_handle);

    void message_box(const char* message);
    void error_box(const char* message);

    draw_surface get_current_draw_surface();
    int get_draw_surface_width(draw_surface surface);
    int get_draw_surface_height(draw_surface surface);
    bool begin_render(draw_surface surface);
    void end_render(draw_surface surface);
}
