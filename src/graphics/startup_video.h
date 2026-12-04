#pragma once

#include "startup_window.h"

#include <Windows.h>
#include <cstddef>
#include <cstring>

// Opaque native handles. The recovered callers do not prove their full storage extent.
struct StartupBinkMovie;
struct StartupBinkBuffer;
extern "C" {
__declspec(dllimport) StartupBinkMovie* __stdcall BinkOpen(const char*, std::uint32_t);
__declspec(dllimport) void __stdcall BinkClose(StartupBinkMovie*);
__declspec(dllimport) std::int32_t __stdcall BinkWait(StartupBinkMovie*);
__declspec(dllimport) std::int32_t __stdcall BinkDoFrame(StartupBinkMovie*);
__declspec(dllimport) void __stdcall BinkNextFrame(StartupBinkMovie*);
__declspec(dllimport) std::int32_t __stdcall BinkPause(StartupBinkMovie*, std::int32_t);
__declspec(dllimport) std::int32_t __stdcall BinkCopyToBuffer(StartupBinkMovie*, void*, std::int32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
__declspec(dllimport) std::uint32_t __stdcall BinkGetRects(StartupBinkMovie*, std::uint32_t);
__declspec(dllimport) void* __stdcall BinkOpenDirectSound(std::uintptr_t);
__declspec(dllimport) std::int32_t __stdcall BinkSetSoundSystem(void*, std::uintptr_t);
__declspec(dllimport) StartupBinkBuffer* __stdcall BinkBufferOpen(HWND, std::uint32_t, std::uint32_t, std::uint32_t);
__declspec(dllimport) void __stdcall BinkBufferClose(StartupBinkBuffer*);
__declspec(dllimport) std::int32_t __stdcall BinkBufferLock(StartupBinkBuffer*);
__declspec(dllimport) std::int32_t __stdcall BinkBufferUnlock(StartupBinkBuffer*);
__declspec(dllimport) void __stdcall BinkBufferBlit(StartupBinkBuffer*, const void*, std::uint32_t);
__declspec(dllimport) std::int32_t __stdcall BinkBufferSetOffset(StartupBinkBuffer*, std::int32_t, std::int32_t);
__declspec(dllimport) void __stdcall BinkBufferCheckWinPos(StartupBinkBuffer*, std::int32_t*, std::int32_t*);
}

namespace nr2003::graphics {

extern std::int32_t startup_video_x_00986cdc;
extern std::int32_t startup_video_y_00986ce0;
extern StartupBinkMovie* startup_video_movie_00986ce8;
extern StartupBinkBuffer* startup_video_buffer_00986cec;
extern WNDPROC startup_video_previous_proc_00986cf0;
extern std::int32_t startup_video_stop_00986cf4;
extern std::int32_t startup_video_pending_00986cf8;
extern std::int32_t startup_video_compensation_00986cfc;
extern std::int32_t startup_video_frequency_ready_00986d00;
extern std::uint32_t startup_video_frequency_00748408[2];
extern std::uint16_t startup_video_home_separator_00748410;
extern std::uint16_t startup_video_cd_separator_00748412;

// Only the original callers prove these fields, not the complete native objects.
inline std::uint32_t startup_video_word(const void* object, std::size_t offset) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const char*>(object) + offset, sizeof(value));
    return value;
}

bool __cdecl draw_startup_video_frame_004e8120(StartupBinkMovie*, StartupBinkBuffer*);
std::int32_t __cdecl pace_startup_video_004e8190(std::int32_t);
LRESULT __stdcall startup_video_window_proc_004e8270(HWND, UINT, WPARAM, LPARAM);
void __cdecl paint_startup_video_004e8410(HWND);
bool __cdecl startup_cd_present_005cfe94();
const char* __cdecl startup_cd_home_005cfe8e();
void check_startup_video_pace();

}
