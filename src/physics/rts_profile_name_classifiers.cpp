#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x10016a67, 40 bytes. The native fallback reads one BYTE without an input mask.
std::int32_t __cdecl rts_profile_ispunct_10016a67(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x10);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 0x10;
}

// rts.dll 0x10016abd, 46 bytes. Unlike the other two classifiers, this fallback reads a WORD.
std::int32_t __cdecl rts_profile_isprint_10016abd(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x157);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint16_t*>(address) & 0x157;
}

// rts.dll 0x10016b19, 40 bytes. Retain the signed width comparison and BYTE mask.
std::int32_t __cdecl rts_profile_iscntrl_10016b19(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x20);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 0x20;
}

}
