#pragma once

#include "rts_concrete_file.h"

namespace nr::physics {

std::int32_t __cdecl rts_tell_stream_1001730a(RtsFile*);
std::int32_t __cdecl rts_tell_stream_locked_1001732c(RtsFile*);
std::int32_t __cdecl rts_seek_stream_100175a4(RtsFile*, std::int32_t, std::uint32_t);
std::int32_t __cdecl rts_seek_stream_locked_100175d0(RtsFile*, std::int32_t, std::uint32_t);
std::uint32_t __cdecl rts_write_stream_1001765d(const void*, std::uint32_t, std::uint32_t, RtsFile*);
std::uint32_t __cdecl rts_write_stream_locked_1001768c(const void*, std::uint32_t, std::uint32_t, RtsFile*);

}
