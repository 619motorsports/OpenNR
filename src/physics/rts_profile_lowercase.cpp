#include "rts_profile_locale.h"
#include <intrin.h>

namespace nr::physics {
// RTS 100179D7: the original argument slot also holds the mapping input bytes.
std::int32_t __cdecl rts_profile_tolower_100179d7(std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    const U input = home[0];
    const auto signed_input = static_cast<std::int32_t>(input);
    if (locale == 0) {
        if (signed_input >= 'A' && signed_input <= 'Z')
            return signed_input + 32;
        return signed_input;
    }
    if (signed_input < 256) {
        const auto width = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        if (width > 1) {
            if (rts_isctype(signed_input, 1) == 0)
                return signed_input;
        } else {
            const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
            const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + input * 2u);
            if ((flags & 1u) == 0)
                return signed_input;
        }
    }
    const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
    const U high = (input >> 8u) & 0xffu;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + high * 2u + 1u);
    auto* const input_bytes = reinterpret_cast<volatile std::uint8_t*>(home);
    std::int32_t count;
    if ((flags & 0x80u) != 0) {
        input_bytes[2] = input_bytes[2] & 0u;
        input_bytes[0] = static_cast<std::uint8_t>(high);
        input_bytes[1] = static_cast<std::uint8_t>(input);
        count = 2;
    } else {
        input_bytes[1] = input_bytes[1] & 0u;
        input_bytes[0] = static_cast<std::uint8_t>(input);
        count = 1;
    }
    char output[4];
    const U current_locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    const auto mapped = rts_crtLCMapStringA(current_locale, 0x100u,
        reinterpret_cast<const char*>(const_cast<const U*>(home)), count, output, 3, 0, 1);
    if (mapped == 0)
        return signed_input;
    const auto* const output_bytes = reinterpret_cast<const volatile std::uint8_t*>(output);
    if (mapped == 1)
        return output_bytes[0];
    const U output_high = output_bytes[1];
    const U output_low = output_bytes[0];
    return static_cast<std::int32_t>((output_high << 8u) | output_low);
}
}
