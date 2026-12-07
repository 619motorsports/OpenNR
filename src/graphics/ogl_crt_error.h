#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_texture_runtime.h"
#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct OglRuntimeError { std::uint32_t code; const char* message; };
extern volatile OglRuntimeError ogl_error_messages_10072e38[18];
struct OglFloatDescriptor { volatile std::int32_t fields[6]; };
NR_ASSERT_LAYOUT_32((sizeof(OglFloatDescriptor) == 24 && offsetof(OglFloatDescriptor, fields) == 0), "");
extern OglFloatDescriptor ogl_double_descriptor_10072ec8;
extern std::int32_t ogl_error_mode_1017a9d4;
extern std::int32_t ogl_application_type_1017a9d8;
extern OglExitCallback ogl_error_hook_1017ab50;
extern void (__cdecl* ogl_error_exit_100727f0)(std::uint32_t);
extern std::uint8_t ogl_exit_returns_1017a9b8;
extern std::int32_t ogl_exit_in_progress_1017a9bc;
extern std::int32_t ogl_exit_complete_1017a9c0;
extern OglExitCallback ogl_preterminators_1006a310[2];
extern OglExitCallback ogl_terminators_1006a31c[1];
using OglMessageBox = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
using OglActiveWindow = HWND (WINAPI*)();
using OglActivePopup = HWND (WINAPI*)(HWND);
extern OglMessageBox ogl_message_box_1017ab68;
extern OglActiveWindow ogl_active_window_1017ab6c;
extern OglActivePopup ogl_active_popup_1017ab70;
extern const char ogl_runtime_title_1006792c[37];
extern const char ogl_error_separator_10067954[3];
extern const char ogl_error_prefix_10067958[26];
extern const char ogl_ellipsis_10067974[4];
extern const char ogl_unknown_program_10067978[23];
extern const char ogl_popup_name_100679bc[19];
extern const char ogl_window_name_100679d0[16];
extern const char ogl_message_box_name_100679e0[12];
extern const char ogl_user32_name_100679ec[11];

void __cdecl ogl_amsg_exit_1005a5ba(std::int32_t);
void __cdecl ogl_error_banner_1005f528();
void __cdecl ogl_write_runtime_error_1005f561(std::uint32_t);
int __cdecl ogl_runtime_message_box_100631ab(const char*, const char*, std::uint32_t);
void __cdecl ogl_quick_exit_10059969(std::uint32_t);
void __cdecl ogl_doexit_10059989(std::uint32_t, std::int32_t, std::int32_t);
void __cdecl ogl_call_initializers_10059a40(OglExitCallback*, OglExitCallback*);
std::int32_t __cdecl ogl_stdio_termination_10059b3e();
std::int32_t __cdecl ogl_flush_all_1005c575();
std::int32_t __cdecl ogl_close_all_1005c46a();
char* __cdecl ogl_strcpy_1005fed0(char*, const char*);
char* __cdecl ogl_strcat_1005fee0(char*, const char*);
std::uint32_t __cdecl ogl_strlen_1005d2d0(const char*);
char* __cdecl ogl_strncpy_10059c00(char*, const char*, std::uint32_t);
void check_ogl_crt_strings();

}
