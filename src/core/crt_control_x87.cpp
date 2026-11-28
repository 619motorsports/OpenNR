#include "crt_math_startup.h"

namespace nr2003::core {

// 006D692F. SierraUp 004976C3 uses the same CRT flag mapping and x87 update.
std::uint32_t __cdecl crt_control_x87_006d692f(std::uint32_t value, std::uint32_t mask) {
    std::uint16_t control;
    __asm { fstcw control }
    const auto flags = (crt_decode_x87_control_006d69a5(control) & ~mask) | (value & mask);
    control = static_cast<std::uint16_t>(crt_encode_x87_control_006d6a37(flags));
    __asm { fldcw control }
    return flags;
}

}

