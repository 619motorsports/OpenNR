#pragma once

#include "physics/rts_native_stdio.h"

namespace nr2003::network {

extern char rts_message_number_format_1002b610[5];
std::int32_t __cdecl rts_format_buffer_100166e0(char*, const char*, ...);
// Genuine RTS callees. Neither provider is a host CRT adapter.
std::int32_t __cdecl rts_format_stream_10018459(nr::physics::RtsFile*, const char*, const void*);
std::int32_t __cdecl rts_flush_character_10018341(std::int32_t, nr::physics::RtsFile*);

}
