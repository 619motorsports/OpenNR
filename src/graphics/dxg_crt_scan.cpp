#include "../platform/msvc_alias.h"
#include "dxg_crt_stream.h"

#include <windows.h>

#include <cstring>
#include <type_traits>

namespace nr::graphics {

extern volatile char dxg_crt_decimal_point_100b2080;
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
extern volatile UINT dxg_crt_locale_page_100c7f24;
extern volatile LONG dxg_crt_locale_gate_100e18c4;
extern volatile LONG dxg_crt_locale_users_100e18c8;
extern void (__cdecl* volatile dxg_crt_float_assign_100b1dbc)();
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t);
std::int32_t __cdecl dxg_crt_read_descriptor_10093475(std::int32_t, void*, std::uint32_t);
struct DxgCrtDescriptor;
extern DxgCrtDescriptor* volatile dxg_crt_descriptor_blocks_100e17c0[64];

volatile std::uint32_t dxg_crt_buffer_requests_100c7d54;

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

NR_ASSERT_LAYOUT_32((sizeof(wchar_t) == 2 && sizeof(void*) == 4), "");
static_assert(std::is_same_v<std::va_list, char*>);

constexpr int end_of_input = -1;
constexpr int no_character = -2;
constexpr int space_class = 8;
constexpr int digit_class = 4;
constexpr int hex_class = 0x80;
constexpr Word read_flag = 1, write_flag = 2, update_flag = 0x80;
constexpr Word eof_flag = 0x10, error_flag = 0x20, string_flag = 0x40;
constexpr Word small_buffer = 4, owned_buffer = 8, user_buffer = 0x100;
constexpr int full_buffer_size = 0x1000;
} // namespace

// 10091C3A. File input and output share the same allocation and two-byte fallback.
void __cdecl dxg_crt_allocate_stream_buffer_10091c3a(DxgCrtStream* stream) {
    dxg_crt_buffer_requests_100c7d54 = dxg_crt_buffer_requests_100c7d54 + 1;
    auto* buffer = static_cast<Byte*>(dxg_crt_allocate_10088075(full_buffer_size));
    stream->buffer = buffer;
    if (buffer) {
        stream->flags = stream->flags | owned_buffer;
        stream->buffer_size = full_buffer_size;
    } else {
        stream->flags = stream->flags | small_buffer;
        stream->buffer = reinterpret_cast<Byte*>(&stream->character_buffer);
        stream->buffer_size = 2;
    }
    stream->remaining = 0;
    stream->current = stream->buffer;
}

