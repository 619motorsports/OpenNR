#pragma once

#include "rts_custom_memory.h"
#include "rts_native_stdio.h"
#include "rts_initialized_loader.h"

namespace nr::physics {

extern char rts_start_directory_1003c608[];
extern char rts_peak_report_mode_1002b5de[2];
extern char rts_peak_report_name_1002b5e0[13];
extern char rts_peak_report_format_1002b5f0[26];

std::uint32_t __cdecl rts_profile_load_file_10011380(std::int32_t, void*, std::uint32_t);
RtsFile* __cdecl rts_open_stream_100172b5(const char*, const char*);
std::int32_t __cdecl rts_print_stream_10017033(RtsFile*, const char*, ...);
void __cdecl rts_restore_profile_defaults_10010ee0(std::int32_t);
void* __fastcall rts_profile_section_leftmost_10011fe0(void*);

// Genuine native providers. No filesystem or profile model replaces them.
std::int32_t __cdecl rts_change_directory_direct_10007bb0(const char*);
void __cdecl rts_directory_operation_10005290(std::int32_t*, std::uint32_t*);
std::uint32_t __cdecl rts_profile_open_read_10008340(void**, const char*);
std::uint32_t __cdecl rts_profile_close_file_10005bf0(void*);
void __cdecl rts_profile_command_line_10011410(std::int32_t);
std::uint32_t __cdecl rts_profile_file_size_100069f0(void*);
std::uint32_t __cdecl rts_profile_read_file_10006680(void*, void*, std::uint32_t);
RtsFile* __cdecl rts_open_stream_shared_10017284(const char*, const char*, std::int32_t);
std::int32_t __cdecl rts_stream_temporary_buffer_1001a87a(RtsFile*);
void __cdecl rts_stream_restore_buffer_1001a907(std::int32_t, RtsFile*);

}
