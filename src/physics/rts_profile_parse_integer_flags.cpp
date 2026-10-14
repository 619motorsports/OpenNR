#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x10021a48, CRT strtoxl.
std::int32_t __cdecl rts_strtoxl(const char* text, char** end, std::int32_t base, std::uint32_t flags) {
    constexpr std::uint32_t unsignedResult = 1;
    constexpr std::uint32_t negative = 2;
    constexpr std::uint32_t overflow = 4;
    constexpr std::uint32_t digits = 8;
    const auto classify = [](unsigned char value, std::int32_t mask) {
        if (rts_profile_multibyte_width_1002c83c > 1) return rts_isctype(value, mask);
        return std::int32_t(rts_profile_character_pointer_1002c630[value] & mask);
    };

    const char* cursor = text;
    auto value = static_cast<unsigned char>(*cursor);
    while (classify(value, 8) != 0) value = static_cast<unsigned char>(*++cursor);
    if (value == '-' || value == '+') {
        if (value == '-') flags |= negative;
        value = static_cast<unsigned char>(*++cursor);
    }
    if (base < 0 || base == 1 || base > 36) {
        if (end != nullptr) *end = const_cast<char*>(text);
        return 0;
    }
    if (base == 0) {
        base = value != '0' ? 10 : (cursor[1] == 'x' || cursor[1] == 'X' ? 16 : 8);
    }
    if (base == 16 && value == '0' && (cursor[1] == 'x' || cursor[1] == 'X')) {
        cursor += 2;
        value = static_cast<unsigned char>(*cursor);
    }

    const auto radix = static_cast<std::uint32_t>(base);
    const auto limit = 0xffffffffU / radix;
    const auto remainder = 0xffffffffU % radix;
    std::uint32_t result = 0;
    for (;;) {
        std::uint32_t digit;
        if (classify(value, 4) != 0) {
            digit = static_cast<std::uint32_t>(static_cast<signed char>(value) - '0');
        } else {
            if (classify(value, 0x103) == 0) break;
            digit = static_cast<std::uint32_t>(rts_toupper(static_cast<signed char>(value))) - 55;
        }
        if (digit >= radix) break;
        flags |= digits;
        if (result > limit || (result == limit && digit > remainder)) {
            flags |= overflow;
        } else {
            result = result * radix + digit;
        }
        value = static_cast<unsigned char>(*++cursor);
    }

    if ((flags & digits) == 0) {
        if (end != nullptr) cursor = text;
        result = 0;
    } else if ((flags & overflow) != 0 ||
               ((flags & unsignedResult) == 0 &&
                result > ((flags & negative) != 0 ? 0x80000000U : 0x7fffffffU))) {
        *rts_errno() = 34;
        result = (flags & unsignedResult) != 0 ? 0xffffffffU :
                 ((flags & negative) != 0 ? 0x80000000U : 0x7fffffffU);
    }
    if (end != nullptr) *end = const_cast<char*>(cursor);
    if ((flags & negative) != 0) result = 0U - result;
    return static_cast<std::int32_t>(result);
}

}
