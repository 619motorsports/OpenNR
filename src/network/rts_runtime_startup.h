#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::network {

struct RtsStartupFrame {
    volatile std::int32_t count;
    char* volatile arguments[64];
    volatile char tokens[128];
    volatile char command[1024];
};
NR_ASSERT_LAYOUT_32((sizeof(RtsStartupFrame) == 0x584), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsStartupFrame, arguments) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsStartupFrame, tokens) == 0x104), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsStartupFrame, command) == 0x184), "");

extern void* volatile rts_runtime_handle_1004ea44;
extern volatile std::uint8_t rts_runtime_mmx_1004d294;
extern volatile std::uint8_t rts_runtime_sse_1004d295;
extern volatile std::uint8_t rts_runtime_sse2_1004ea40;
extern char rts_runtime_cwd_fallback_1002bb3c[2];
extern char rts_runtime_error_prefix_1002bb40[4];
extern char rts_runtime_memory_prefix_1002bb44[4];
extern char rts_runtime_profile_prefix_1002bb48[4];
extern char rts_runtime_default_options_1002bb4c[12];
extern char rts_runtime_options_message_1002bb58[54];

// The original storage extents remain unproven.
extern char rts_runtime_command_1004ea48[];
extern char rts_runtime_executable_1004e238[];
extern char rts_runtime_directory_1004ce90[];
extern std::uint8_t rts_runtime_debug_memory_1004d298[];
extern std::uint8_t rts_runtime_program_profile_10046fe0[];

std::uint32_t __cdecl rts_runtime_detect_cpu_10013120();
void __cdecl rts_runtime_process_options_10013170(volatile std::int32_t*, char* volatile*);
std::int32_t __cdecl rts_runtime_remove_argument_10013300(std::int32_t, volatile std::int32_t*, char* volatile*);

// Genuine native dependencies. No host implementation supplies these boundaries.
std::uint32_t __cdecl rts_runtime_error_begin_10004cd0();
void __cdecl rts_runtime_error_end_10004cb0();
void __cdecl rts_runtime_set_error_device_10004cc0(std::uint32_t);
std::uint32_t __cdecl rts_runtime_file_begin_10005b60();
void __cdecl rts_runtime_file_end_10005dd0();
std::uint32_t __cdecl rts_runtime_memory_begin_1000c3c0(std::uint32_t);
void __cdecl rts_runtime_memory_end_1000c3f0();
void __cdecl rts_runtime_profile_end_100103f0();
std::uint32_t __fastcall rts_runtime_load_options_1000d930(std::uint8_t*, void*, const char*);
void __fastcall rts_runtime_release_options_1000df30(std::uint8_t*, void*);
void __cdecl rts_runtime_set_debug_memory_10014fe5(void*);
char* __cdecl rts_runtime_getcwd_10017f78(char*, std::uint32_t);
std::int32_t __cdecl rts_runtime_printf_10017bee(const char*, ...);

}
