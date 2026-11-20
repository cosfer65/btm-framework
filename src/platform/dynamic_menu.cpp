#include "dynamic_menu.h"
#include "cmd_target.h"
#include "window.h"

#include <Windows.h>

#include "to_windows.h"
#include <map>

namespace btm::platform
{
    class menu_worker;

    struct menu_works
    {
        menu_worker* instance;
        WNDPROC oldWndProc;
    };

    static std::map<HWND, menu_works> g_WindowMenuWorkers;

    class menu_worker
    {
    public:
        menu_worker() : m_MenuBar(CreateMenu()), m_NextId(1000) {
        }

        ~menu_worker() {
            DestroyMenu(m_MenuBar);
        }

        // Attach this menu to a window
        void attach_to_window(HWND hwnd) {
            // Install menu bar
            SetMenu(hwnd, m_MenuBar);
            DrawMenuBar(hwnd);

            // Subclass WndProc once
            WNDPROC oldWndProc = NULL;
            if (!oldWndProc)
            {
                oldWndProc = reinterpret_cast<WNDPROC>(
                    SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(MenuWndProc))
                    );
            }
            g_WindowMenuWorkers[hwnd] = { this, oldWndProc };
        }

        // Create a submenu and return its handle
        HMENU create_submenu(const std::string& label) {
            HMENU submenu = CreatePopupMenu();

            AppendMenu(m_MenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(submenu), label.c_str());
            return submenu;
        }

        // Add an item to a menu or submenu
        int add_item(HMENU parent, const std::string& label, MenuCallback cb) {
            int id = m_NextId++;

            AppendMenu(parent, MF_STRING, id, label.c_str());
            register_callback(id, std::move(cb));

            return id;
        }

        // Add a separator
        void add_separator(HMENU parent) {
            AppendMenu(parent, MF_SEPARATOR, 0, nullptr);
        }

        // Remove an item dynamically
        void remove_item(int commandId) {
            // Remove callback
            m_Callbacks.erase(commandId);

            // Remove from menu (search all submenus)
            MENUITEMINFOA info = {};
            info.cbSize = sizeof(info);

            int count = GetMenuItemCount(m_MenuBar);
            for (int i = 0; i < count; ++i)
            {
                HMENU submenu = GetSubMenu(m_MenuBar, i);
                if (!submenu) continue;

                int subCount = GetMenuItemCount(submenu);
                for (int j = 0; j < subCount; ++j)
                {
                    _UINT id = GetMenuItemID(submenu, j);
                    if (id == (_UINT)commandId)
                    {
                        RemoveMenu(submenu, j, MF_BYPOSITION);
                        return;
                    }
                }
            }
        }

        // Rebuild the entire menu bar (optional)
        void refresh() {
            HWND hwnd = GetForegroundWindow();
            DrawMenuBar(hwnd);
        }

    private:
        HMENU m_MenuBar;
        std::unordered_map<int, MenuCallback> m_Callbacks;
        int m_NextId;

        void register_callback(int id, MenuCallback cb) {
            m_Callbacks[id] = std::move(cb);
        }
        static LRESULT CALLBACK MenuWndProc(HWND hWnd, _UINT msg, WPARAM wParam, LPARAM lParam) {
            menu_works& works = g_WindowMenuWorkers[hWnd];
            menu_worker* s_Instance = works.instance;
            if (msg == WM_COMMAND && s_Instance)
            {
                int id = LOWORD(wParam);
                auto it = s_Instance->m_Callbacks.find(id);

                if (it != s_Instance->m_Callbacks.end())
                {
                    if (it->second) {
                        it->second();
                        return 0;
                    }
                }
                // also check the global callback registry for command callbacks, which allows for more centralized command handling
                if (invoke_cmd_callback(id, 0)) {
                    return 0;
                }
            }

            return CallWindowProc(works.oldWndProc, hWnd, msg, wParam, lParam);
        }
    };

    //////////////////////////////////////////////////////////////
    menu::menu() {
        handle = new menu_worker();
    }
    menu::~menu() {
        if (handle) {
            delete static_cast<menu_worker*>(handle);
            handle = nullptr;
        }
    }

    menu_handle menu::get_handle() {
        return handle;
    }

    menu_handle menu::create_submenu(const std::string& label) {
        if (!handle) return nullptr;
        menu_worker* m = static_cast<menu_worker*>(handle);
        return m->create_submenu(label);
    }

    void menu::attach_to_window(window_handle w) {
        FrameWindow* window = static_cast<FrameWindow*>(w);
        menu_worker* m = static_cast<menu_worker*>(handle);
        m->attach_to_window(to_HWND(window->hWnd));
    }

    int menu::add_item(menu_handle parent, const std::string& label, MenuCallback cb) {
        if (!handle) return -1;
        menu_worker* m = static_cast<menu_worker*>(handle);
        HMENU parentMenu = static_cast<HMENU>(parent);
        return m->add_item(parentMenu, label, cb);
    }

    void menu::add_separator(menu_handle parent) {
        if (!handle) return;
        menu_worker* m = static_cast<menu_worker*>(handle);
        HMENU parentMenu = static_cast<HMENU>(parent);
        m->add_separator(parentMenu);
    }
}