namespace {

// 100916DF. A string stream returns EOF without setting a flag or replacing its count.
int refill_100916df(DxgCrtStream* stream) {
    auto flags = stream->flags;
    if ((flags & (read_flag | write_flag | update_flag)) == 0 || (flags & string_flag) != 0)
        return end_of_input;
    if ((flags & write_flag) != 0) {
        stream->flags = flags | error_flag;
        return end_of_input;
    }

    flags |= read_flag;
    stream->flags = flags;
    if ((flags & (small_buffer | owned_buffer | user_buffer)) == 0)
        dxg_crt_allocate_stream_buffer_10091c3a(stream);
    else
        stream->current = stream->buffer;

    const auto count = dxg_crt_read_descriptor_10093475(stream->descriptor, stream->buffer, stream->buffer_size);
    stream->remaining = count;
    if (count == 0 || count == -1) {
        stream->flags = stream->flags | (count == 0 ? eof_flag : error_flag);
        stream->remaining = 0;
        return end_of_input;
    }

    flags = stream->flags;
    if ((flags & (write_flag | update_flag)) == 0) {
        const auto descriptor = stream->descriptor;
        // 100B2270 is the descriptor -1 record. Its flags byte is zero.
        if (descriptor != -1) {
            const auto* block = reinterpret_cast<const volatile Byte*>(dxg_crt_descriptor_blocks_100e17c0[descriptor >> 5]);
            if ((block[(descriptor & 31) * 0x24 + 4] & 0x82) == 0x82) stream->flags = flags | 0x2000;
        }
    }
    if (stream->buffer_size == 0x200 && (stream->flags & (owned_buffer | 0x400)) == owned_buffer)
        stream->buffer_size = full_buffer_size;
    auto* cursor = stream->current;
    stream->remaining = count - 1;
    const auto character = *cursor++;
    stream->current = cursor;
    return character;
}

// 100917BB. String streams rewind only when the existing byte matches.
void push_back_100917bb(int character, DxgCrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & read_flag) == 0 && ((flags & update_flag) == 0 || (flags & write_flag) != 0)) return;
    if (!stream->buffer) dxg_crt_allocate_stream_buffer_10091c3a(stream);
    if (stream->current == stream->buffer) {
        if (stream->remaining != 0) return;
        stream->current = stream->current + 1;
    }
    auto* cursor = stream->current - 1;
    stream->current = cursor;
    if ((stream->flags & string_flag) != 0) {
        if (*cursor != static_cast<Byte>(character)) {
            stream->current = cursor + 1;
            return;
        }
    } else {
        *cursor = static_cast<Byte>(character);
    }
    stream->remaining = static_cast<std::int32_t>(static_cast<Word>(stream->remaining) + 1);
    stream->flags = (stream->flags & ~eof_flag) | read_flag;
}

bool is_lead_byte(Byte character) {
    const auto* table = reinterpret_cast<const volatile Byte*>(dxg_crt_character_classes_100b1e70);
    return (table[character * 2 + 1] & 0x80) != 0;
}

// 100915EB. Failed lead-byte conversion can report its width without writing a word.
void convert_wide_100915eb(wchar_t& result, const char* encoded, Word length) {
    if (length == 0) return;
    const auto byte = static_cast<Byte>(encoded[0]);
    if (byte == 0 || dxg_crt_ctype_locale_100c7f14 == 0) {
        result = byte;
        return;
    }
    constexpr DWORD flags = MB_PRECOMPOSED | MB_ERR_INVALID_CHARS;
    if (!is_lead_byte(byte)) {
        if (MultiByteToWideChar(dxg_crt_locale_page_100c7f24, flags, encoded, 1, &result, 1)) return;
    } else {
        auto width = dxg_crt_character_width_100b207c;
        if (width <= 1 || static_cast<std::int32_t>(length) >= width) {
            if (width > 1) {
                if (MultiByteToWideChar(dxg_crt_locale_page_100c7f24, flags, encoded, width, &result, 1)) return;
                width = dxg_crt_character_width_100b207c;
            }
            if (static_cast<Word>(width) <= length && encoded[1] != 0) return;
        }
    }
    auto* data = static_cast<Byte*>(dxg_crt_get_thread_data_1008c7ef());
    *reinterpret_cast<int*>(data + 8) = 42; // 10091E58 writes only the CRT error cell.
}

// 1009158E. Acquire the locale lock only while a locale writer is pending.
void convert_wide_1009158e(wchar_t& result, const char* encoded, Word length) {
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 != 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    convert_wide_100915eb(result, encoded, length);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
}

struct ScanInput {
    DxgCrtStream* stream;
    Word consumed = 0;

    // 10089D6D. Count the attempt here and undo it on pushback, including EOF.
    int get() {
        ++consumed;
        const auto count = static_cast<std::int32_t>(static_cast<Word>(stream->remaining) - 1);
        stream->remaining = count;
        if (count < 0) return refill_100916df(stream);
        auto* cursor = stream->current;
        const auto character = *cursor++;
        stream->current = cursor;
        return character;
    }

    // 10089D87 never forwards EOF to 100917BB.
    void put_back(int character) {
        --consumed;
        if (character >= 0) push_back_100917bb(character, stream);
    }

