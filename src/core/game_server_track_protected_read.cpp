#include "game_server_track_initialize.h"

namespace nr2003::core {
// NR2003.exe 0040E980, 88 bytes. Signed short lengths retain the native byte-loop wrap.
__declspec(noinline) void* __stdcall read_protected_words_0040e980(void*, const void*, const void*, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* key = reinterpret_cast<const std::uint8_t*>(incoming[2]);
    auto* input = reinterpret_cast<const std::uint8_t*>(incoming[1]);
    auto count = incoming[3];
    auto* output = reinterpret_cast<std::uint8_t*>(incoming[0]);
    if (static_cast<std::int32_t>(count) >= 4) {
        auto words = count >> 2;
        count -= words * 4u;
        do {
            const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
            const auto bits = *reinterpret_cast<const volatile std::uint32_t*>(key);
            input += 4;
            *reinterpret_cast<volatile std::uint32_t*>(output) = value ^ bits;
            output += 4;
            key += 4;
        } while (--words != 0);
    }
    while (count != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
        const auto bits = *reinterpret_cast<const volatile std::uint8_t*>(key);
        *reinterpret_cast<volatile std::uint8_t*>(output) = value ^ bits;
        ++output;
        ++key;
        ++input;
        --count;
    }
    return output;
}
}
