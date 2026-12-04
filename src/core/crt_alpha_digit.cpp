#include "crt_locale.h"

namespace nr2003::core {

// Main 006C4BFE..006C4C2B.
std::uint32_t __cdecl is_alpha_006c4bfe(std::int32_t character) {
    if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1)
        return classify_character_006cbb7b(character, 0x103);
    auto* table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2u;
    return *reinterpret_cast<const volatile std::uint16_t*>(address) & 0x103u;
}

// Main 006C4C7C..006C4CA3 reads only the low classification byte.
std::uint32_t __cdecl is_digit_006c4c7c(std::int32_t character) {
    if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1)
        return classify_character_006cbb7b(character, 4);
    auto* table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2u;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 4u;
}
}
