#include "crt_wide_format_engine.h"
#include "crt_wide_output_native.h"
#include "crt_math_startup.h"
#include "crt_error_text.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006CF045..006CF771. The following 32 bytes are its private jump table.
std::int32_t __cdecl crt_format_wide_stream_006cf045(CrtStream* volatile stream, const std::uint16_t* volatile format, const void* volatile arguments) {
    std::uint32_t literal_word;
    // Native literal output pushes EBX after replacing only BX.
    __asm mov literal_word, ebx
    auto* first = format;
    format = first + 1;
    auto character = *reinterpret_cast<const volatile std::uint16_t*>(first);
    std::int32_t state = 0, length = 0, count = 0;
    std::int32_t precision, uppercase, suppress, prefix_length, width, wide, digit_offset;
    std::uint32_t flags;
    char scratch[1024];
    std::uint16_t prefix[2];
    std::uint32_t converted_character;
    const char* text;
    auto** cursor = const_cast<const void**>(&arguments);
    while (character != 0) {
        if (count < 0) return count;
        const auto category = character >= 0x20 && character <= 0x78 ? crt_format_lookup_006ffe10[character - 0x20] & 15 : 0;
        state = static_cast<std::int8_t>(crt_format_lookup_006ffe10[category * 8 + state]) >> 4;
        switch (state) {
        case 0:
literal:
            wide = 1;
            crt_output_wide_character_006cf792((literal_word & 0xffff0000u) | character, stream, &count);
            break;
        case 1:
            precision = -1;
            uppercase = suppress = prefix_length = width = wide = 0;
            flags = 0;
            break;
        case 2:
            switch (character) {
            case ' ': flags |= 2; break;
            case '#': flags |= 0x80; break;
            case '+': flags |= 1; break;
            case '-': flags |= 4; break;
            case '0': flags |= 8; break;
            }
            break;
        case 3:
            if (character == '*') {
                width = static_cast<std::int32_t>(crt_wide_format_argument32_006cf81c(cursor));
                if (width < 0) { flags |= 4; width = static_cast<std::int32_t>(0u - std::uint32_t(width)); }
            } else width = static_cast<std::int32_t>(std::uint32_t(width) * 10u + character - '0');
            break;
        case 4: precision = 0; break;
        case 5:
            if (character == '*') {
                precision = static_cast<std::int32_t>(crt_wide_format_argument32_006cf81c(cursor));
                if (precision < 0) precision = -1;
            } else precision = static_cast<std::int32_t>(std::uint32_t(precision) * 10u + character - '0');
            break;
        case 6:
            if (character == 'h') flags |= 0x20;
            else if (character == 'w') flags |= 0x800;
            else if (character == 'I') {
                if (*reinterpret_cast<const volatile std::uint16_t*>(format) != '6' ||
                    *reinterpret_cast<const volatile std::uint16_t*>(format + 1) != '4') {
                    state = 0;
                    goto literal;
                }
                format = format + 2;
                flags |= 0x8000;
            }
            break;
        case 7: {
            std::uint32_t base;
            switch (character) {
            case 'C':
                if ((flags & 0x830) == 0) flags |= 0x20;
                [[fallthrough]];
            case 'c': {
                wide = 1;
                converted_character = crt_wide_format_argument32_006cf81c(cursor);
                if ((flags & 0x20) == 0) *reinterpret_cast<std::uint16_t*>(scratch) = static_cast<std::uint16_t>(converted_character);
                else {
                    char small[2];
                    small[1] = 0;
                    small[0] = static_cast<char>(converted_character);
                    if (crt_multibyte_character_006d6678(reinterpret_cast<std::uint16_t*>(scratch), small, multibyte_width_0075d45c) < 0) suppress = 1;
                }
                length = 1;
                text = scratch;
                break;
            }
            case 'S':
                if ((flags & 0x830) == 0) flags |= 0x20;
                [[fallthrough]];
            case 's': {
                auto maximum = precision == -1 ? INT32_MAX : precision;
                text = reinterpret_cast<const char*>(crt_wide_format_argument32_006cf81c(cursor));
                if ((flags & 0x20) == 0) {
                    if (!text) text = reinterpret_cast<const char*>(crt_null_wide_0075d484);
                    wide = 1;
                    auto* next = reinterpret_cast<const std::uint16_t*>(text);
                    while (maximum != 0 && *reinterpret_cast<const volatile std::uint16_t*>(next) != 0) {
                        maximum = static_cast<std::int32_t>(std::uint32_t(maximum) - 1u);
                        ++next;
                    }
                    length = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(next) - reinterpret_cast<std::uintptr_t>(text)) >> 1;
                } else {
                    if (!text) text = crt_null_string_0075d480;
                    length = 0;
                    auto* next = reinterpret_cast<const std::uint8_t*>(text);
                    while (length < maximum) {
                        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(next);
                        if (byte == 0) break;
                        if ((reinterpret_cast<const volatile std::uint8_t*>(ctype_table_0075d250)[byte * 2 + 1] & 0x80) != 0) ++next;
                        ++next;
                        length = static_cast<std::int32_t>(std::uint32_t(length) + 1u);
                    }
                }
                break;
            }
            case 'Z': {
                auto* string = reinterpret_cast<const std::uint8_t*>(crt_wide_format_argument32_006cf81c(cursor));
                if (string) text = *reinterpret_cast<const char* const volatile*>(string + 4);
                if (!string || !text) {
                    text = crt_null_string_0075d480;
                    length = crt_strlen_006cbb00(text);
                } else {
                    length = *reinterpret_cast<const volatile std::int16_t*>(string);
                    if (flags & 0x800) { length = std::uint32_t(length) >> 1; wide = 1; }
                    else wide = 0;
                }
                break;
            }
            case 'n': {
                auto* target = reinterpret_cast<void*>(crt_wide_format_argument32_006cf81c(cursor));
                if (flags & 0x20) *reinterpret_cast<volatile std::uint16_t*>(target) = static_cast<std::uint16_t>(count);
                else *reinterpret_cast<volatile std::int32_t*>(target) = count;
                suppress = 1;
                break;
            }
            case 'E': case 'G': uppercase = 1; character += 0x20; [[fallthrough]];
            case 'e': case 'f': case 'g': {
                flags |= 0x40;
                text = scratch;
                if (precision < 0) precision = 6;
                else if (precision == 0 && character == 'g') precision = 1;
                arguments = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(arguments) + 8u);
                auto* words = reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(arguments) - 8u);
                union { double value; std::uint32_t words[2]; } number;
                number.words[0] = words[0];
                number.words[1] = words[1];
                reinterpret_cast<void (__cdecl*)(const double*, char*, std::int32_t, std::int32_t, std::int32_t)>(crt_float_entries_0075d468[0])(&number.value, scratch, static_cast<std::int8_t>(character), precision, uppercase);
                const auto alternate = flags & 0x80;
                if (alternate && precision == 0) reinterpret_cast<void (__cdecl*)(char*)>(crt_float_entries_0075d468[3])(scratch);
                if (character == 'g' && !alternate) reinterpret_cast<void (__cdecl*)(char*)>(crt_float_entries_0075d468[1])(scratch);
                if (scratch[0] == '-') { flags |= 0x100; text = scratch + 1; }
                length = crt_strlen_006cbb00(text);
                break;
            }
            case 'd': case 'i': flags |= 0x40; [[fallthrough]];
            case 'u': base = 10; goto integer;
            case 'o': base = 8; if (flags & 0x80) flags |= 0x200; goto integer;
            case 'p': precision = 8; [[fallthrough]];
            case 'X': digit_offset = 7; goto hexadecimal;
            case 'x': digit_offset = 39;
hexadecimal:
                base = 16;
                if (flags & 0x80) { prefix[0] = '0'; prefix[1] = static_cast<std::uint16_t>(digit_offset + 0x51); prefix_length = 2; }
integer: {
                std::uint64_t value;
                if (flags & 0x8000) value = crt_wide_format_argument64_006cf829(cursor);
                else {
                    const auto word = crt_wide_format_argument32_006cf81c(cursor);
                    if (flags & 0x20) value = flags & 0x40 ? static_cast<std::int64_t>(static_cast<std::int16_t>(word)) : word & 0xffff;
                    else value = flags & 0x40 ? static_cast<std::int64_t>(static_cast<std::int32_t>(word)) : std::uint64_t(word);
                }
                if ((flags & 0x40) && static_cast<std::int64_t>(value) < 0) { value = 0ull - value; flags |= 0x100; }
                if ((flags & 0x8000) == 0) value &= 0xffffffff;
                if (precision < 0) precision = 1;
                else flags &= ~8u;
                if (value == 0) prefix_length = 0;
                auto* next = scratch + 511;
                for (;;) {
                    const auto previous = precision;
                    precision = static_cast<std::int32_t>(std::uint32_t(precision) - 1u);
                    if (previous <= 0 && value == 0) break;
                    auto digit = static_cast<std::uint32_t>(crt_unsigned_remainder64_006c82d0(value, base)) + '0';
                    value = crt_unsigned_divide64_006c6980(value, base);
                    if (digit > '9') digit += digit_offset;
                    *next-- = static_cast<char>(digit);
                }
                length = static_cast<std::int32_t>((scratch + 511) - next);
                text = next + 1;
                if ((flags & 0x200) && (*reinterpret_cast<const volatile char*>(text) != '0' || length == 0)) {
                    *next = '0';
                    text = next;
                    length = static_cast<std::int32_t>(std::uint32_t(length) + 1u);
                }
                break;
            }
            }
            const auto layout_flags = flags;
            if (suppress == 0) {
                literal_word = flags;
                if (flags & 0x40) {
                    if (flags & 0x100) { prefix[0] = '-'; prefix_length = 1; }
                    else if (flags & 1) { prefix[0] = '+'; prefix_length = 1; }
                    else if (flags & 2) { prefix[0] = ' '; prefix_length = 1; }
                }
                const auto padding = static_cast<std::int32_t>(std::uint32_t(width) - std::uint32_t(prefix_length) - std::uint32_t(length));
                if ((flags & 12) == 0) crt_output_wide_repeated_006cf7b2(' ', padding, stream, &count);
                crt_output_wide_span_006cf7e3(prefix, prefix_length, stream, &count);
                if ((layout_flags & 8) && !(layout_flags & 4)) crt_output_wide_repeated_006cf7b2('0', padding, stream, &count);
                if (wide == 0 && length > 0) {
                    auto* next = text;
                    auto left = length;
                    do {
                        left = static_cast<std::int32_t>(std::uint32_t(left) - 1u);
                        literal_word = std::uint32_t(left);
                        const auto converted = crt_multibyte_character_006d6678(reinterpret_cast<std::uint16_t*>(&converted_character), next, multibyte_width_0075d45c);
                        if (converted < 1) break;
                        crt_output_wide_character_006cf792(converted_character, stream, &count);
                        next += converted;
                        literal_word = std::uint32_t(left) - 1u;
                    } while (left > 0);
                } else crt_output_wide_span_006cf7e3(reinterpret_cast<const std::uint16_t*>(text), length, stream, &count);
                if (flags & 4) crt_output_wide_repeated_006cf7b2(' ', padding, stream, &count);
            }
            break;
        }
        }
        auto* next = format;
        format = next + 1;
        character = *reinterpret_cast<const volatile std::uint16_t*>(next);
    }
    return count;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
