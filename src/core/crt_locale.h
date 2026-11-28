#pragma once

#include "crt_strings.h"

namespace nr2003::core {

extern std::uint16_t default_ctype_0075d258[257];
extern std::uint16_t* ctype_table_0075d250;
extern std::uint16_t* volatile game_view_wide_types_0075d254;
extern std::int32_t multibyte_width_0075d45c;
std::int32_t __cdecl lower_char_006c6254(std::int32_t);
std::int32_t __cdecl upper_char_006c6c02(std::int32_t);
std::int32_t __cdecl locale_upper_006c6c71(std::int32_t);
std::uint32_t __cdecl classify_character_006cbb7b(std::int32_t, std::uint32_t);
std::uint32_t __cdecl is_alpha_006c4bfe(std::int32_t);
std::uint32_t __cdecl is_digit_006c4c7c(std::int32_t);
std::int32_t __cdecl locale_text_length_006d04e8(const char*, std::int32_t);

// Original CRT mapping helpers retain their native API and exception paths.
std::int32_t __cdecl locale_map_006d02c4(std::uint32_t, std::uint32_t, const char*, std::int32_t,
    void*, std::int32_t, std::uint32_t, std::int32_t);
std::int32_t __cdecl locale_character_type_006d67bf(std::uint32_t, const char*, std::int32_t,
    std::uint16_t*, std::uint32_t, std::uint32_t, std::int32_t);
std::int32_t __cdecl map_game_view_wide_locale_006d5d98(std::uint32_t, std::uint32_t, const std::uint16_t*,
    std::int32_t, std::uint16_t*, std::int32_t, std::uint32_t);
std::int32_t __cdecl classify_game_view_wide_span_006d64b3(std::uint32_t, const std::uint16_t*,
    std::int32_t, std::uint16_t*, std::uint32_t, std::uint32_t);
void check_crt_locale_data();

}
