#pragma once

#include <windows.h>

namespace nr2003::runtime::sierraup::window_detail {

// 0043701F..0043703A: User32 sees cleared user data before destruction.
inline void close_native_window(HWND handle, HWND volatile& liveHandle) {
    if (handle) {
        SetWindowLongA(handle, GWLP_USERDATA, 0);
        DestroyWindow(liveHandle);
    }
}

} // namespace nr2003::runtime::sierraup::window_detail