    // 10089D9E.
    int skip_space() {
        int character;
        do { character = get(); } while (dxg_crt_has_class(character, space_class));
        return character;
    }
};

struct Conversion {
    Word width = 0;
    bool has_width = false;
    bool integer64 = false;
    Byte suppressed = 0;
    Byte word_length = 1;
    Byte wide_length = 0;

    bool wide(Byte type) const {
        return wide_length != 0 ? static_cast<std::int8_t>(wide_length) > 0 : type == 'S' || type == 'C';
    }
};

Conversion parse_modifiers(const Byte*& format) {
    Conversion field;
    for (;;) {
        const auto modifier = *++format;
        if (dxg_crt_has_class(modifier, digit_class)) {
            field.has_width = true;
            field.width = field.width * 10 + modifier - '0';
        } else if (modifier == '*') ++field.suppressed;
        else if (modifier == 'N' || modifier == 'F') continue;
        else if (modifier == 'I' && format[1] == '6' && format[2] == '4') {
            field.integer64 = true;
            format += 2;
        } else if (modifier == 'L') ++field.word_length;
        else if (modifier == 'l') { ++field.word_length; ++field.wide_length; }
        else if (modifier == 'h') { --field.word_length; --field.wide_length; }
        else if (modifier == 'w') ++field.wide_length;
        else return field;
    }
}

void* take_destination(std::va_list& arguments, Byte suppressed) {
    if (suppressed != 0) return nullptr;
    // All native destinations occupy one pointer slot. In particular, %% does not use a slot.
    void* destination;
    std::memcpy(&destination, arguments, sizeof(destination));
    arguments += sizeof(destination);
    return destination;
}

template<class Value>
void store(void* destination, Value value) {
    std::memcpy(destination, &value, sizeof(value));
}

// 1008956F. Pass the scanned spelling to the same mutable DXG float dispatch cell.
bool scan_float(ScanInput& input, int& character, const Conversion& field, void* destination) {
    char text[352];
    auto* output = text;
    auto width = field.width;
    Word digits = 0;
    if (character == '-') *output++ = '-';
    if (character == '+' || character == '-') {
        --width;
        character = input.get();
    }
    if (!field.has_width || static_cast<std::int32_t>(width) > 349) width = 349;
    const auto copy_digits = [&] {
        while (dxg_crt_has_class(character, digit_class) && width-- != 0) {
            ++digits;
            *output++ = static_cast<char>(character);
            character = input.get();
        }
    };
    copy_digits();
    if (static_cast<Byte>(character) == static_cast<Byte>(dxg_crt_decimal_point_100b2080) && width-- != 0) {
        character = input.get();
        *output++ = dxg_crt_decimal_point_100b2080;
        copy_digits();
    }
    if (digits != 0 && (character == 'e' || character == 'E') && width-- != 0) {
        *output++ = 'e';
        character = input.get();
        if (character == '-') *output++ = '-';
        if (character == '+' || character == '-') {
            if (width-- != 0) character = input.get();
            else width = 0;
        }
        copy_digits();
    }
    input.put_back(character);
    if (digits == 0) return false;
    if (field.suppressed == 0) {
        *output = '\0';
        using Assign = void* (__cdecl*)(int, void*, const char*);
        reinterpret_cast<Assign>(dxg_crt_float_assign_100b1dbc)(
            static_cast<std::int8_t>(field.word_length) - 1, destination, text);
    }
    return true;
}

// 10089881. A first ']' is literal, and a range includes both ends in either order.
bool build_set(const Byte*& format, Byte (&accepted)[32]) {
    const auto mark = [&](unsigned byte) { accepted[byte >> 3] |= static_cast<Byte>(1u << (byte & 7)); };
    Byte previous = 0;
    if (*format == ']') mark(previous = *format++);
    while (*format != ']') {
        // Unterminated sets are invalid. The native loop has no NUL bound.
        if (*format == 0) return false;
        const auto byte = *format++;
        if (byte == '-' && previous != 0 && *format != ']') {
            if (*format == 0) return false;
            const auto end = *format++;
            const unsigned first = previous <= end ? previous : end;
            const unsigned last = previous <= end ? end : previous;
            for (unsigned entry = first; entry <= last; ++entry) mark(entry);
            previous = 0;
        } else {
            mark(byte);
            previous = byte;
        }
    }
    return true;
}

