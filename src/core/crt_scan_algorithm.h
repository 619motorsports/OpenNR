#pragma once

#include <cstdint>

namespace nr::crt_detail {

// These VC6 narrow scanners have the same control flow but use different CRT state.
// Image adapters supply stream operations, locale reads, and conversion callbacks.
// rts.dll 100192F8, SierraPt.dll 100515DA, rendserv.dll 1002B071.
template<class Image, class Stream>
std::int32_t scan_stream(Stream* stream, const char* format_text, void* const* arguments) {
    const auto* format = reinterpret_cast<const std::uint8_t*>(format_text);
    std::uint32_t consumed = 0, assignments = 0, character = 0;
    std::uint8_t conversions = 0;
    const auto result = [&] {
        return assignments == 0 && conversions == 0 && character == UINT32_MAX
            ? -1 : static_cast<std::int32_t>(assignments);
    };
    const auto read = [&] { ++consumed; return Image::get(stream); };
    const auto unread = [&](std::uint32_t byte) { --consumed; Image::unget(byte, stream); };
    const auto is_digit = [](std::uint32_t byte) { return Image::classify(byte, 4) != 0; };
    wchar_t wide_home = 0;

    while (*format != 0) {
        if (Image::classify(*format, 8) != 0) {
            --consumed;
            const auto next = Image::skip_space(&consumed, stream);
            Image::unget(next, stream);
            do { ++format; } while (Image::is_space(format[0]));
        }
        if (*format != '%') {
            character = read();
            const auto literal = *format++;
            if (literal != character) { unread(character); return result(); }
            if (Image::is_lead_byte(character)) {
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
                if (is_digit(modifier)) {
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
            void* destination = nullptr;
            if (suppression == 0) destination = *arguments++;
            if (wide_length == 0) wide_length = *format == 'S' || *format == 'C' ? 1 : 0xff;
            auto type = std::uint32_t(*format | 0x20);
            if (type != 'n') {
                character = type == 'c' || type == '{' ? read() : Image::skip_space(&consumed, stream);
            }
            if (width_digits != 0 && width == 0) { unread(character); return result(); }

            if (type == 'e' || type == 'f' || type == 'g') {
                char text[352];
                auto* output = text;
                std::uint32_t digits = 0;
                if (character == '-') *output++ = '-';
                if (character == '+' || character == '-') { --width; character = read(); }
                if (width_digits == 0 || static_cast<std::int32_t>(width) > 349) width = 349;
                while (is_digit(character) && width-- != 0) {
                    ++digits;
                    *output++ = static_cast<char>(character);
                    character = read();
                }
                if (static_cast<std::uint8_t>(character) == Image::decimal_point() && width-- != 0) {
                    character = read();
                    *output++ = Image::decimal_point();
                    while (is_digit(character) && width-- != 0) {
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
                    while (is_digit(character) && width-- != 0) {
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
                    Image::assign_float(static_cast<std::int8_t>(word_length) - 1, destination, text);
                }
            } else if (type == 'c' || type == 's' || type == '{') {
                std::uint8_t inversion = type == '{' ? 0 : 0xff;
                const std::uint8_t* set;
                if (type == 'c') {
                    if (width_digits == 0) { ++width; width_digits = 1; }
                    set = reinterpret_cast<const std::uint8_t*>(Image::character_set());
                } else if (type == 's') {
                    set = reinterpret_cast<const std::uint8_t*>(Image::space_set());
                } else {
                    set = format + 1;
                    if (*set == '^') { inversion = 0xff; ++set; ++format; }
                    else format = set;
                }
                std::uint8_t accepted[32];
                Image::clear_bitmap(accepted);
                std::uint8_t previous = 0;
                if (type == '{' && *set == ']') { accepted[11] = 0x20; previous = ']'; ++set; }
                // The original looks for a closing bracket even after a NUL.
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
                auto* output = static_cast<std::uint8_t*>(destination);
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
                            if (Image::is_lead_byte(character)) encoded[1] = static_cast<char>(read());
                            Image::to_wide(&wide_home, encoded);
                            // Failed conversions can leave the last word in this stack slot.
                            *reinterpret_cast<volatile wchar_t*>(output) =
                                *static_cast<const volatile wchar_t*>(&wide_home);
                            output += sizeof(wide_home);
                        }
                    }
                    ++matched;
                }
                if (matched == 0) return result();
                if (suppression == 0) {
                    ++assignments;
                    if (type != 'c') {
                        if (static_cast<std::int8_t>(wide_length) > 0)
                            *reinterpret_cast<volatile wchar_t*>(output) = 0;
                        else *output = 0;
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
                            if (Image::classify(character, hexadecimal ? 0x80 : 4) == 0 ||
                                (!hexadecimal && type == 'o' && static_cast<std::int32_t>(character) > '7')) {
                                unread(character);
                                break;
                            }
                            if (wide_integer != 0) {
                                if (hexadecimal) number64 = Image::shift_left(number64, 4);
                                else if (type == 'o') number64 = Image::shift_left(number64, 3);
                                else number64 = Image::multiply_by_ten(number64);
                            } else if (hexadecimal) number <<= 4;
                            else if (type == 'o') number <<= 3;
                            else number *= 10;
                            if (hexadecimal) character = Image::hex_digit(character);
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
                    } else if (word_length == 0) {
                        *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(number);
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

} // namespace nr::crt_detail
