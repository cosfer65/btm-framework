#pragma once

#include "types.h"
#include "platform_types.h"

#include <string>
#include "cmd_target.h"

namespace btm::platform
{
    class GLContext;

    class cWindow :public command_target
    {
        void handle_mouse_message(_UINT message, _UINT64 wParam, _INT64 lParam);
        int wwidth = 0, wheight = 0;

        GLContext* pGLContext = nullptr;

    public:
        struct Config
        {
            int width = 1280;
            int height = 720;
            std::string title = "TheMeshProject";
        };

        window_handle hWnd = nullptr;
        // if window supports OpenGL drawing MUST have its own GLContext
        bool supports_gl = false;

        cWindow() {};
        virtual ~cWindow() {}
        
        inline GLContext* get_gl_context() {
            return pGLContext;
        }

        // Instance window procedure
        virtual _INT64 WndProc(_UINT msg, _UINT64 wParam, _INT64 lParam);

        bool show_window(int nCmdShow);
        virtual _INT64 OnPaint();
        virtual _INT64 OnSize(int cx, int cy)
        {
            wwidth = cx;
            wheight = cy;
            return 0;
        }
        int get_width() const { return wwidth; }
        int get_height() const { return wheight; }
        virtual _INT64 OnCreate();
        virtual _INT64 OnDestroy();

        virtual _INT64 OnMinimize(int wid, int hei) {
            OnSize(wid, hei);
            return 0;
        }
        virtual _INT64 OnMaximize(int wid, int hei) {
            OnSize(wid, hei);
            return 0;
        }
        virtual _INT64 OnRestored(int wid, int hei) {
            OnSize(wid, hei);
            return 0;
        }

        virtual void render() {}

        virtual void onMouseMove(int x, int y, _UINT64 extra) {}
        virtual void onLMouseDown(int x, int y, _UINT64 extra) {}
        virtual void onLMouseUp(int x, int y, _UINT64 extra) {}
        virtual void onLDblClick(int x, int y, _UINT64 extra) {}
        virtual void onRMouseDown(int x, int y, _UINT64 extra) {}
        virtual void onRMouseUp(int x, int y, _UINT64 extra) {}
        virtual void onRDblClick(int x, int y, _UINT64 extra) {}
        virtual void onMMouseDown(int x, int y, _UINT64 extra) {}
        virtual void onMMouseUp(int x, int y, _UINT64 extra) {}
        virtual void onMDblClick(int x, int y, _UINT64 extra) {}
        virtual void onMouseWheel(int delta, _UINT64 extra) {}

        virtual void on_key_down(int key) {}
        virtual void on_key_up(int key) {}
    };

    class glView : public cWindow
    {
    public:
        glView();
        virtual ~glView() {}

        virtual _INT64 OnPaint();

        virtual void render();
    };

    class FrameWindow : public cWindow
    {
    public:
        struct Config
        {
            bool create_view = true;
            int width = 1280;
            int height = 720;
            std::string title = "TheMeshProject";
        } config;
        instance_handle hInst = nullptr;
        glView* pView = nullptr;

        FrameWindow(instance_handle hInstance);

        virtual _INT64 OnCreate();
        virtual glView* create_view() {
            return new glView();
        }
        virtual glView* get_view() {
            if (pView == nullptr) {
                pView = create_view();
            }
            return pView;
        }

        GLContext* get_gl_context() {
            if (pView)
                return pView->get_gl_context();
            else
                return cWindow::get_gl_context();
        }

        virtual _INT64 OnSize(int cx, int cy);
        _INT64 OnDestroy();
    };
} // namespace btm
