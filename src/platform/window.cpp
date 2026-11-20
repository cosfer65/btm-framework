#include "glew.h"
#include "window.h"
#include "gl_context.h"

#include "to_windows.h"

namespace btm::platform
{
    _INT64 cWindow::OnCreate() {
        if (supports_gl)
            pGLContext = new GLContext(hWnd);
        return 0;
    }
    _INT64 cWindow::OnDestroy()
    {
        if (pGLContext)
        {
            delete pGLContext;
            pGLContext = nullptr;
        }
        hWnd = nullptr;
        return 0;
    }

    void cWindow::handle_mouse_message(_UINT message, WPARAM wParam, LPARAM lParam)
    {
        int x, y;
        x = LOWORD(lParam);
        y = HIWORD(lParam);
        _UINT64 extra = wParam & 0x7f;

        switch (message)
        {
        case WM_MOUSEMOVE:
            onMouseMove(x, y, extra);
            break;
        case WM_LBUTTONDOWN:
            onLMouseDown(x, y, extra);
            break;
        case WM_LBUTTONUP:
            onLMouseUp(x, y, extra);
            break;
        case WM_LBUTTONDBLCLK:
            onLDblClick(x, y, extra);
            break;
        case WM_RBUTTONDOWN:
            onRMouseDown(x, y, extra);
            break;
        case WM_RBUTTONUP:
            onRMouseUp(x, y, extra);
            break;
        case WM_RBUTTONDBLCLK:
            onRDblClick(x, y, extra);
            break;
        case WM_MBUTTONDOWN:
            onMMouseDown(x, y, extra);
            break;
        case WM_MBUTTONUP:
            onMMouseUp(x, y, extra);
            break;
        case WM_MBUTTONDBLCLK:
            onMDblClick(x, y, extra);
            break;
        case WM_MOUSEWHEEL:
            x = GET_WHEEL_DELTA_WPARAM(wParam);
            y = 0;
            onMouseWheel(x, extra);
            break;
        }
        invoke_mouse_callback(message, x, y, extra);
    }

    _INT64 cWindow::WndProc(_UINT msg, WPARAM wParam, LPARAM lParam)
    {
        if (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST)
        {
            handle_mouse_message(msg, wParam, lParam);
            return 0;
        }
        switch (msg)
        {
        case WM_SIZE:       // window size change
            switch (wParam) // evaluate
            {
            case SIZE_MINIMIZED: // minimized?
                OnMinimize(LOWORD(lParam), HIWORD(lParam));
                return 0;

            case SIZE_MAXIMIZED: // maximized?
                OnMaximize(LOWORD(lParam), HIWORD(lParam));
                return 0;

            case SIZE_RESTORED: // restored?
                OnRestored(LOWORD(lParam), HIWORD(lParam));
                return 0;
            default:
                OnSize(LOWORD(lParam), HIWORD(lParam));
                return 0;
            }
            break;

        case WM_KEYDOWN:
            if ((wParam >= 0) && (wParam <= 255))
            { // Is Key (wParam) In A Valid Range?
                if (invoke_kbd_callback(WM_KEYDOWN, (int)wParam)) return 0; // handled by callback
                on_key_down((int)wParam);
                return 0;
            }
            break;

        case WM_KEYUP:
            if ((wParam >= 0) && (wParam <= 255))
            { // Is Key (wParam) In A Valid Range?
                if (invoke_kbd_callback(WM_KEYUP, (int)wParam)) return 0; // handled by callback
                on_key_up((int)wParam);
                return 0;             // Return
            }
            break;

        case WM_CREATE:
            return OnCreate();
            break;
        case WM_PAINT:
            return OnPaint();
            break;
        case WM_COMMAND:
            if (invoke_cmd_callback(LOWORD(wParam), 0)) return 0; // handled by callback
            break;
        case WM_DESTROY:
            return OnDestroy();
            break;
        }
        return DefWindowProc(to_HWND(hWnd), msg, wParam, lParam);
    }

    bool cWindow::show_window(int nCmdShow)
    {
        if (hWnd)
        {
            ShowWindow(to_HWND(hWnd), nCmdShow);
            UpdateWindow(to_HWND(hWnd));
            return true;
        }
        return false;
    }

    INT64 cWindow::OnPaint()
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(to_HWND(hWnd), &ps);
        EndPaint(to_HWND(hWnd), &ps);

        return 0;
    }

    ////////////////////////////////////////////////////////////////
    glView::glView() : cWindow() {
        supports_gl = true;
    }

    INT64 glView::OnPaint()
    {
        PAINTSTRUCT ps;
        BeginPaint(to_HWND(hWnd), &ps);
        EndPaint(to_HWND(hWnd), &ps);
        return 0;
    }

    void glView::render()
    {
        if (!get_gl_context())
            return;

        get_gl_context()->begin_render();

        RECT rc;
        GetClientRect(to_HWND(hWnd), &rc);
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;
        if (height <= 0)
            height = 1;

        // if (width < 2 || height < 2) abort();

        glClearColor(0.0f, .0f, 0.0f, 1.f);
        // clear screen and depth buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Example: simple triangle
        glBegin(GL_TRIANGLES);
        glColor3f(1, 0, 0);
        glVertex2f(-0.5f, -0.5f);
        glColor3f(0, 1, 0);
        glVertex2f(0.5f, -0.5f);
        glColor3f(0, 0, 1);
        glVertex2f(0.0f, 0.5f);
        glEnd();

        get_gl_context()->end_render();
    }

    FrameWindow::FrameWindow(instance_handle hInstance) : hInst(hInstance) {}

    INT64 FrameWindow::OnDestroy()
    {
        if (pView)
        {
            delete pView;
            pView = nullptr;
        }
        PostQuitMessage(0);
        return 0;
    }

    INT64 FrameWindow::OnCreate()
    {
        if (config.create_view) {
            // the view window will handle OpenGL
            supports_gl = false;

            // Create the view object
            pView = create_view();

            HWND hView = CreateWindowEx(
                0, "ViewWindowClass", nullptr, WS_CHILD | WS_VISIBLE,
                0, 0, 0, 0,
                to_HWND(hWnd), nullptr, to_HINSTANCE(hInst),
                pView // lpCreateParams -> 'this' for glView
            );

            if (!hView)
            {
                MessageBox(to_HWND(hWnd), "Failed to create view window", "Error", MB_ICONERROR);
                return -1;
            }
        }
        else {
            supports_gl = true;
            cWindow::OnCreate();
        }
        return 0;
    }

    INT64 FrameWindow::OnSize(int cx, int cy)
    {
        if (pView && pView->hWnd)
        {
            MoveWindow(to_HWND(pView->hWnd), 0, 0, cx, cy, TRUE);
            pView->OnSize(cx, cy);
        }
        else if (get_gl_context())
        {
            get_gl_context()->width() = cx;
            get_gl_context()->height() = cy;
        }
        return 0;
    }
} // namespace btm