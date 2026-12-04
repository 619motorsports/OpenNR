#include "crt_locale.h"

namespace nr2003::core {

// Main 006C6C71..006C6D3D. The first mapped byte is the low byte.
std::int32_t __cdecl locale_upper_006c6c71(std::int32_t value) {
    if (!locale_identifier_00f9f3a8) return value >= 'a' && value <= 'z' ? value - 0x20 : value;

    const auto bits = static_cast<std::uint32_t>(value);
    if (value < 256) {
        const auto entry = reinterpret_cast<std::uintptr_t>(ctype_table_0075d250) + bits * 2u;
        const auto lower = multibyte_width_0075d45c > 1
            ? classify_character_006cbb7b(value, 2)
            : (*reinterpret_cast<const std::uint8_t*>(entry) & 2u);
        if (!lower) return value;
    }

    const auto high = (bits >> 8) & 0xffu;
    const bool lead = (ctype_table_0075d250[high] & 0x8000u) != 0;
    const char input[]{static_cast<char>(lead ? high : bits),
                       lead ? static_cast<char>(bits) : '\0', '\0'};
    std::uint8_t output[3];
    const auto count = locale_map_006d02c4(locale_identifier_00f9f3a8, LCMAP_UPPERCASE,
        input, lead ? 2 : 1, output, sizeof(output), 0, 1);
    if (!count) return value;
    return count == 1 ? output[0] : output[0] | (output[1] << 8);
}

}
