#include "crt_math_startup.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D69A5..006D6A36, 146 bytes. Decode the low control WORD.
__declspec(noinline) std::uint32_t __cdecl crt_decode_x87_control_006d69a5(std::uint32_t input) {
    const auto value = input;
    std::uint32_t flags = (value & 1u) << 4u;
    if (value & 0x4u) flags |= 0x8u;
    if (value & 0x8u) flags |= 0x4u;
    if (value & 0x10u) flags |= 0x2u;
    if (value & 0x20u) flags |= 0x1u;
    if (value & 0x2u) flags |= 0x80000u;
    flags |= (value & 0xC00u) >> 2u;
    const auto precision = value & 0x300u;
    if (precision == 0) flags |= 0x20000u;
    else if (precision == 0x200u) flags |= 0x10000u;
    if (value & 0x1000u) flags |= 0x40000u;
    return flags;
}
#pragma optimize("", on)

}
