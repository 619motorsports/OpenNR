#pragma once

#include "crt_locale.h"

namespace nr2003::core {

std::int32_t __cdecl crt_strtol_006c702b(const char*, char**, std::int32_t);
std::uint32_t __cdecl crt_strtoul_006c7247(const char*, char**, std::int32_t);
std::uint32_t __cdecl crt_parse_integer_006c7042(const char*, char**, std::int32_t, std::uint32_t);

}

namespace legacy_crt {

template<class HasType, class Upper, class SetRangeError>
std::uint32_t parse_integer(const char* input, char** end, std::int32_t base, std::uint32_t flags,
                            HasType has_type, Upper upper, SetRangeError set_range_error) {
    constexpr unsigned unsigned_result = 1, negative = 2, overflow = 4, any_digit = 8;
    const auto hex_prefix = [](std::uint8_t byte, const char* next) {
        return byte == '0' && (*next == 'x' || *next == 'X');
    };
    auto* next = input;
    auto byte = static_cast<std::uint8_t>(*next++);
    while (has_type(byte, 8)) byte = static_cast<std::uint8_t>(*next++);
    if (byte == '-') flags |= negative;
    if (byte == '-' || byte == '+') byte = static_cast<std::uint8_t>(*next++);

    if (base < 0 || base == 1 || base > 36) {
        if (end) *end = const_cast<char*>(input);
        return 0;
    }
    if (!base) base = byte != '0' ? 10 : hex_prefix(byte, next) ? 16 : 8;
    if (base == 16 && hex_prefix(byte, next)) {
        ++next;
        byte = static_cast<std::uint8_t>(*next++);
    }

    const auto radix = static_cast<std::uint32_t>(base);
    const auto limit = UINT32_MAX / radix;
    const auto last_digit = UINT32_MAX % radix;
    std::uint32_t value = 0;
    for (;;) {
        const auto character = static_cast<std::int8_t>(byte);
        std::uint32_t digit;
        if (has_type(byte, 4)) digit = character - '0';
        else if (has_type(byte, 0x103)) digit = upper(character) - 'A' + 10;
        else break;
        if (digit >= radix) break;
        flags |= any_digit;
        if (value > limit || (value == limit && digit > last_digit)) flags |= overflow;
        else value = value * radix + digit;
        byte = static_cast<std::uint8_t>(*next++);
    }

    auto* cursor = next - 1;
    if (!(flags & any_digit)) {
        cursor = input;
        value = 0;
    } else {
        const auto signed_limit = (flags & negative) ? 0x80000000u : 0x7fffffffu;
        if ((flags & overflow) || (!(flags & unsigned_result) && value > signed_limit)) {
            set_range_error();
            value = (flags & unsigned_result) ? UINT32_MAX : signed_limit;
        }
    }
    if (end) *end = const_cast<char*>(cursor);
    return (flags & negative) ? 0u - value : value;
}

}
