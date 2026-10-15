#include "rts_native_scan.h"

namespace nr::physics {
namespace {

std::uint32_t scan_width() {
    return *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
}

std::uint8_t scan_decimal() {
    return *reinterpret_cast<volatile std::uint8_t*>(&rts_decimal_point_1002c840);
}

std::uint32_t classify(std::uint32_t character, std::uint32_t mask) {
    if (static_cast<std::int32_t>(scan_width()) > 1)
        return rts_isctype(static_cast<std::int32_t>(character), mask);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    return *reinterpret_cast<const volatile std::uint8_t*>(
        reinterpret_cast<const std::uint8_t*>(table) + static_cast<std::int32_t>(character) * 2) & mask;
}

bool scan_lead_byte(std::uint32_t character) {
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    return (*reinterpret_cast<const volatile std::uint8_t*>(
        reinterpret_cast<const std::uint8_t*>(table) + (character & 0xff) * 2 + 1) & 0x80) != 0;
}

}

// rts.dll 0x100192f8, 2597 bytes. All native conversion branches remain separate.
std::int32_t __cdecl rts_input_100192f8(RtsFile* stream, const char* format_text, void* const* arguments) {
    const auto* format = reinterpret_cast<const std::uint8_t*>(format_text);
    std::uint32_t consumed = 0, assignments = 0, character;
    std::uint8_t conversions = 0;
    // The original reads this untouched stack word for an empty format.
    __asm {
        mov eax, character
        mov character, eax
    }
    const auto result = [&] {
        return assignments == 0 && conversions == 0 && character == UINT32_MAX
            ? -1 : static_cast<std::int32_t>(assignments);
    };
    const auto read = [&] { ++consumed; return rts_scan_get_10019d54(stream); };
    const auto unread = [&](std::uint32_t value) { --consumed; rts_scan_unget_10019d6e(value, stream); };

    while (*format != 0) {
        if (classify(*format, 8) != 0) {
            --consumed;
            const auto next = rts_scan_skip_space_10019d85(&consumed, stream);
            rts_scan_unget_10019d6e(next, stream);
            do { ++format; } while (rts_profile_isspace_10016a3f(format[0]) != 0);
        }
        if (*format != '%') {
            character = read();
            const auto literal = *format++;
            if (literal != character) { unread(character); return result(); }
            if (scan_lead_byte(character)) {
                const auto next = read();
                if (*format++ != next) {
                    unread(next);
                    unread(character);
                    return result();
                }
                --consumed;
            }
        } else {
            std::uint8_t suppression = 0, word_length = 1, wide_length = 0;
            std::uint32_t width = 0, width_digits = 0, wide_integer = 0;
            std::uint64_t number64 = 0;
            for (;;) {
                const auto modifier = *++format;
                if (classify(modifier, 4) != 0) {
                    ++width_digits;
                    width = width * 10 + modifier - '0';
                } else if (modifier == '*') ++suppression;
                else if (modifier == 'N' || modifier == 'F') {}
                else if (modifier == 'I' && format[1] == '6' && format[2] == '4') {
                    ++wide_integer;
                    number64 = 0;
                    format += 2;
                } else if (modifier == 'L') ++word_length;
                else if (modifier == 'l') { ++word_length; ++wide_length; }
                else if (modifier == 'h') { --word_length; --wide_length; }
                else if (modifier == 'w') ++wide_length;
                else break;
            }
            const auto* saved_arguments = arguments;
            void* destination;
            if (suppression == 0) destination = *arguments++;
            if (wide_length == 0) wide_length = *format == 'S' || *format == 'C' ? 1 : 0xff;
            auto type = std::uint32_t(*format | 0x20);
            if (type != 'n') {
                character = type == 'c' || type == '{' ? read() : rts_scan_skip_space_10019d85(&consumed, stream);
            }
            if (width_digits != 0 && width == 0) { unread(character); return result(); }

            if (type == 'e' || type == 'f' || type == 'g') {
                char text[352];
                auto* output = text;
                std::uint32_t digits = 0;
                if (character == '-') *output++ = '-';
                if (character == '+' || character == '-') { --width; character = read(); }
                if (width_digits == 0 || static_cast<std::int32_t>(width) > 349) width = 349;
                while (classify(character, 4) != 0 && width-- != 0) {
                    ++digits;
                    *output++ = static_cast<char>(character);
                    character = read();
                }
                if (static_cast<std::uint8_t>(character) == static_cast<std::uint8_t>(scan_decimal()) && width-- != 0) {
                    character = read();
                    *output++ = scan_decimal();
                    while (classify(character, 4) != 0 && width-- != 0) {
                        ++digits;
                        *output++ = static_cast<char>(character);
                        character = read();
                    }
                }
                if (digits != 0 && (character == 'e' || character == 'E') && width-- != 0) {
                    *output++ = 'e';
                    character = read();
                    if (character == '-') *output++ = '-';
                    if (character == '+' || character == '-') {
                        if (width-- != 0) character = read();
                        else width = 0;
                    }
                    while (classify(character, 4) != 0 && width-- != 0) {
                        ++digits;
                        *output++ = static_cast<char>(character);
                        character = read();
                    }
                }
                unread(character);
                if (digits == 0) return result();
                if (suppression == 0) {
                    ++assignments;
                    *output = 0;
                    rts_float_dispatch.assign(
                        static_cast<std::int8_t>(word_length) - 1, destination, text);
                }
            } else if (type == 'c' || type == 's' || type == '{') {
                std::uint8_t inversion = type == '{' ? 0 : 0xff;
                const std::uint8_t* set;
                if (type == 'c') {
                    if (width_digits == 0) { ++width; width_digits = 1; }
                    set = reinterpret_cast<const std::uint8_t*>(rts_scan_character_set_1002c620);
                } else if (type == 's') {
                    set = reinterpret_cast<const std::uint8_t*>(rts_scan_space_set_1002c618);
                } else {
                    set = format + 1;
                    if (*set == '^') { inversion = 0xff; ++set; ++format; }
                    else format = set;
                }
                std::uint8_t accepted[32];
                rts_profile_fill_bytes_1001e930(accepted, 0, sizeof(accepted));
                std::uint8_t previous = 0;
                if (type == '{' && *set == ']') { accepted[11] = 0x20; previous = ']'; ++set; }
                // The original scans through a missing closing bracket without a bounds check.
                while (*set != ']') {
                    const auto value = *set++;
                    if (value == '-' && previous != 0 && *set != ']') {
                        const auto next = *set++;
                        const auto first = previous <= next ? previous : next;
                        const auto last = previous <= next ? next : previous;
                        for (std::uint32_t entry = first; entry <= last; ++entry)
                            accepted[entry >> 3] |= static_cast<std::uint8_t>(1U << (entry & 7));
                        previous = 0;
                    } else {
                        previous = value;
                        accepted[value >> 3] |= static_cast<std::uint8_t>(1U << (value & 7));
                    }
                }
                if (*set == 0) return result();
                if (type == '{') format = set;
                unread(character);
                std::uint32_t matched = 0;
                auto* output = suppression == 0 ? static_cast<std::uint8_t*>(destination) : nullptr;
                while (width_digits == 0 || width-- != 0) {
                    character = read();
                    if (character == UINT32_MAX ||
                        ((accepted[character >> 3] ^ inversion) & (1U << (character & 7))) == 0) {
                        unread(character);
                        break;
                    }
                    if (suppression == 0) {
                        if (static_cast<std::int8_t>(wide_length) <= 0) *output++ = static_cast<std::uint8_t>(character);
                        else {
                            char encoded[2];
                            encoded[0] = static_cast<char>(character);
                            if (scan_lead_byte(character))
                                encoded[1] = static_cast<char>(read());
                            wchar_t converted;
                            rts_mbtowc_1001e808(&converted, encoded, scan_width());
                            *reinterpret_cast<volatile wchar_t*>(output) = converted;
                            output += sizeof(converted);
                        }
                    }
                    ++matched;
                }
                if (matched == 0) return result();
                if (suppression == 0) {
                    ++assignments;
                    if (type != 'c') {
                        *output = 0;
                        if (static_cast<std::int8_t>(wide_length) > 0) output[1] = 0;
                    }
                }
            } else if (type == 'd' || type == 'i' || type == 'o' || type == 'u' || type == 'x' || type == 'p' || type == 'n') {
                std::uint32_t number = 0, digits = 0;
                bool negative = false, stopped_after_sign = false;
                if (type == 'n') number = consumed;
                else {
                    if (type == 'p') word_length = 1;
                    const bool prefix = type == 'i' || type == 'x';
                    if (type == 'i') type = 'd';
                    negative = character == '-';
                    if (negative || character == '+') {
                        --width;
                        stopped_after_sign = width == 0 && width_digits != 0;
                        if (!stopped_after_sign) character = read();
                    }
                    if (prefix && character == '0') {
                        character = read();
                        if (static_cast<std::uint8_t>(character) == 'x' || static_cast<std::uint8_t>(character) == 'X') {
                            character = read();
                            type = 'x';
                        } else {
                            digits = 1;
                            if (type == 'x') { unread(character); character = '0'; }
                            else type = 'o';
                        }
                    }
                    if (!stopped_after_sign) {
                        for (;;) {
                            const bool hexadecimal = type == 'x' || (wide_integer == 0 && type == 'p');
                            if (classify(character, hexadecimal ? 0x80 : 4) == 0 ||
                                (!hexadecimal && type == 'o' && static_cast<std::int32_t>(character) > '7')) {
                                unread(character);
                                break;
                            }
                            if (wide_integer != 0) {
                                if (hexadecimal) number64 = rts_scan_shift_left(number64, 4);
                                else if (type == 'o') number64 = rts_scan_shift_left(number64, 3);
                                else number64 = rts_multiply64_1001a340(number64, 10);
                            } else if (hexadecimal) number <<= 4;
                            else if (type == 'o') number <<= 3;
                            else number *= 10;
                            if (hexadecimal) character = rts_scan_hex_digit_10019d1d(character);
                            ++digits;
                            if (wide_integer != 0) number64 += static_cast<std::int32_t>(character - '0');
                            else number += character - '0';
                            if (width_digits != 0 && --width == 0) break;
                            character = read();
                        }
                    }
                    if (negative) {
                        if (wide_integer != 0) number64 = 0 - number64;
                        else number = 0 - number;
                    }
                    if (digits == 0) return result();
                    if (suppression == 0) ++assignments;
                }
                if (suppression == 0) {
                    if (wide_integer != 0) {
                        auto* output = reinterpret_cast<volatile std::uint32_t*>(destination);
                        output[0] = static_cast<std::uint32_t>(number64);
                        output[1] = static_cast<std::uint32_t>(number64 >> 32);
                    }
                    else if (word_length == 0) {
                        const auto narrowed = static_cast<std::uint16_t>(number);
                        *reinterpret_cast<volatile std::uint16_t*>(destination) = narrowed;
                    } else *reinterpret_cast<volatile std::uint32_t*>(destination) = number;
                }
            } else {
                if (*format != character) { unread(character); return result(); }
                --conversions;
                if (suppression == 0) arguments = saved_arguments;
            }
            ++conversions;
            ++format;
        }
        if (character == UINT32_MAX && (*format != '%' || format[1] != 'n')) return result();
    }
    return result();
}

}


