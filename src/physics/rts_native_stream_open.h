#pragma once

#include "rts_native_stdio.h"

namespace nr::physics {

// Genuine native views/providers; these declarations define no state or backend.
extern volatile std::uint32_t rts_stream_commit_mode_10058d5c;
std::int32_t __cdecl rts_sopen_1001fc3b(const char*, std::uint32_t, std::int32_t, std::uint32_t);
RtsFile* __cdecl rts_getstream_1001ad1a();
RtsFile* __cdecl rts_openfile_1001abaa(const char*, const char*, std::int32_t, RtsFile*);

}
