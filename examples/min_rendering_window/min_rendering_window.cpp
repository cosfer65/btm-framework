#include "platform.h"
#include "glew.h"

// this sample demonstates the smallest functional application 
// based on btm-framework that can render something to the screen.

// this is the rendering function that will be called every frame
void render() {
    // Get the current draw surface (the window's framebuffer)
    btm::platform::draw_surface surface = btm::platform::get_current_draw_surface();
    if (!surface)
        return;
    // Begin rendering to the draw surface
    btm::platform::begin_render(surface);

    // use this color to clear the background
    glClearColor(0.2f, 0.4f, 0.6f, 1.f);
    // clear the background with the color above
    glClear(GL_COLOR_BUFFER_BIT);

    // we have finished drawing, flip the buffers to display the result
    btm::platform::end_render(surface);
}

int my_main() {
    // create the main application window 
    // with a width of 800 pixels, 
    // a height of 600 pixels, 
    // and a title of "Minimum Rendering Window"
    auto pFrame = btm::platform::create_main_window(800, 600, "Minimum Rendering Window");

    // while the application is active, keep rendering
    while (btm::platform::application_active()) {
        render();
    }

    return 0;
}
