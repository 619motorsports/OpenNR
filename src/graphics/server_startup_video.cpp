#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "startup_video.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::server {

extern HWND volatile startup_window_00985d54;
extern "C" void* (__cdecl* server_window_address_006e8544)();

namespace {

std::int32_t video_x;
std::int32_t video_y;
StartupBinkMovie* video_movie;
StartupBinkBuffer* video_buffer;
WNDPROC previous_window_proc;
std::int32_t stop_video;
std::int32_t pending_microseconds;
std::int32_t sleep_compensation;
std::int32_t frequency_ready;
LARGE_INTEGER counter_frequency = {{1000, 0}};

NR_ASSERT_LAYOUT_32((offsetof(WINDOWPOS, x) == 8 && offsetof(WINDOWPOS, y) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(WINDOWPOS, flags) == 24), "");

// Server 004E7C30.
bool __cdecl draw_startup_video_frame(StartupBinkMovie* movie, StartupBinkBuffer* buffer) {
    using graphics::startup_video_word;
    BinkDoFrame(movie);
    if (BinkBufferLock(buffer)) {
        BinkCopyToBuffer(movie, reinterpret_cast<void*>(startup_video_word(buffer, 0x14)),
            static_cast<std::int32_t>(startup_video_word(buffer, 0x18)), startup_video_word(buffer, 4),
            0, 0, startup_video_word(buffer, 0x10));
        BinkBufferUnlock(buffer);
    }
    const auto rectangles = BinkGetRects(movie, startup_video_word(buffer, 0x10));
    BinkBufferBlit(buffer, reinterpret_cast<const char*>(movie) + 0x34, rectangles);
    if (startup_video_word(movie, 0x0c) == startup_video_word(movie, 8)) return false;
    BinkNextFrame(movie);
    return true;
}

// Server 004E7CA0.
std::int32_t __cdecl pace_startup_video(std::int32_t microseconds) {
    if (!frequency_ready) {
        frequency_ready = 1;
        QueryPerformanceFrequency(&counter_frequency);
    }
    pending_microseconds = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(pending_microseconds) + microseconds);
    const auto adjusted = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(pending_microseconds) - sleep_compensation);
    if (adjusted <= 1000) return adjusted;

    pending_microseconds = adjusted;
    LARGE_INTEGER before, after;
    QueryPerformanceCounter(&before);
    Sleep(pending_microseconds / 1000);
    QueryPerformanceCounter(&after);
    const auto elapsed = static_cast<std::uint64_t>(after.QuadPart) - static_cast<std::uint64_t>(before.QuadPart);
    const auto measured = elapsed * 1000000 / static_cast<std::uint64_t>(counter_frequency.QuadPart);
    sleep_compensation = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(measured) - pending_microseconds);
    const auto milliseconds = pending_microseconds / 1000;
    pending_microseconds %= 1000;
    return milliseconds;
}

// Server 004E7F20.
void __cdecl paint_startup_video(HWND window) {
    PAINTSTRUCT paint;
    const auto dc = BeginPaint(window, &paint);
    PatBlt(dc, 0, 0, 4096, 4096, BLACKNESS);
    EndPaint(window, &paint);
}

// Server 004E7D80.
LRESULT CALLBACK startup_video_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_SETFOCUS:
        BinkPause(video_movie, 0);
        break;
    case WM_KILLFOCUS:
        BinkPause(video_movie, 1);
        break;
    case WM_PAINT:
        paint_startup_video(window);
        if (video_buffer) BinkBufferBlit(video_buffer, nullptr, 1);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_WINDOWPOSCHANGING: {
        auto* position = reinterpret_cast<WINDOWPOS*>(lparam);
        if (!(position->flags & SWP_NOMOVE) && video_buffer) {
            auto x = static_cast<std::int32_t>(position->x);
            auto y = static_cast<std::int32_t>(position->y);
            BinkBufferCheckWinPos(video_buffer, &x, &y);
            position->x = x;
            position->y = y;
        }
        break;
    }
    case WM_WINDOWPOSCHANGED:
        if (video_buffer) BinkBufferSetOffset(video_buffer, video_x, video_y);
        break;
    case WM_CHAR:
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        stop_video = 1;
        break;
    }
    return CallWindowProcA(previous_window_proc, startup_window_00985d54, message, wparam, lparam);
}

} // namespace

// Server 004E79A0.
void __cdecl startup_intro_004e79a0(const char* filename, std::int32_t x, std::int32_t y) {
    if (!filename) return;
    auto window = GetActiveWindow();
    startup_window_00985d54 = window;
    if (!window) {
        auto* handle = static_cast<HWND*>(server_window_address_006e8544());
        if (handle) {
            window = *handle;
            startup_window_00985d54 = window;
        } else {
            window = startup_window_00985d54;
        }
        if (!window) return;
    }

    SetForegroundWindow(window);
    previous_window_proc = reinterpret_cast<WNDPROC>(SetWindowLongA(startup_window_00985d54,
        GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(startup_video_window_proc))));
    video_x = x;
    video_y = y;
    BinkSetSoundSystem(reinterpret_cast<void*>(BinkOpenDirectSound), 0);

    char path[MAX_PATH];
    std::strcpy(path, ::fileGetHomeDir());
    std::strcat(path, "\\");
    std::strcat(path, filename);
    video_movie = BinkOpen(path, 0);
    if (!video_movie && ::fileCdromPresent()) {
        std::strcpy(path, ::fileGetCdromHomeDir());
        std::strcat(path, "\\");
        std::strcat(path, filename);
        video_movie = BinkOpen(path, 0);
    }

    if (video_movie) {
        video_buffer = BinkBufferOpen(startup_window_00985d54,
            graphics::startup_video_word(video_movie, 0), graphics::startup_video_word(video_movie, 4), 0);
        if (!video_buffer) {
            // Keep the closed movie pointer, as in Server.
            BinkClose(video_movie);
        } else {
            BinkBufferSetOffset(video_buffer, video_x, video_y);
            MSG message;
            for (;;) {
                if (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
                    if (message.message == WM_QUIT) break;
                    TranslateMessage(&message);
                    DispatchMessageA(&message);
                    if (stop_video) break;
                } else if (!BinkWait(video_movie)) {
                    if (!draw_startup_video_frame(video_movie, video_buffer)) break;
                } else {
                    pace_startup_video(500);
                }
            }
            if (video_movie) {
                BinkClose(video_movie);
                video_movie = nullptr;
            }
            if (video_buffer) {
                BinkBufferClose(video_buffer);
                video_buffer = nullptr;
            }
        }
    }
    SetWindowLongA(startup_window_00985d54, GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(previous_window_proc)));
}

} // namespace nr2003::server
