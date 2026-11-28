#pragma once

#include <cstdint>
#include <cstring>

namespace nr2003::core {

extern const std::uint8_t crt_format_lookup_006ffe10[89];

using NarrowFloatEntry = void (__cdecl*)();

struct NarrowFormatLocale {
    const std::uint16_t* const volatile* types;
    const char* const volatile* null_text;
    const wchar_t* const volatile* null_wide;
    std::int32_t (__cdecl* wide_character)(char*, std::uint16_t);
    const NarrowFloatEntry volatile* floats;
};

namespace narrow_format {

#pragma pack(push, 1)
template<class T> struct Unaligned { T value; };
#pragma pack(pop)

template<class T> T read(const void* address) {
    return static_cast<const volatile Unaligned<T>*>(address)->value;
}

template<class T, unsigned Advance = sizeof(T)> T next(const char*& arguments) {
    arguments += Advance;
    return read<T>(arguments - Advance);
}

enum FormatFlag : unsigned {
    plus = 1, space = 2, left = 4, zero = 8, long_value = 0x10, short_value = 0x20,
    signed_value = 0x40, alternate = 0x80, negative = 0x100, octal_zero = 0x200,
    wide_value = 0x800, integer64 = 0x8000,
};

// Main 006CC5C4 and Server 006CC0D4 use the same grammar and write order.
template<class Output>
std::int32_t print(Output& output, const char* format, const void* argument_words,
                   const NarrowFormatLocale& locale) {
    const auto* arguments = static_cast<const char*>(argument_words);
    unsigned state = 0, flags = 0;
    std::int32_t width = 0, precision = -1, count = 0;
    char scratch[512];
    for (auto c = read<std::uint8_t>(format++); c; c = read<std::uint8_t>(format++)) {
        if (count < 0) break;
        const auto category = c >= 0x20 && c <= 0x78 ? crt_format_lookup_006ffe10[c - 0x20] & 15u : 0u;
        state = crt_format_lookup_006ffe10[category * 8 + state] >> 4;
        switch (state) {
        case 0:
        literal:
            if ((*locale.types)[c] & 0x8000) {
                output.put(static_cast<std::int8_t>(c), count);
                c = read<std::uint8_t>(format++);
            }
            output.put(static_cast<std::int8_t>(c), count);
            continue;
        case 1: flags = 0; width = 0; precision = -1; continue;
        case 2:
            switch (c) {
            case ' ': flags |= space; break;
            case '#': flags |= alternate; break;
            case '+': flags |= plus; break;
            case '-': flags |= left; break;
            case '0': flags |= zero; break;
            }
            continue;
        case 3:
            if (c == '*') {
                width = next<std::int32_t>(arguments);
                if (width < 0) { flags |= left; width = static_cast<std::int32_t>(0u - width); }
            } else width = static_cast<std::int32_t>(std::uint32_t(width) * 10u + c - '0');
            continue;
        case 4: precision = 0; continue;
        case 5:
            if (c == '*') {
                precision = next<std::int32_t>(arguments);
                if (precision < 0) precision = -1;
            } else precision = static_cast<std::int32_t>(std::uint32_t(precision) * 10u + c - '0');
            continue;
        case 6:
            switch (c) {
            case 'h': flags |= short_value; break;
            case 'l': flags |= long_value; break;
            case 'w': flags |= wide_value; break;
            case 'I':
                if (read<char>(format) != '6' || read<char>(format + 1) != '4') { state = 0; goto literal; }
                format += 2;
                flags |= integer64;
                break;
            }
            continue;
        case 7: break;
        default: continue;
        }

        bool wide = false;
        const char* text = scratch;
        std::int32_t length = 0, prefix_length = 0;
        char prefix[2];
        unsigned base, letter = 0;
        switch (c) {
        case 'C': case 'S':
            if (!(flags & (wide_value | long_value | short_value))) flags |= wide_value;
            c += 'a' - 'A';
            [[fallthrough]];
        case 'c': case 's':
            wide = (flags & (wide_value | long_value)) != 0;
            if (c == 'c') {
                if (wide) {
                    length = locale.wide_character(scratch, next<std::uint16_t, 4>(arguments));
                    if (length < 0) continue;
                    wide = false;
                } else {
                    scratch[0] = static_cast<char>(next<std::uint32_t>(arguments));
                    length = 1;
                }
            } else {
                text = next<const char*>(arguments);
                if (!text) text = wide ? reinterpret_cast<const char*>(*locale.null_wide) : *locale.null_text;
                auto remaining = precision == -1 ? std::uint32_t(INT32_MAX) : std::uint32_t(precision);
                if (wide) {
                    while (remaining-- && read<std::uint16_t>(text + length * 2u)) ++length;
                } else {
                    while (remaining-- && read<char>(text + length)) ++length;
                }
            }
            break;
        case 'Z': {
            auto* string = next<const char*>(arguments);
            if (string) text = read<const char*>(string + 4);
            if (!string || !text) {
                text = *locale.null_text;
                while (read<char>(text + length)) ++length;
            } else {
                length = read<std::int16_t>(string);
                wide = (flags & wide_value) != 0;
                if (wide) length = static_cast<std::int32_t>(std::uint32_t(length) >> 1);
            }
            break;
        }
        case 'n': {
            auto* target = next<void*>(arguments);
            if (flags & short_value) static_cast<volatile Unaligned<std::uint16_t>*>(target)->value = static_cast<std::uint16_t>(count);
            else static_cast<volatile Unaligned<std::int32_t>*>(target)->value = count;
            continue;
        }
        case 'e': case 'f': case 'g': case 'E': case 'G': {
            flags |= signed_value;
            const int capitals = c == 'E' || c == 'G';
            if (capitals) c += 'a' - 'A';
            if (precision < 0) precision = 6;
            else if (precision == 0 && c == 'g') precision = 1;
            const auto bits = next<std::uint64_t>(arguments);
            double value;
            std::memcpy(&value, &bits, sizeof(value));
            using Convert = void (__cdecl*)(const double*, char*, std::int32_t, std::int32_t, std::int32_t);
            using Adjust = void (__cdecl*)(char*);
            reinterpret_cast<Convert>(locale.floats[0])(&value, scratch, c, precision, capitals);
            if ((flags & alternate) && precision == 0) reinterpret_cast<Adjust>(locale.floats[3])(scratch);
            if (c == 'g' && !(flags & alternate)) reinterpret_cast<Adjust>(locale.floats[1])(scratch);
            if (scratch[0] == '-') { flags |= negative; ++text; }
            while (read<char>(text + length)) ++length;
            break;
        }
        case 'd': case 'i': flags |= signed_value; [[fallthrough]];
        case 'u': base = 10; goto integer;
        case 'o': base = 8; if (flags & alternate) flags |= octal_zero; goto integer;
        case 'p': precision = 8; [[fallthrough]];
        case 'X': letter = 7; goto hexadecimal;
        case 'x': letter = 39;
        hexadecimal:
            base = 16;
            if (flags & alternate) { prefix[0] = '0'; prefix[1] = static_cast<char>(letter + 0x51); prefix_length = 2; }
        integer: {
            std::uint64_t value;
            if (flags & integer64) value = next<std::uint64_t>(arguments);
            else {
                const auto word = next<std::uint32_t>(arguments);
                if (flags & short_value) value = flags & signed_value ? static_cast<std::int64_t>(static_cast<std::int16_t>(word)) : word & 0xffffu;
                else value = flags & signed_value ? static_cast<std::int64_t>(static_cast<std::int32_t>(word)) : std::uint64_t(word);
            }
            if ((flags & signed_value) && static_cast<std::int64_t>(value) < 0) { value = 0ull - value; flags |= negative; }
            if (!(flags & integer64)) value &= 0xffffffffu;
            if (precision < 0) precision = 1;
            else flags &= ~zero;
            if (value == 0) prefix_length = 0;
            auto* end = scratch + sizeof(scratch);
            auto* begin = end;
            while (precision > 0 || value) {
                const auto digit = static_cast<unsigned>(value % base) + '0';
                value /= base;
                *--begin = static_cast<char>(digit + (digit > '9' ? letter : 0));
                --precision;
            }
            if ((flags & octal_zero) && (begin == end || *begin != '0')) *--begin = '0';
            text = begin;
            length = static_cast<std::int32_t>(end - begin);
            break;
        }
        default: break;
        }

        if (flags & signed_value) {
            const char sign = flags & negative ? '-' : flags & plus ? '+' : flags & space ? ' ' : '\0';
            if (sign) { prefix[0] = sign; prefix_length = 1; }
        }
        const auto padding = static_cast<std::int32_t>(std::uint32_t(width) - prefix_length - length);
        if (!(flags & (zero | left))) output.repeat(' ', padding, count);
        output.span(prefix, prefix_length, count);
        if ((flags & (zero | left)) == zero) output.repeat('0', padding, count);
        if (wide && length > 0) {
            for (; length > 0; --length, text += 2) {
                char bytes[4];
                const auto written = locale.wide_character(bytes, read<std::uint16_t>(text));
                if (written <= 0) break;
                output.span(bytes, written, count);
            }
        } else output.span(text, length, count);
        if (flags & left) output.repeat(' ', padding, count);
    }
    return count;
}

} // namespace narrow_format
} // namespace nr2003::core
