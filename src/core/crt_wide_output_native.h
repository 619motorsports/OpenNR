#pragma once

#include "crt_stream_state.h"

namespace nr2003::core {

std::uint16_t __cdecl crt_put_wide_006d73a1(std::uint32_t, CrtStream*);
std::uint32_t __cdecl crt_flush_wide_006d8f34(std::uint32_t, CrtStream*);
std::int32_t __cdecl crt_multibyte_character_006d6678(std::uint16_t*, const char*, std::uint32_t);
std::int32_t __cdecl crt_multibyte_character_native_006d66d5(std::uint16_t*, const char*, std::uint32_t);

}
