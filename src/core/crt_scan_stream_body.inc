// Include in the target namespace after defining ScanRuntime and
// NR2003_CRT_SCAN_STREAM_ENTRY. Each edition owns its entry and mutable data.
#ifndef NR2003_CRT_SCAN_STREAM_ENTRY
#error Define NR2003_CRT_SCAN_STREAM_ENTRY before including the scanner body.
#endif

std::int32_t __cdecl NR2003_CRT_SCAN_STREAM_ENTRY(CrtStream* stream, const char* format_text,
                                                    void* const* arguments) {
    using Runtime = ScanRuntime;
    const auto* format = reinterpret_cast<const std::uint8_t*>(format_text);
    std::uint32_t consumed = 0, assignments = 0, character;
    std::uint8_t conversions = 0;
    // The original reads this untouched stack word for an empty format.
#ifdef _WIN32
    __asm {
        mov eax, character
        mov character, eax
    }
#else
    character = 0;
#endif
    const auto result = [&] {
        return assignments == 0 && conversions == 0 && character == UINT32_MAX
            ? -1 : static_cast<std::int32_t>(assignments);
    };
    const auto read = [&] { ++consumed; return Runtime::get(stream); };
    const auto unread = [&](std::uint32_t value) { --consumed; Runtime::unget(value, stream); };

    while (*format != 0) {
        if (Runtime::classify(*format, 8) != 0) {
            --consumed;
            const auto next = Runtime::skip_space(&consumed, stream);
            Runtime::unget(next, stream);
            do { ++format; } while (Runtime::is_space(format[0]) != 0);
        }
        if (*format != '%') {
            character = read();
            const auto literal = *format++;
            if (literal != character) { unread(character); return result(); }
            if (Runtime::is_lead(character & 0xffu)) {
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
                if (Runtime::classify(modifier, 4) != 0) {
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
            auto* const destination = suppression == 0 ? *arguments++ : nullptr;
            if (wide_length == 0) wide_length = *format == 'S' || *format == 'C' ? 1 : 0xff;
            auto type = std::uint32_t(*format | 0x20);
            if (type != 'n') {
                character = type == 'c' || type == '{' ? read() : Runtime::skip_space(&consumed, stream);
            }
            if (width_digits != 0 && width == 0) { unread(character); return result(); }

            if (type == 'e' || type == 'f' || type == 'g') {
                char text[352];
                auto* output = text;
                std::uint32_t digits = 0;
                if (character == '-') *output++ = '-';
                if (character == '+' || character == '-') { --width; character = read(); }
                if (width_digits == 0 || static_cast<std::int32_t>(width) > 349) width = 349;
                while (Runtime::classify(character, 4) != 0 && width-- != 0) {
                    ++digits;
                    *output++ = static_cast<char>(character);
                    character = read();
                }
                if (static_cast<std::uint8_t>(character) == static_cast<std::uint8_t>(Runtime::decimal()) && width-- != 0) {
                    character = read();
                    *output++ = Runtime::decimal();
                    while (Runtime::classify(character, 4) != 0 && width-- != 0) {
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
                    while (Runtime::classify(character, 4) != 0 && width-- != 0) {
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
                    Runtime::assign_float(static_cast<std::int8_t>(word_length) - 1, destination, text);
                }
            } else if (type == 'c' || type == 's' || type == '{') {
                std::uint8_t inversion = type == '{' ? 0 : 0xff;
                const std::uint8_t* set;
                if (type == 'c') {
                    if (width_digits == 0) { ++width; width_digits = 1; }
                    set = reinterpret_cast<const std::uint8_t*>(Runtime::character_set);
                } else if (type == 's') {
                    set = reinterpret_cast<const std::uint8_t*>(Runtime::space_set);
                } else {
                    set = format + 1;
                    if (*set == '^') { inversion = 0xff; ++set; ++format; }
                    else format = set;
                }
                std::uint8_t accepted[32];
                Runtime::fill(accepted, 0, sizeof(accepted));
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
                            if (Runtime::is_lead(character & 0xffu))
                                encoded[1] = static_cast<char>(read());
                            wchar_t converted;
                            Runtime::convert_wide(&converted, encoded);
                            std::memcpy(output, &converted, sizeof(converted));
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
                            if (Runtime::classify(character, hexadecimal ? 0x80 : 4) == 0 ||
                                (!hexadecimal && type == 'o' && static_cast<std::int32_t>(character) > '7')) {
                                unread(character);
                                break;
                            }
                            if (wide_integer != 0) {
                                if (hexadecimal) number64 = Runtime::shift_left(number64, 4);
                                else if (type == 'o') number64 = Runtime::shift_left(number64, 3);
                                else number64 = Runtime::multiply(number64, 10);
                            } else if (hexadecimal) number <<= 4;
                            else if (type == 'o') number <<= 3;
                            else number *= 10;
                            if (hexadecimal) character = Runtime::hex_digit(character);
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
                    if (wide_integer != 0) std::memcpy(destination, &number64, 8);
                    else if (word_length == 0) {
                        const auto narrowed = static_cast<std::uint16_t>(number);
                        std::memcpy(destination, &narrowed, 2);
                    } else std::memcpy(destination, &number, 4);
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

#undef NR2003_CRT_SCAN_STREAM_ENTRY
