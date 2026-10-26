#include "rts_profile.h"
#include <intrin.h>

namespace nr::physics {
// RTS 100108B0: the original name home becomes the live signed loop bound.
std::uint8_t __cdecl rts_valid_profile_name_100108b0(const char*) {
    auto* const homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto name = homes[0];
    if (name == 0)
        return 0;
    const auto first = *reinterpret_cast<const volatile std::uint8_t*>(name);
    if (first == 0)
        return 0;
    auto cursor = name;
    auto remaining = 0xffffffffu;
    do {
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        --remaining;
        if (character == 0)
            break;
    } while (remaining != 0);
    const auto length = 0xffffffffu - remaining - 1u;
    homes[0] = length;
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(first)) != 0)
        return 0;
    const auto last = *reinterpret_cast<const volatile std::uint8_t*>(name + length - 1u);
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(last)) != 0)
        return 0;
    if (static_cast<std::int32_t>(length) <= 0)
        return 1;
    std::uint32_t offset = 0;
    do {
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(name + offset);
        const auto signed_character = static_cast<std::int8_t>(character);
        if (rts_profile_ispunct_10016a67(signed_character) != 0 && character != '_')
            return 0;
        if (rts_profile_iscntrl_10016b19(signed_character) != 0)
            return 0;
        if (rts_profile_isprint_10016abd(signed_character) == 0)
            return 0;
        if (character == ';')
            return 0;
        const auto bound = homes[0];
        ++offset;
        if (static_cast<std::int32_t>(offset) >= static_cast<std::int32_t>(bound))
            return 1;
    } while (true);
}
}