// 1008974F and 1008986E. The sets at 100B1E68 and 100B1E60 are fixed bytes, not locale classes.
bool scan_text(ScanInput& input, int& character, const Byte*& format, Byte type,
               Conversion field, void* destination, wchar_t& wide_home) {
    const bool wide = field.wide(*format);
    Byte accepted[32];
    bool inverted = false;
    if (type == '{') {
        ++format;
        if (*format == '^') { inverted = true; ++format; }
        std::memset(accepted, 0, sizeof(accepted)); // 10090720.
        if (!build_set(format, accepted)) return false;
    } else if (type == 'c' && !field.has_width) {
        field.has_width = true;
        field.width = 1;
    }

    input.put_back(character);
    Word matched = 0;
    auto* output = static_cast<Byte*>(destination);
    while (!field.has_width || field.width-- != 0) {
        character = input.get();
        if (character == end_of_input ||
            (type == 's' && (character == ' ' || (character >= '\t' && character <= '\r'))) ||
            (type == '{' && (((accepted[character >> 3] >> (character & 7)) & 1) != 0) == inverted)) {
            input.put_back(character);
            break;
        }
        if (field.suppressed == 0) {
            if (wide) {
                char encoded[2]{static_cast<char>(character), '\0'};
                if (is_lead_byte(static_cast<Byte>(character))) encoded[1] = static_cast<char>(input.get());
                convert_wide_1009158e(wide_home, encoded, dxg_crt_character_width_100b207c);
                store(output, wide_home);
                output += sizeof(wide_home);
            } else {
                *output++ = static_cast<Byte>(character);
            }
        }
        ++matched;
    }
    if (matched == 0) return false;
    if (field.suppressed == 0 && type != 'c') {
        if (wide) store(output, wchar_t{});
        else *output = 0;
    }
    return true;
}

// 10089D36. Return the digit in the same biased representation as '0'..'9'.
int hex_digit_10089d36(int character) {
    return dxg_crt_has_class(character, digit_class) ? character : (character & ~0x20) - 7;
}

// 10089A59. Dispatch on accumulator width so ordinary integers need only 32-bit arithmetic.
template<class Accumulator>
bool scan_integer(ScanInput& input, int& character, Byte type, Conversion field, void* destination) {
    if (type == 'n') {
        if constexpr (sizeof(Accumulator) == 8) {
            if (field.suppressed == 0) store(destination, Accumulator{});
        } else if (field.suppressed == 0) {
            if (field.word_length == 0) store(destination, static_cast<std::uint16_t>(input.consumed));
            else store(destination, input.consumed);
        }
        return true;
    }

    if (type == 'p') field.word_length = 1;
    const bool inspect_prefix = type == 'i' || type == 'x';
    if (type == 'i') type = 'd';
    const bool negative = character == '-';
    bool sign_only = false;
    if (negative || character == '+') {
        --field.width;
        sign_only = field.has_width && field.width == 0;
        if (!sign_only) character = input.get();
    }

    Word digits = 0;
    if (inspect_prefix && character == '0') {
        character = input.get();
        if (character == 'x' || character == 'X') {
            character = input.get();
            type = 'x';
        } else {
            digits = 1;
            if (type == 'x') { input.put_back(character); character = '0'; }
            else type = 'o';
        }
    }

    const bool hexadecimal = type == 'x' || (sizeof(Accumulator) == 4 && type == 'p');
    Accumulator value = 0;
    if (!sign_only) {
        for (;;) {
            if (!dxg_crt_has_class(character, hexadecimal ? hex_class : digit_class) || (type == 'o' && character > '7')) {
                input.put_back(character);
                break;
            }
            if (hexadecimal) {
                // 100916C0 shifts the 64-bit accumulator by 4 (or by 3 for octal).
                value <<= 4;
                character = hex_digit_10089d36(character);
            } else if (type == 'o') value <<= 3;
            else value *= 10;
            value += static_cast<Accumulator>(character - '0');
            ++digits;
            if (field.has_width && --field.width == 0) break;
            character = input.get();
        }
    }
    if (digits == 0) return false;
    if (field.suppressed == 0) {
        if (negative) value = 0 - value;
        if constexpr (sizeof(Accumulator) == 8) store(destination, value);
        else if (field.word_length == 0) store(destination, static_cast<std::uint16_t>(value));
        else store(destination, value);
    }
    return true;
}
} // namespace

