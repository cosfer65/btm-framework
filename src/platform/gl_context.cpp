#include "gl_context.h"
#include <windows.h>

namespace btm::platform
{
    struct context_internals {
        HWND hWnd = nullptr;
        HGLRC hGLRC = nullptr;
        HDC hDC = nullptr;
    };

    GLContext::GLContext(window_handle whandle)
    {
        m_internals = new context_internals();
        m_window_handle = whandle;
        HWND hwnd = static_cast<HWND>(whandle);
        // Initialize OpenGL context here using hwnd
        PIXELFORMATDESCRIPTOR pfd = {
            sizeof(PIXELFORMATDESCRIPTOR),
            1,
            PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
            PFD_TYPE_RGBA,
            32,
            0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0,
            32, // depth buffer
            32, // stencil buffer
            0,
            PFD_MAIN_PLANE,
            0, 0, 0, 0 };

        m_internals->hWnd = hwnd;
        m_internals->hDC = GetDC(hwnd);
        int pf = ChoosePixelFormat(m_internals->hDC, &pfd);
        if (!pf) {
            ReleaseDC(hwnd, m_internals->hDC);
            return;
        }

        if (!SetPixelFormat(m_internals->hDC, pf, &pfd)) {
            ReleaseDC(hwnd, m_internals->hDC);
            return;
        }
        m_internals->hGLRC = wglCreateContext(m_internals->hDC);
        wglMakeCurrent(m_internals->hDC, m_internals->hGLRC);
    }

    GLContext::~GLContext()
    {
        // Clean up OpenGL context here
        if (m_internals->hGLRC)
        {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(m_internals->hGLRC);
            m_internals->hGLRC = nullptr;
        }
        if (m_internals->hDC)
        {
            ReleaseDC(m_internals->hWnd, m_internals->hDC);
            m_internals->hDC = nullptr;
        }
        delete m_internals;
        m_internals = nullptr;
    }

    void GLContext::begin_render()
    {
        // Set up OpenGL state for rendering
        wglMakeCurrent(m_internals->hDC, m_internals->hGLRC);
    }

    void GLContext::end_render()
    {
        // Swap buffers or perform any necessary cleanup after rendering
        SwapBuffers(m_internals->hDC);
    }
}