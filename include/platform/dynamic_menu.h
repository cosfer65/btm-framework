#pragma once

#include "platform_types.h"

#include <functional>
#include <string>

namespace btm::platform
{
    using MenuCallback = std::function<void()>;

    class menu {
        menu_handle handle;
    public:
        menu();
        ~menu();
        menu_handle get_handle();
        void attach_to_window(window_handle w);

        menu_handle create_submenu(const std::string& label);

        // Add an item to a menu or submenu
        int add_item(menu_handle parent, const std::string& label, MenuCallback cb);
        // Add a separator
        void add_separator(menu_handle parent);

    };

}
