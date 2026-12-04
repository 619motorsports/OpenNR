#pragma once

#include "crt_descriptor_startup.h"

namespace nr2003::core {

extern volatile std::uint32_t crt_default_stream_flags_00f9f568;
extern volatile std::uint32_t crt_default_file_mode_00f9f58c;
extern volatile std::uint32_t crt_file_creation_mask_00f9f1fc;
CrtStream* __cdecl crt_find_free_stream_006d3ce4();
CrtStream* __cdecl crt_open_stream_006c8b4d(const char*, const char*);
CrtStream* __cdecl crt_open_shared_stream_006c8b1c(const char*, const char*, std::uint32_t);
CrtStream* __cdecl crt_open_stream_locked_006d3b74(const char*, const char*, std::uint32_t, CrtStream*);
std::int32_t __cdecl crt_open_descriptor_006d7752(const char*, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __cdecl crt_change_descriptor_length_locked_006d90b4(std::int32_t, std::int32_t);
std::int32_t __cdecl crt_set_descriptor_mode_locked_006d9bed(std::int32_t, std::int32_t);
void check_crt_stream_native_open();

}
