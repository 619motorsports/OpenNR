#pragma once

#include "physics/rts_native_stdio.h"

namespace nr2003::network {

extern char rts_message_number_format_1002b610[5];
std::int32_t __cdecl rts_format_buffer_100166e0(char*, const char*, ...);
std::int32_t __cdecl rts_format_buffer_arguments_10016e7c(char*, const char*, const void*);
// Genuine RTS stream formatter; no host CRT adapter replaces it.
std::int32_t __cdecl rts_format_stream_10018459(nr::physics::RtsFile*, const char*, const void*);
std::int32_t __cdecl rts_flush_character_10018341(std::int32_t, nr::physics::RtsFile*);
std::uint32_t __cdecl rts_descriptor_terminal_1001cc9f(std::uint32_t);
std::int32_t __cdecl rts_seek_descriptor_1001aff2(std::uint32_t, std::int32_t, std::uint32_t);

}