// 10089311..10089D36. One assignment count, one byte-sized conversion count, and one input count.
int __cdecl dxg_crt_scan_stream_10089311(DxgCrtStream* stream, const char* format_text, std::va_list arguments) {
    auto* format = reinterpret_cast<const Byte*>(format_text);
    ScanInput input{stream};
    Word assignments = 0;
    Byte conversions = 0;
    // An empty format never reads the stream. Do not inspect the original untouched stack home.
    int character = no_character;
    // Keep the last word when 1009158E does not write one. No prior word exists on the first failure.
    wchar_t wide_home = 0;
    const auto result = [&] {
        return character == end_of_input && assignments == 0 && conversions == 0 ? -1 : static_cast<int>(assignments);
    };

    while (*format != 0) {
        if (dxg_crt_has_class(*format, space_class)) {
            input.put_back(input.skip_space());
            do { ++format; } while (dxg_crt_has_class(*format, space_class));
        }
        if (*format != '%') {
            character = input.get();
            const auto literal = *format++;
            if (literal != character) { input.put_back(character); return result(); }
            if (literal == 0) return result();
            if (is_lead_byte(static_cast<Byte>(character))) {
                const auto trail = input.get();
                const auto literal_trail = *format++;
                if (literal_trail != trail) {
                    input.put_back(trail);
                    input.put_back(character);
                    return result();
                }
                if (literal_trail == 0) return result();
                --input.consumed; // A two-byte literal contributes one to %n.
            }
        } else {
            const auto field = parse_modifiers(format);
            const auto type = static_cast<Byte>(*format | 0x20);
            if (type != 'n') character = type == 'c' || type == '{' ? input.get() : input.skip_space();
            if (field.has_width && field.width == 0) {
                if (character != no_character) input.put_back(character);
                return result();
            }

            switch (type) {
            case 'e': case 'f': case 'g':
                if (!scan_float(input, character, field, take_destination(arguments, field.suppressed))) return result();
                break;
            case 'c': case 's': case '{':
                if (!scan_text(input, character, format, type, field, take_destination(arguments, field.suppressed), wide_home))
                    return result();
                break;
            case 'd': case 'i': case 'o': case 'u': case 'p': case 'x': case 'n': {
                auto* destination = take_destination(arguments, field.suppressed);
                const bool success = field.integer64
                    ? scan_integer<std::uint64_t>(input, character, type, field, destination)
                    : scan_integer<Word>(input, character, type, field, destination);
                if (!success) return result();
                break;
            }
            default:
                // %% and other unrecognized conversion bytes match as literals without using an argument.
                if (*format != character) { input.put_back(character); return result(); }
                if (*format == 0) return result();
                ++format;
                continue;
            }
            if (field.suppressed == 0 && type != 'n') ++assignments;
            ++conversions;
            ++format;
        }
        if (character == end_of_input && (*format != '%' || format[1] != 'n')) return result();
    }
    return result();
}

} // namespace nr::graphics
