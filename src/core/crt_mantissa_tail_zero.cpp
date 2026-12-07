#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6AF5..006D6B3D, 73 bytes. Keep both index-home reads before the pointer capture.
__declspec(noinline) std::uint32_t __cdecl crt_mantissa_tail_zero_006d6af5(
    const std::uint32_t* volatile value_home, std::int32_t volatile bit_home) {
    const auto quotient = bit_home / 32;
    const auto remainder = bit_home % 32;
    const auto base = nr::platform::ptr_to_u32(value_home);
    const auto shift = static_cast<std::uint32_t>(31 - remainder) & 31u;
    const auto mask = ~(0xFFFFFFFFu << shift);
    auto cursor = base + static_cast<std::uint32_t>(quotient) * 4u;
    if ((*reinterpret_cast<const volatile std::uint32_t*>(cursor) & mask) != 0) return 0;
    for (auto index = quotient + 1; index < 3; ++index) {
        cursor = base + static_cast<std::uint32_t>(index) * 4u;
        if (*reinterpret_cast<const volatile std::uint32_t*>(cursor) != 0) return 0;
    }
    return 1;
}
#pragma optimize("", on)

}
