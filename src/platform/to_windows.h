#pragma once

#include <Windows.h>
// convert handles to windows types
#include "platform_types.h"

namespace btm::platform {
    inline HWND to_HWND(window_handle hWnd) {
        return reinterpret_cast<HWND>(hWnd);
    }
    inline HINSTANCE to_HINSTANCE(instance_handle hinst) {
        return reinterpret_cast<HINSTANCE>(hinst);
    }	
}
