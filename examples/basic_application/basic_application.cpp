#include "platform.h"
#include "glew.h"
#include "types.h"

#include "dynamic_menu.h"
#include "window.h"

// this sample demonstates how to create a menu in a btm-framework application

void render() {
    btm::platform::draw_surface surface = btm::platform::get_current_draw_surface();
    if (!surface)
        return;
    btm::platform::begin_render(surface);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_MULTISAMPLE);

    glClearColor(0.2f, 0.4f, 0.6f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    btm::platform::end_render(surface);
}

int my_main() {
    auto pFrame = btm::platform::create_main_window(800, 600, "basic Application");
    //-----
    // declare the menu class (must live throuout the application lifetime)
    btm::platform::menu mainMenu;

    // create a submenu called "File" and add an item called "Exit" to it
    auto fileMenu = mainMenu.create_submenu("File");
    int exitId = mainMenu.add_item(fileMenu, "Exit", [pFrame]() {
        // exit terminates the application and closes the window
        btm::platform::terminate_application(pFrame);
        });
    // finally attach the menu to the window so it will be displayed
    mainMenu.attach_to_window(pFrame);
    //-----

    // go throuhg the applcation main loop
    while (btm::platform::application_active()) {
        render();
    }

    return 0;
}