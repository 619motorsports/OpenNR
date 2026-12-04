#include "crt_locale.h"

namespace nr2003::core {

// NR2003.exe 006CBB7B..006CBBEF, recovered _isctype.
std::uint32_t __cdecl classify_character_006cbb7b(std::int32_t character, std::uint32_t mask) {
    const auto bits = static_cast<std::uint32_t>(character);
    if (bits + 1 <= 0x100) return ctype_table_0075d250[character] & mask;
    const auto upper = static_cast<std::uint8_t>(bits >> 8);
    const auto* table_bytes = reinterpret_cast<const volatile std::uint8_t*>(ctype_table_0075d250);
    char input[3];
    std::int32_t count;
    if ((table_bytes[upper * 2 + 1] & 0x80) != 0) {
        input[0] = static_cast<char>(upper);
        input[1] = static_cast<char>(bits);
        input[2] = 0;
        count = 2;
    } else {
        input[0] = static_cast<char>(bits);
        input[1] = 0;
        count = 1;
    }
    // A second native type word overwrites the original mask argument's low word.
    std::uint16_t types[2] = {static_cast<std::uint16_t>(bits >> 16), static_cast<std::uint16_t>(mask)};
    if (!locale_character_type_006d67bf(1, input, count, types, 0, 0, 1)) return 0;
    return types[0] & ((mask & 0xffff0000u) | types[1]);
}

}
