#include "startup_video.h"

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
            reinterpret_cast<LONG>(startup_video_window_proc_004e8270)));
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
        reinterpret_cast<LONG>(startup_video_previous_proc_00986cf0));
}

}
