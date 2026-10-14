#pragma once

#include "crt_stream_state.h"

namespace nr2003::core {

std::uint32_t __cdecl crt_write_stream_006c8b60(
    const void*, std::uint32_t, std::uint32_t, CrtStream*);
std::uint32_t __cdecl crt_write_stream_locked_006c8b8f(
    const void*, std::uint32_t, std::uint32_t, CrtStream*);

}
