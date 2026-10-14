#include "startup_video.h"

namespace nr2003::graphics {

static_assert(offsetof(WINDOWPOS, x) == 8 && offsetof(WINDOWPOS, y) == 12);
static_assert(offsetof(WINDOWPOS, flags) == 24);

// NR2003.exe 004E8270..004E83AC.
LRESULT __stdcall startup_video_window_proc_004e8270(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_SETFOCUS:
        BinkPause(startup_video_movie_00986ce8, 0);
        break;
    case WM_KILLFOCUS:
        BinkPause(startup_video_movie_00986ce8, 1);
        break;
    case WM_PAINT:
        paint_startup_video_004e8410(window);
        if (startup_video_buffer_00986cec) BinkBufferBlit(startup_video_buffer_00986cec, nullptr, 1);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_WINDOWPOSCHANGING: {
        auto* position = reinterpret_cast<WINDOWPOS*>(lparam);
        if (!(position->flags & SWP_NOMOVE) && startup_video_buffer_00986cec) {
            std::int32_t x = position->x;
            std::int32_t y = position->y;
            BinkBufferCheckWinPos(startup_video_buffer_00986cec, &x, &y);
            position->x = x;
            position->y = y;
        }
        break;
    }
    case WM_WINDOWPOSCHANGED:
        if (startup_video_buffer_00986cec) {
            BinkBufferSetOffset(startup_video_buffer_00986cec, startup_video_x_00986cdc, startup_video_y_00986ce0);
        }
        break;
    case WM_CHAR:
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        startup_video_stop_00986cf4 = 1;
        break;
    }
    return CallWindowProcA(startup_video_previous_proc_00986cf0,
        static_cast<HWND>(startup_window_00986ce4), message, wparam, lparam);
}

// NR2003.exe 004E8410..004E844B.
void __cdecl paint_startup_video_004e8410(HWND window) {
    PAINTSTRUCT paint;
    const auto dc = BeginPaint(window, &paint);
    PatBlt(dc, 0, 0, 4096, 4096, BLACKNESS);
    EndPaint(window, &paint);
}

}
