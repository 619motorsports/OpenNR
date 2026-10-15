#include "ogl_fp_startup.h"

namespace nr::graphics {

// rend_ogl.dll 1005F6FF, 146 bytes.
std::uint32_t __cdecl decode_ogl_control_word_1005f6ff(std::uint32_t word) {
    std::uint32_t result = 0;
    if (word & 1) result |= 0x10;
    if (word & 4) result |= 8;
    if (word & 8) result |= 4;
    if (word & 0x10) result |= 2;
    if (word & 0x20) result |= 1;
    if (word & 2) result |= 0x80000;
    result |= (word & 0xc00) >> 2;
    if (!(word & 0x300)) result |= 0x20000;
    else if ((word & 0x300) == 0x200) result |= 0x10000;
    if (word & 0x1000) result |= 0x40000;
    return result;
}

// rend_ogl.dll 1005F791, 137 bytes.
std::uint32_t __cdecl encode_ogl_control_word_1005f791(std::uint32_t flags) {
    std::uint32_t result = 0;
    if (flags & 0x10) result |= 1;
    if (flags & 8) result |= 4;
    if (flags & 4) result |= 8;
    if (flags & 2) result |= 0x10;
    if (flags & 1) result |= 0x20;
    if (flags & 0x80000) result |= 2;
    result |= (flags & 0x300) << 2;
    if (!(flags & 0x30000)) result |= 0x300;
    else if ((flags & 0x30000) == 0x10000) result |= 0x200;
    if (flags & 0x40000) result |= 0x1000;
    return result;
}

}
