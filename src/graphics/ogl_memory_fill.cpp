#include "ogl_text_wrappers.h"

namespace nr::graphics {

// rend_ogl.dll 1005FFC0..10060017, 88 bytes. Return the public destination word after all writes.
#pragma optimize("g",off)
__declspec(noinline) void* __cdecl zero_ogl_memory_1005ffc0(
    void* volatile destination_home, int volatile value_home, std::uint32_t volatile count_home) {
    using U = std::uint32_t;
    U remaining = count_home;
    U cursor = reinterpret_cast<U>(destination_home);
    if (remaining != 0) {
        const U byte = *reinterpret_cast<const volatile std::uint8_t*>(&value_home);
        if (remaining >= 4) {
            U leading = (0u - cursor) & 3u;
            remaining -= leading;
            while (leading != 0) {
                *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(byte);
                ++cursor;
                --leading;
            }
            const U pair = (byte << 8) + byte;
            const U pattern = (pair << 16) + pair;
            U words = remaining >> 2;
            remaining &= 3u;
            while (words != 0) {
                *reinterpret_cast<volatile U*>(cursor) = pattern;
                cursor += 4;
                --words;
            }
        }
        while (remaining != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(byte);
            ++cursor;
            --remaining;
        }
    }
    return destination_home;
}
#pragma optimize("",on)

}
