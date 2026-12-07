#pragma once
#include "../platform/msvc_alias.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace nr2003::core {

struct ApplicationState {
    HWND window;
    HINSTANCE instance;
    char launch_path[0x108];
    char launch_arguments[0x104];
    std::uint8_t unknown_00f6eadc;
    std::uint8_t screensaver_was_active;
    std::uint8_t unknown_00f6eade[2];
    std::int32_t shell_launch;
};

NR_ASSERT_LAYOUT_32((sizeof(ApplicationState) == 0x21C), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, launch_path) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, launch_arguments) == 0x110), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, screensaver_was_active) == 0x215), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, shell_launch) == 0x218), "");

extern ApplicationState application_state_00f6e8c8;
extern std::int32_t show_mode_00755504;

HWND __cdecl main_window_005f50b0();
HINSTANCE __cdecl application_instance_005f50c0();
std::int32_t __cdecl show_mode_005f50d0();
bool __cdecl launch_requested_005f5110();
void __cdecl request_launch_005f5120(const char* path, const char* arguments, std::int32_t mode);
void __cdecl launch_process_005f5390();
void __cdecl disable_screensaver_005f5470();
void __cdecl restore_screensaver_005f54b0();
LRESULT CALLBACK window_procedure_005f54d0(HWND window, UINT message, WPARAM word, LPARAM parameter);
std::uint32_t __stdcall win_main_005f5180(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show);

std::int32_t __cdecl rts_begin_006c3938(char* command, HWND* window, bool argument_3);
void __cdecl rts_end_006c3932();
std::uint32_t __cdecl game_main_0043e5a0(std::int32_t count, char** arguments);

}

namespace nr2003::server {

struct ApplicationState {
    HWND window;
    HINSTANCE instance;
    char launch_path[0x105];
    std::uint8_t launch_path_padding[3];
    char launch_arguments[0x105];
    std::uint8_t screensaver_was_active;
    std::int32_t shell_launch;
};
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, launch_path) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, launch_arguments) == 0x110), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, screensaver_was_active) == 0x215), "");
NR_ASSERT_LAYOUT_32((offsetof(ApplicationState, shell_launch) == 0x218), "");
NR_ASSERT_LAYOUT_32((sizeof(ApplicationState) == 0x21c), "");

extern ApplicationState application_state_00f6d938;
extern std::int32_t show_mode_0075456c;

}
