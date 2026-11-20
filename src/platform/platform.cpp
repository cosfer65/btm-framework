#include "platform.h"

#include "glew.h"
#include "window.h"
#include "gl_context.h"

#include "to_windows.h"

namespace btm::platform {
    static instance_handle ghInstance;
    static FrameWindow* p_main_window = nullptr;

    bool init_framework();
    FrameWindow* create_main_window(bool has_view, int width, int height, const char* title);
    bool pollEvents();

    GLContext* get_current_gl_context();
    void SetAppIcon(int resource_id);


    static INT64 CALLBACK StaticWndProc(HWND hWnd, _UINT msg, WPARAM wParam, LPARAM lParam)
    {
        cWindow* pThis = nullptr;

        if (msg == WM_NCCREATE)
        {
            CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            pThis = reinterpret_cast<cWindow*>(cs->lpCreateParams);
            SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
            pThis->hWnd = hWnd;
        }
        else
        {
            pThis = reinterpret_cast<cWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
        }

        if (pThis && pThis->hWnd == hWnd)
        {
            return pThis->WndProc(msg, wParam, lParam);
        }
        return DefWindowProc(hWnd, msg, wParam, lParam);
    }



    static void RegisterFrameWindowClass(instance_handle hInst, const char* className, _UINT style, WNDPROC wndProc)
    {
        WNDCLASSEX m_wcex;
        ZeroMemory(&m_wcex, sizeof(WNDCLASSEX));
        m_wcex.cbSize = sizeof(WNDCLASSEX);
        m_wcex.style = style;
        m_wcex.lpfnWndProc = wndProc;
        m_wcex.hInstance = to_HINSTANCE(hInst);
        m_wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
        m_wcex.hbrBackground = (HBRUSH)(COLOR_APPWORKSPACE);
        m_wcex.lpszClassName = className;
        // allow the application to customize the window class (e.g. set icons, menu, etc.)
        //theApp->precreate_window(to_HINSTANCE(hInst), &m_wcex);
        RegisterClassEx(&m_wcex);
    }

    static bool RegisterViewWindowClass(instance_handle hInst, const char* className, _UINT style, WNDPROC wndProc)
    {
        WNDCLASS wc = { 0 };
        wc.style = style;
        wc.lpfnWndProc = wndProc;
        wc.hInstance = to_HINSTANCE(hInst);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = className;
        return RegisterClass(&wc) != 0;
    }

    FrameWindow* create_main_window(bool has_view, int width, int height, const char* title)
    {
        RegisterFrameWindowClass(GetModuleHandle(nullptr), "BTM_WindowClass", CS_HREDRAW | CS_VREDRAW, StaticWndProc);
        RegisterViewWindowClass(GetModuleHandle(nullptr), "ViewWindowClass", CS_HREDRAW | CS_VREDRAW | CS_OWNDC | CS_DBLCLKS, StaticWndProc);

        FrameWindow* pFrame = new FrameWindow(GetModuleHandle(nullptr));
        if (!pFrame)
        {
            MessageBox(nullptr, "Failed to create main window", "Error", MB_ICONERROR);
            return nullptr;
        }
        pFrame->config.create_view = has_view;
        pFrame->config.width = width;
        pFrame->config.height = height;
        pFrame->config.title = title;

        DWORD windowStyle = WS_OVERLAPPEDWINDOW;     // define our window style
        DWORD windowExtendedStyle = WS_EX_APPWINDOW; // define the window's extended style

        RECT windowRect = { 0, 0, width, height }; // define our window coordinates

        // adjust window, account for window borders
        AdjustWindowRectEx(&windowRect, windowStyle, 0, windowExtendedStyle);

        HWND hFrame = CreateWindowEx(0, "BTM_WindowClass", title,
            WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
            windowRect.right - windowRect.left, windowRect.bottom - windowRect.top,
            nullptr, nullptr, GetModuleHandle(nullptr),
            pFrame // lpCreateParams -> 'this' for FrameWindow
        );
        pFrame->hWnd = hFrame;

        if (pFrame->hWnd)
        {
            // after the window is created and OpenGL context is ready, we can initialize GLEW and application-specific resources
            // initialize wrangler library
            glewInit();

            // show the window
            pFrame->show_window(SW_SHOWNORMAL);
        }
        else
        {
            delete pFrame;
            MessageBox(nullptr, "Failed to create main window", "Error", MB_ICONERROR);
            return nullptr;
        }
        p_main_window = pFrame;
        return pFrame;
    }

    bool init_framework()
    {
        return true;
    }

    bool pollEvents()
    {
        bool running = true;
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                running = false;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        return running;
    }

    GLContext* get_current_gl_context()
    {
        if (p_main_window)
            return p_main_window->get_gl_context();

        return nullptr;
    }

    void SetAppIcon(int resource_id) {
        HWND hwnd = to_HWND(p_main_window->hWnd);
        instance_handle hInst = nullptr;// ghInstance;
        // Load a 64x64 icon for big icon (task switcher)
        HICON hIconLarge = (HICON)LoadImage(
            to_HINSTANCE(hInst),
            MAKEINTRESOURCE(resource_id),   // icon ID from .rc file
            IMAGE_ICON,
            64, 64,
            LR_DEFAULTCOLOR
        );

        // Load a 32x32 icon for small (title bar)
        HICON hIconSmall = (HICON)LoadImage(
            to_HINSTANCE(hInst),
            MAKEINTRESOURCE(resource_id),
            IMAGE_ICON,
            32, 32,
            LR_DEFAULTCOLOR
        );

        // Apply icons
        SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIconLarge);
        SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIconSmall);
    }





    bool application_active() {
        return pollEvents();
    }
    window_handle create_main_window(int width, int height, const char* title) {
        FrameWindow* window = create_main_window(false, width, height, title);
        window_handle main_window_handle = static_cast<window_handle>(window);
        return main_window_handle;
    }
    void message_box(const char* message){
        MessageBox(nullptr, message, "Message", MB_OK);
    }
    void error_box(const char* message) {
        MessageBox(nullptr, message, "Error", MB_OK | MB_ICONERROR);
    }

    draw_surface get_current_draw_surface() {
        return get_current_gl_context();
    }

    int get_draw_surface_width(draw_surface surface) {
        GLContext* context = static_cast<GLContext*>(surface);
        return context ? context->width() : 0;
    }
    int get_draw_surface_height(draw_surface surface) {
        GLContext* context = static_cast<GLContext*>(surface);
        return context ? context->height() : 0;
    }

    bool begin_render(draw_surface surface) {
        GLContext* context = static_cast<GLContext*>(surface);
        if (context)
        {
            context->begin_render();
            return true;
        }
        return false;
    }
    void end_render(draw_surface surface) {
        GLContext* context = static_cast<GLContext*>(surface);
        if (context)
            context->end_render();
    }
    void terminate_application(window_handle main_window_handle) {
        FrameWindow* window = static_cast<FrameWindow*>(main_window_handle);
        PostMessage(to_HWND(window->hWnd), WM_CLOSE, 0, 0);
    }
}

#if 1
// def _REQUIRED_PLATFORM_MAIN
// declaration of the main function, which is defined by the user of the framework in their application
int my_main();

// entry point of the application, which is called by the operating system
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE, LPTSTR, int nCmdShow) {
    // initialize the btm-framework, which is the backbone of the ppg-framework, and is used in TheMeshProject
    btm::platform::init_framework();
    // and call user main function
    return my_main();
}
#endif
