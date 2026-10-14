#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x10019e2b, CRT isctype.
std::int32_t __cdecl rts_isctype(std::int32_t character, std::int32_t mask) {
    if (static_cast<std::uint32_t>(character) + 1 <= 256) {
        return rts_profile_character_pointer_1002c630[character] & mask;
    }

    const auto high = static_cast<unsigned char>(static_cast<std::uint32_t>(character) >> 8);
    const bool leadByte = (rts_profile_character_pointer_1002c630[high] & 0x8000) != 0;
    char input[3];
    input[0] = static_cast<char>(leadByte ? high : character);
    input[1] = leadByte ? static_cast<char>(character) : '\0';
    input[2] = '\0';
    std::uint16_t classification;
    if (rts_profile_string_type_1001ea46(1, input, leadByte ? 2 : 1, &classification, 0, 0, 1) == 0) {
        return 0;
    }
    return classification & mask;
}

}
