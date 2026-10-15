#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x10016a3f, 40 bytes. Keep the shared profile/scanner BYTE classification.
std::int32_t __cdecl rts_profile_isspace_10016a3f(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 8);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    return *reinterpret_cast<const volatile std::uint8_t*>(
        reinterpret_cast<const std::uint8_t*>(table) + character * 2) & 8;
}

// rts.dll 0x10019d1d, 55 bytes. Preserve the original BYTE table read.
std::uint32_t __cdecl rts_scan_hex_digit_10019d1d(std::uint32_t character) {
    std::uint32_t digit;
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1) {
        digit = rts_isctype(static_cast<std::int32_t>(character), 4);
    } else {
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        digit = *reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + static_cast<std::int32_t>(character) * 2) & 4;
    }
    return digit != 0 ? character : (character & 0xffffffdf) - 7;
}

// rts.dll 0x10019d54, 26 bytes.
std::uint32_t __cdecl rts_scan_get_10019d54(RtsFile* stream) {
    const auto count = static_cast<std::int32_t>(std::uint32_t(stream->count) - 1);
    stream->count = count;
    if (count < 0) return rts_filbuf_1001b0ca(stream);
    const auto cursor = stream->cursor;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    stream->cursor = cursor + 1;
    return character;
}

// rts.dll 0x10019d6e, 23 bytes.
void __cdecl rts_scan_unget_10019d6e(std::uint32_t character, RtsFile* stream) {
    if (character != UINT32_MAX) rts_ungetc_1001e9d8(character, stream);
}

// rts.dll 0x10019d85, 36 bytes.
std::uint32_t __cdecl rts_scan_skip_space_10019d85(std::uint32_t* consumed, RtsFile* stream) {
    std::uint32_t character;
    do {
        ++*reinterpret_cast<volatile std::uint32_t*>(consumed);
        character = rts_scan_get_10019d54(stream);
    } while (rts_profile_isspace_10016a3f(static_cast<std::int32_t>(character)) != 0);
    return character;
}

}
