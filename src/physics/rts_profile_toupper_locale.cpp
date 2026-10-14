#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x1001780d, CRT toupper_lk.
std::int32_t __cdecl rts_toupper_lk(std::int32_t character) {
    const auto locale = rts_profile_locale_ids_10058c1c[2];
    if (locale == 0) {
        return character >= 'a' && character <= 'z' ? character - 32 : character;
    }
    if (character < 256) {
        const auto lower = rts_profile_multibyte_width_1002c83c > 1 ?
            rts_isctype(character, 2) : (rts_profile_character_pointer_1002c630[character] & 2);
        if (lower == 0) return character;
    }

    const auto high = static_cast<unsigned char>(static_cast<std::uint32_t>(character) >> 8);
    const bool leadByte = (rts_profile_character_pointer_1002c630[high] & 0x8000) != 0;
    char input[3];
    input[0] = static_cast<char>(leadByte ? high : character);
    input[1] = leadByte ? static_cast<char>(character) : '\0';
    input[2] = '\0';
    char output[3];
    const auto length = rts_profile_map_text_1001bd9e(locale, 0x200, input, leadByte ? 2 : 1,
                                                     output, 3, 0, 1);
    if (length == 0) return character;
    const auto first = static_cast<unsigned char>(output[0]);
    if (length == 1) return first;
    return first | (std::uint32_t(static_cast<unsigned char>(output[1])) << 8);
}

}
