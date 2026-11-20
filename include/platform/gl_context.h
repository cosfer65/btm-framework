#pragma once

#include "platform_types.h"

namespace btm::platform
{
    struct context_internals;
    class GLContext
    {
        context_internals* m_internals = nullptr;
        window_handle m_window_handle = nullptr;
        int m_width;
        int m_height;
    public:
        GLContext(window_handle whandle);
        ~GLContext();

        void begin_render();
        void end_render();

        int& width() { return m_width; }
        int& height() { return m_height; }
    };
}
