#include "vorbisfile_native.h"

namespace vorbisfile_native {
namespace {
// _ftol takes ST0 and defines EAX/EDX; ECX is scratch.
// The checked IR ABI rule returns these registers, not a hidden buffer.
struct FtolRegisters { u32 low, scratch, high; };
extern "C" __declspec(dllimport) FtolRegisters __attribute__((regcall)) _ftol(Extended);
}

i64 __cdecl truncate_extended_10003300(Extended value) {
    const auto result = _ftol(value);
    return static_cast<i64>((static_cast<u64>(result.high) << 32) | result.low);
}

// Native ov_read uses FISTP32 with the caller's rounding mode.
i32 __cdecl round_pcm_word(Extended value) {
    return static_cast<i32>(__builtin_lrintl(value));
}
}
