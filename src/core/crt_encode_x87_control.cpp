#include "crt_math_startup.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6A37..006D6ABF, 137 bytes. Encode the CRT control flags.
__declspec(noinline) std::uint32_t __cdecl crt_encode_x87_control_006d6a37(std::uint32_t input) {
    const auto value = input;
    std::uint32_t control = (value >> 4u) & 1u;
    if (value & 0x8u) control |= 0x4u;
    if (value & 0x4u) control |= 0x8u;
    if (value & 0x2u) control |= 0x10u;
    if (value & 0x1u) control |= 0x20u;
    if (value & 0x80000u) control |= 0x2u;
    control |= (value & 0x300u) << 2u;
    const auto precision = value & 0x30000u;
    if (precision == 0) control |= 0x300u;
    else if (precision == 0x10000u) control |= 0x200u;
    if (value & 0x40000u) control |= 0x1000u;
    return control;
}
#pragma optimize("", on)

}
