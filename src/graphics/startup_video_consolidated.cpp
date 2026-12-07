#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "startup_video.h"
#include "../core/crt_c_initializers.h"
#include "../core/crt_formatted_output.h"

// === src/graphics/startup_video_loop.cpp ===
namespace nr2003::core {

using namespace nr2003::graphics;

// NR2003.exe 004E7E90..004E8116.
void __cdecl startup_intro_004e7e90(const char* filename, std::int32_t x, std::int32_t y) {
    if (!filename) return;
    startup_window_00986ce4 = GetActiveWindow();
    if (!startup_window_00986ce4) {
        const auto handle = startup_handle_005cfe9a();
        if (handle) startup_window_00986ce4 = *static_cast<void**>(handle);
        if (!startup_window_00986ce4) return;
    }
    SetForegroundWindow(static_cast<HWND>(startup_window_00986ce4));
    startup_video_previous_proc_00986cf0 = reinterpret_cast<WNDPROC>(
        SetWindowLongA(static_cast<HWND>(startup_window_00986ce4), GWL_WNDPROC,
            static_cast<LONG>(nr::platform::ptr_to_u32(startup_video_window_proc_004e8270))));
    startup_video_x_00986cdc = x;
    startup_video_y_00986ce0 = y;
    BinkSetSoundSystem(reinterpret_cast<void*>(BinkOpenDirectSound), 0);

    char path[260];
    std::strcpy(path, startup_home_005cfd1a());
    std::memcpy(path + std::strlen(path), &startup_video_home_separator_00748410, 2);
    std::strcat(path, filename);
    startup_video_movie_00986ce8 = BinkOpen(path, 0);
    if (!startup_video_movie_00986ce8 && startup_cd_present_005cfe94()) {
        std::strcpy(path, startup_cd_home_005cfe8e());
        std::memcpy(path + std::strlen(path), &startup_video_cd_separator_00748412, 2);
        std::strcat(path, filename);
        startup_video_movie_00986ce8 = BinkOpen(path, 0);
    }
    if (startup_video_movie_00986ce8) {
        startup_video_buffer_00986cec = BinkBufferOpen(static_cast<HWND>(startup_window_00986ce4),
            startup_video_word(startup_video_movie_00986ce8, 0),
            startup_video_word(startup_video_movie_00986ce8, 4), 0);
        if (!startup_video_buffer_00986cec) {
            // The original failure path closes the movie but leaves its global pointer unchanged.
            BinkClose(startup_video_movie_00986ce8);
        } else {
            BinkBufferSetOffset(startup_video_buffer_00986cec, startup_video_x_00986cdc, startup_video_y_00986ce0);
            MSG message;
            for (;;) {
                if (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
                    if (message.message == WM_QUIT) break;
                    TranslateMessage(&message);
                    DispatchMessageA(&message);
                    if (startup_video_stop_00986cf4) break;
                } else if (!BinkWait(startup_video_movie_00986ce8)) {
                    if (!draw_startup_video_frame_004e8120(startup_video_movie_00986ce8, startup_video_buffer_00986cec)) break;
                } else {
                    pace_startup_video_004e8190(500);
                }
            }
            if (startup_video_movie_00986ce8) {
                BinkClose(startup_video_movie_00986ce8);
                startup_video_movie_00986ce8 = nullptr;
            }
            if (startup_video_buffer_00986cec) {
                BinkBufferClose(startup_video_buffer_00986cec);
                startup_video_buffer_00986cec = nullptr;
            }
        }
    }
    SetWindowLongA(static_cast<HWND>(startup_window_00986ce4), GWL_WNDPROC,
        static_cast<LONG>(nr::platform::ptr_to_u32(startup_video_previous_proc_00986cf0)));
}

}

// === src/graphics/startup_video_frame.cpp ===
namespace nr2003::graphics {

// NR2003.exe 004E8120..004E818F.
bool __cdecl draw_startup_video_frame_004e8120(StartupBinkMovie* movie, StartupBinkBuffer* buffer) {
    BinkDoFrame(movie);
    if (BinkBufferLock(buffer)) {
        BinkCopyToBuffer(movie,
            reinterpret_cast<void*>(startup_video_word(buffer, 0x14)),
            static_cast<std::int32_t>(startup_video_word(buffer, 0x18)),
            startup_video_word(buffer, 4), 0, 0, startup_video_word(buffer, 0x10));
        BinkBufferUnlock(buffer);
    }
    const auto rectangles = BinkGetRects(movie, startup_video_word(buffer, 0x10));
    BinkBufferBlit(buffer, reinterpret_cast<const char*>(movie) + 0x34, rectangles);
    if (startup_video_word(movie, 0x0C) == startup_video_word(movie, 8)) return false;
    BinkNextFrame(movie);
    return true;
}

}

// === src/graphics/startup_video_pace.cpp ===
namespace nr2003::graphics {

// NR2003.exe 004E8190..004E8268.
std::int32_t __cdecl pace_startup_video_004e8190(std::int32_t microseconds) {
    if (!startup_video_frequency_ready_00986d00) {
        startup_video_frequency_ready_00986d00 = 1;
        QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(startup_video_frequency_00748408));
    }
    startup_video_pending_00986cf8 = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(startup_video_pending_00986cf8) + microseconds);
    const auto adjusted = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(startup_video_pending_00986cf8) - startup_video_compensation_00986cfc);
    if (adjusted <= 1000) return adjusted;

    startup_video_pending_00986cf8 = adjusted;
    LARGE_INTEGER before, after;
    QueryPerformanceCounter(&before);
    Sleep(startup_video_pending_00986cf8 / 1000);
    QueryPerformanceCounter(&after);
    const auto elapsed = static_cast<std::uint64_t>(after.QuadPart) - static_cast<std::uint64_t>(before.QuadPart);
    const auto scaled = nr2003::core::crt_multiply_006c69f0(elapsed, 1000000);
    const auto frequency = static_cast<std::uint64_t>(startup_video_frequency_00748408[0]) |
        (static_cast<std::uint64_t>(startup_video_frequency_00748408[1]) << 32);
    const auto measured = nr2003::core::crt_unsigned_divide64_006c6980(scaled, frequency);
    startup_video_compensation_00986cfc = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(measured) - startup_video_pending_00986cf8);
    const auto milliseconds = startup_video_pending_00986cf8 / 1000;
    startup_video_pending_00986cf8 %= 1000;
    return milliseconds;
}

}

// === src/graphics/startup_video_window.cpp ===
namespace nr2003::graphics {

NR_ASSERT_LAYOUT_32((offsetof(WINDOWPOS, x) == 8 && offsetof(WINDOWPOS, y) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(WINDOWPOS, flags) == 24), "");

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

// === src/graphics/startup_video_data.cpp ===
namespace nr2003::graphics {

std::uint32_t startup_video_frequency_00748408[2] = {1000, 0};
std::uint16_t startup_video_home_separator_00748410 = 0x005c;
std::uint16_t startup_video_cd_separator_00748412 = 0x005c;

}

// === src/graphics/startup_video_native.cpp ===
namespace nr2003::graphics {

// Main 005CFE94 and 005CFE8E forward to RTS.
bool __cdecl startup_cd_present_005cfe94() { return ::fileCdromPresent(); }
const char* __cdecl startup_cd_home_005cfe8e() { return ::fileGetCdromHomeDir(); }

}
