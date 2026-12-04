#include "rts_native_float_startup.h"

namespace nr::physics {

// rts.dll 0x1001ec2c, 146 bytes (_abstract_cw). Only the original sixteen hardware bits affect the result.
std::uint32_t __cdecl rts_abstract_cw(std::uint32_t control) {
    std::uint32_t result = 0;
    if ((control & 1) != 0) result = 0x10;
    if ((control & 4) != 0) result |= 8;
    if ((control & 8) != 0) result |= 4;
    if ((control & 0x10) != 0) result |= 2;
    if ((control & 0x20) != 0) result |= 1;
    if ((control & 2) != 0) result |= 0x80000;
    switch (control & 0xc00) {
    case 0x400: result |= 0x100; break;
    case 0x800: result |= 0x200; break;
    case 0xc00: result |= 0x300; break;
    }
    if ((control & 0x300) == 0) result |= 0x20000;
    else if ((control & 0x300) == 0x200) result |= 0x10000;
    if ((control & 0x1000) != 0) result |= 0x40000;
    return result;
}

// rts.dll 0x1001ecbe, 137 bytes (_hw_cw). Reserved precision combinations retain their original zero field.
std::uint32_t __cdecl rts_hardware_cw(std::uint32_t control) {
    std::uint32_t result = (control & 0x10) != 0 ? 1 : 0;
    if ((control & 8) != 0) result |= 4;
    if ((control & 4) != 0) result |= 8;
    if ((control & 2) != 0) result |= 0x10;
    if ((control & 1) != 0) result |= 0x20;
    if ((control & 0x80000) != 0) result |= 2;
    switch (control & 0x300) {
    case 0x100: result |= 0x400; break;
    case 0x200: result |= 0x800; break;
    case 0x300: result |= 0xc00; break;
    }
    if ((control & 0x30000) == 0) result |= 0x300;
    else if ((control & 0x30000) == 0x10000) result |= 0x200;
    if ((control & 0x40000) != 0) result |= 0x1000;
    return result;
}

// rts.dll 0x1001ebb6, 53 bytes (_control87). The waiting control-word read and hardware write need x87 instructions.
std::uint32_t __cdecl rts_control87(std::uint32_t value, std::uint32_t mask) {
    std::uint16_t hardware;
    __asm fstcw hardware
    const auto current = rts_abstract_cw(hardware);
    const auto selected = (current & ~mask) | (value & mask);
    const auto updated = rts_hardware_cw(selected);
    __asm fldcw word ptr updated
    return selected;
}

// rts.dll 0x1001ebeb, 22 bytes (_controlfp). The original strips the denormal-mask update bit.
std::uint32_t __cdecl rts_controlfp(std::uint32_t value, std::uint32_t mask) {
    return rts_control87(value, mask & 0xfff7ffff);
}

}
