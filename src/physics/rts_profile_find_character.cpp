#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x10016c70 and shared return tail 0x10016c60, CRT strchr.
char* __cdecl rts_strchr(const char* text, std::int32_t character) {
    const auto target = static_cast<unsigned char>(character);
    const char* cursor = text;
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3) != 0) {
        const auto value = static_cast<unsigned char>(*cursor);
        if (value == target) return const_cast<char*>(cursor);
        ++cursor;
        if (value == 0) return nullptr;
    }

    const std::uint32_t repeated = std::uint32_t(target) * 0x01010101;
    for (;;) {
        // The original aligned DWORD load can read past the terminator.
        const auto word = *reinterpret_cast<const std::uint32_t*>(cursor);
        const auto difference = word ^ repeated;
        const auto matchMask = (~difference ^ (difference + 0x7efefeff)) & 0x81010100;
        if (matchMask == 0) {
            const auto sum = word + 0x7efefeff;
            const auto zeroMask = (~word ^ sum) & 0x81010100;
            if (zeroMask != 0 &&
                ((zeroMask & 0x01010100) != 0 || (sum & 0x80000000) == 0)) {
                return nullptr;
            }
        } else {
            const auto bytes = *reinterpret_cast<const std::uint32_t*>(cursor);
            for (unsigned index = 0; index < 4; ++index) {
                const auto value = static_cast<unsigned char>(bytes >> (index * 8));
                if (value == target) return const_cast<char*>(cursor + index);
                if (value == 0) return nullptr;
            }
        }
        cursor += 4;
    }
}

}
