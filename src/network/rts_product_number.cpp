#include "rts_product_version.h"
#include "rts_message_format.h"
#include "rts_product_version_queries.h"
#include "physics/rts_deferred_loader.h"
#include "physics/rts_profile_native_error.h"
#include <Windows.h>
#include <intrin.h>
#include "rts_product_startup.h"

namespace nr2003::network {

// rts.dll 10016D2C, 139 bytes. Classification retains the actual unsigned source bytes.
std::int32_t __cdecl product_atol_10016d2c(const char* text) {
    using namespace nr::physics;
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(text);
    for (;;) {
        const auto width = rts_profile_multibyte_width_1002c83c;
        const auto character = *input;
        const auto space = width > 1 ? rts_isctype(character, 8)
            : *reinterpret_cast<const volatile std::uint8_t*>(
                reinterpret_cast<const char*>(rts_profile_character_pointer_1002c630) + character * 2) & 8;
        if (space == 0) break;
        ++input;
    }
    auto character = *input++;
    const auto sign = character;
    if (character == '-' || character == '+')
        character = *input++;
    std::uint32_t result = 0;
    for (;;) {
        const auto width = rts_profile_multibyte_width_1002c83c;
        const auto digit = width > 1 ? rts_isctype(character, 4)
            : *reinterpret_cast<const volatile std::uint8_t*>(
                reinterpret_cast<const char*>(rts_profile_character_pointer_1002c630) + character * 2) & 4;
        if (digit == 0) break;
        result = result * 10u + character - '0';
        character = *input++;
    }
    return static_cast<std::int32_t>(sign == '-' ? 0u - result : result);
}

// rts.dll 10016DB7, 11 bytes. The native adapter preserves the full return word.
std::int32_t __cdecl product_atoi_10016db7(const char* text) {
    return product_atol_10016d2c(text);
}

}
