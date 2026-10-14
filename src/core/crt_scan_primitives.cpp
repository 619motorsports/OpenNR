#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006C4CD1..006C4CF8.
std::uint32_t __cdecl is_space_006c4cd1(std::int32_t character) {
    if (multibyte_width_0075d45c > 1) return classify_character_006cbb7b(character, 8);
    return ctype_table_0075d250[character] & 8;
}

// NR2003.exe 006CBA70..006CBAA6.
std::uint32_t __cdecl crt_scan_hex_digit_006cba70(std::uint32_t character) {
    const auto digit = multibyte_width_0075d45c > 1
        ? classify_character_006cbb7b(static_cast<std::int32_t>(character), 4)
        : ctype_table_0075d250[static_cast<std::int32_t>(character)] & 4;
    return digit ? character : (character & 0xffffffdf) - 7;
}

// NR2003.exe 006CBAA7..006CBAC0.
std::uint32_t __cdecl crt_scan_get_006cbaa7(CrtStream* stream) {
    stream->remaining = static_cast<std::int32_t>(std::uint32_t(stream->remaining) - 1);
    if (stream->remaining < 0) return crt_refill_stream_006d43e0(stream);
    return *stream->current++;
}

// NR2003.exe 006CBAC1..006CBAD7.
void __cdecl crt_scan_unget_006cbac1(std::uint32_t character, CrtStream* stream) {
    if (character != UINT32_MAX) crt_unget_character_006cab87(character, stream);
}

// NR2003.exe 006CBAD8..006CBAFB.
std::uint32_t __cdecl crt_scan_skip_space_006cbad8(std::uint32_t* consumed, CrtStream* stream) {
    std::uint32_t character;
    do {
        ++*consumed;
        character = crt_scan_get_006cbaa7(stream);
    } while (is_space_006c4cd1(static_cast<std::int32_t>(character)) != 0);
    return character;
}

}
