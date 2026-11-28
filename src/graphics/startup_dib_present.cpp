#include "startup_dib.h"

#include <Windows.h>

namespace nr2003::graphics {

// NR2003.exe 005D7750..005D77D8, including the original GetLastError call.
void __fastcall present_startup_dib_005d7750(
    StartupDib* dib, void*, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    const auto window_dc = GetDC(static_cast<HWND>(dib->window));
    const auto source_width = dib->width;
    const auto source_height = dib->height;
    const auto source_dc = static_cast<HDC>(dib->memory_dc);
    BOOL copied;
    if (width == source_width && height == source_height) {
        copied = BitBlt(window_dc, x, y, source_width, source_height, source_dc, 0, 0, SRCCOPY);
    } else {
        copied = StretchBlt(window_dc, x, y, width, height, source_dc, 0, 0, source_width, source_height, SRCCOPY);
    }
    if (!copied) GetLastError();
    ReleaseDC(static_cast<HWND>(dib->window), window_dc);
}

}
