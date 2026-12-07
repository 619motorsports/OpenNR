#pragma once
#include "../platform/msvc_alias.h"

#include "rts_profile_locale.h"
#include "rts_profile_heap_startup.h"

namespace nr::physics {

using RtsExitFunction = void (__cdecl*)(std::int32_t);
using RtsTermFunction = void (__cdecl*)();
struct RtsRuntimeMessage {
    std::int32_t number;
    const char* text;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsRuntimeMessage) == 8), "");

extern std::int32_t rts_error_mode_10058b54;
extern std::int32_t rts_application_type_10058b58;
extern std::uint8_t rts_callable_exit_10058b94;
extern std::int32_t rts_exit_in_progress_10058b98;
extern std::int32_t rts_process_exit_10058b9c;
extern RtsTermFunction rts_error_banner_callback_10058d48;
extern RtsTermFunction* rts_onexit_end_1005a38c;
extern RtsTermFunction* rts_onexit_begin_1005a390;
extern RtsExitFunction rts_error_exit_1002c600;
extern RtsRuntimeMessage rts_runtime_messages_1002ce90[18];
extern RtsTermFunction rts_preterm_1002b0f4[3];
extern RtsTermFunction rts_term_1002b100[1];
extern FARPROC rts_message_box_10058dc8;
extern FARPROC rts_active_window_10058dcc;
extern FARPROC rts_last_active_popup_10058dd0;
extern const char rts_runtime_title_1002594c[37];
extern const char rts_runtime_separator_10025974[3];
extern const char rts_runtime_prefix_10025978[26];
extern const char rts_runtime_ellipsis_10025994[4];
extern const char rts_runtime_unknown_program_10025998[23];
extern const char rts_popup_api_name_10026060[19];
extern const char rts_active_api_name_10026074[16];
extern const char rts_message_api_name_10026084[12];
extern const char rts_user_library_10026090[11];

std::uint32_t __cdecl rts_strlen(const char*);
char* __cdecl rts_strcpy(char*, const char*);
char* __cdecl rts_strcat(char*, const char*);
char* __cdecl rts_strncpy(char*, const char*, std::uint32_t);
void __cdecl rts_NMSG_WRITE(std::int32_t);
void rts_write_message(std::int32_t&);
void __cdecl rts_FF_MSGBANNER();
std::int32_t __cdecl rts_crtMessageBoxA(const char*, const char*, std::uint32_t);
void __cdecl rts_exit(std::int32_t);
void __cdecl rts_doexit(std::int32_t, std::int32_t, std::int32_t);
void __cdecl rts_lockexit();
void __cdecl rts_unlockexit();
void __cdecl rts_initterm(RtsTermFunction*, RtsTermFunction*);
// Actual pretermination callback; the native FILE graph remains unresolved.
std::int32_t __cdecl rts_flushall_1001a41c();
bool check_rts_native_pure_methods();

}
