#pragma once
#include <cstdint>

namespace nr2003::network {
extern volatile std::uint8_t rts_runtime_mmx_1004d294;
extern volatile std::uint8_t rts_runtime_sse_1004d295;
extern volatile std::uint8_t rts_runtime_sse2_1004ea40;
}

extern "C" std::uint8_t __cdecl mmxOk();
extern "C" std::uint8_t __cdecl sseOk();
extern "C" std::uint8_t __cdecl sse2Ok();
