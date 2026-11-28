#include "dxg_crt_stream.h"

#include <windows.h>

#include <climits>
#include <cstring>

namespace nr::graphics {

extern DxgCrtStream dxg_crt_static_streams_100b1960[20];
std::int32_t __cdecl dxg_crt_write_descriptor_10091a4a(std::int32_t, const void*, std::uint32_t);
std::int32_t __cdecl dxg_crt_seek_descriptor_10091972(std::int32_t, std::int32_t, int);
std::int32_t __cdecl dxg_crt_descriptor_is_device_10091c7e(std::int32_t);
bool dxg_crt_descriptor_is_append(std::int32_t);

extern const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70;
extern volatile LONG dxg_crt_locale_gate_100e18c4, dxg_crt_locale_users_100e18c8;
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
extern volatile UINT dxg_crt_locale_page_100c7f24;
extern volatile std::int32_t dxg_crt_character_width_100b207c;
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();

using FloatHook = void (__cdecl*)(); // The startup owner installs all six raw cells.
extern FloatHook volatile dxg_crt_float_format_100b1db4;
extern FloatHook volatile dxg_crt_float_crop_100b1db8;
extern FloatHook volatile dxg_crt_float_decimal_100b1dc0;

namespace {

static_assert(sizeof(int) == 4 && sizeof(void*) == 4 && sizeof(wchar_t) == 2);

constexpr int subtract32(int left, int right) {
    return static_cast<int>(static_cast<unsigned>(left) - static_cast<unsigned>(right));
}

constexpr std::uint32_t stream_read = 0x01, stream_write = 0x02, stream_unbuffered = 0x04;
constexpr std::uint32_t stream_eof = 0x10, stream_error = 0x20, stream_string = 0x40, stream_update = 0x80;
constexpr std::uint32_t stream_buffered = 0x108;

} // namespace

// 10089EC0. Stage the new first byte even if the previous buffer failed to write.
int __cdecl dxg_crt_flush_character_10089ec0(unsigned char value, DxgCrtStream* stream) {
    auto flags = stream->flags;
    if (!(flags & (stream_write | stream_update)) || (flags & stream_string)) {
        stream->flags = flags | stream_error;
        return -1;
    }
    const auto descriptor = stream->descriptor;
    if (flags & stream_read) {
        stream->remaining = 0;
        if (!(flags & stream_eof)) {
            stream->flags = flags | stream_error;
            return -1;
        }
        stream->current = stream->buffer;
        stream->flags = flags & ~stream_read;
    }

    flags = (stream->flags & ~stream_eof) | stream_write;
    stream->remaining = 0;
    stream->flags = flags;
    if (!(flags & (stream_buffered | stream_unbuffered))) {
        const bool standard_output = stream == &dxg_crt_static_streams_100b1960[1] ||
                                     stream == &dxg_crt_static_streams_100b1960[2];
        if (!standard_output || !dxg_crt_descriptor_is_device_10091c7e(descriptor))
            dxg_crt_allocate_stream_buffer_10091c3a(stream);
    }

    int expected;
    int written = 0;
    if (stream->flags & stream_buffered) {
        auto* buffer = stream->buffer;
        expected = static_cast<int>(reinterpret_cast<std::uintptr_t>(stream->current) -
                                    reinterpret_cast<std::uintptr_t>(buffer));
        stream->current = buffer + 1;
        stream->remaining = subtract32(stream->buffer_size, 1);
        if (expected > 0) written = dxg_crt_write_descriptor_10091a4a(descriptor, buffer, expected);
        else if (dxg_crt_descriptor_is_append(descriptor)) dxg_crt_seek_descriptor_10091972(descriptor, 0, FILE_END);
        *stream->buffer = value;
    } else {
        expected = 1;
        written = dxg_crt_write_descriptor_10091a4a(descriptor, &value, 1);
    }
    if (written == expected) return value;
    stream->flags = stream->flags | stream_error;
    return -1;
}

namespace {

// 10091D00. This writes DXG's EILSEQ, not the host CRT's errno.
int convert_wide_character(char* destination, wchar_t character) {
    if (!destination) return 0;
    if (dxg_crt_ctype_locale_100c7f14 == 0) {
        if (character <= 0xff) {
            *destination = static_cast<char>(character);
            return 1;
        }
    } else {
        BOOL used_default = FALSE;
        const int length = WideCharToMultiByte(dxg_crt_locale_page_100c7f24, WC_COMPOSITECHECK | WC_SEPCHARS,
            &character, 1, destination, dxg_crt_character_width_100b207c, nullptr, &used_default);
        if (length && !used_default) return length;
    }
    auto* thread = static_cast<std::uint8_t*>(dxg_crt_get_thread_data_1008c7ef());
    *reinterpret_cast<int*>(thread + 8) = 42;
    return -1;
}

// 10091CA7. Match the read side of the locale gate for each code unit.
int write_wide_character(char* destination, wchar_t character) {
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 != 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto result = convert_wide_character(destination, character);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return result;
}

class Output {
public:
    explicit Output(DxgCrtStream* stream) : stream_(stream) {}
    int count() const { return count_; }

    // 1008A719. Each successful byte advances the count, including a NUL byte.
    void byte(unsigned char value) {
        const auto remaining = subtract32(stream_->remaining, 1);
        stream_->remaining = remaining;
        if (remaining >= 0) {
            *stream_->current = value;
            stream_->current = stream_->current + 1;
        } else if (dxg_crt_flush_character_10089ec0(value, stream_) == -1) {
            count_ = -1;
            return;
        }
        count_ = subtract32(count_, -1);
    }

    // 1008A74E and 1008A77F. A new segment attempts its first byte even after a failed segment.
    void repeat(unsigned char value, int length) {
        for (; length > 0; --length) {
            byte(value);
            if (count_ == -1) break;
        }
    }

    void span(const char* text, int length) {
        for (; length > 0; --length) {
            byte(static_cast<unsigned char>(*text++));
            if (count_ == -1) break;
        }
    }

private:
    DxgCrtStream* stream_;
    int count_ = 0;
};

// 1008A7B7, 1008A7C4, 1008A7D4. Win32 uses one four-byte slot for
// promoted characters, integers and pointers, and two slots for I64 and doubles.
template<class T>
T load_unaligned(const void* address) {
    T result;
    std::memcpy(&result, address, sizeof result);
    return result;
}

template<class T>
T take_argument(std::va_list& arguments) {
    static_assert(sizeof(T) == 4 || sizeof(T) == 8);
    const auto value = load_unaligned<T>(arguments);
    arguments += sizeof(T);
    return value;
}

enum State : unsigned char { literal, percent, flag, width, dot, precision, size, conversion };

// 1009FEB0 packs this state table and the character classes in one array.
constexpr State transitions[][8]{
    {literal, literal, literal, literal, literal, literal, literal, literal},
    {percent, literal, literal, literal, literal, literal, literal, percent},
    {literal, dot, dot, dot, literal, literal, literal, literal},
    {literal, width, width, literal, precision, literal, literal, literal},
    {literal, flag, flag, width, precision, precision, literal, literal},
    {literal, width, width, width, precision, precision, literal, literal},
    {literal, flag, flag, literal, literal, literal, literal, literal},
    {literal, size, size, size, size, size, size, literal},
    {literal, conversion, conversion, conversion, conversion, conversion, conversion, literal},
};

constexpr unsigned character_class(unsigned char c) {
    if (c >= '1' && c <= '9') return 5;
    switch (c) {
    case '%': return 1;
    case '.': return 2;
    case '*': return 3;
    case '0': return 4;
    case ' ': case '#': case '+': case '-': return 6;
    case 'F': case 'I': case 'L': case 'N': case 'h': case 'l': case 'w': return 7;
    case 'B': case 'C': case 'E': case 'G': case 'S': case 'X': case 'Z':
    case 'c': case 'd': case 'e': case 'f': case 'g': case 'i': case 'n':
    case 'o': case 'p': case 's': case 'u': case 'x': return 8;
    default: return 0;
    }
}

constexpr unsigned plus = 1, space = 2, left = 4, zero_pad = 8, long_size = 0x10;
constexpr unsigned short_size = 0x20, signed_output = 0x40, alternate = 0x80;
constexpr unsigned negative = 0x100, wide_size = 0x800, integer64 = 0x8000;

struct Options {
    unsigned flags = 0;
    int width = 0;
    int precision = -1;
};

struct Text {
    const char* bytes = nullptr;
    int length = 0;
    int leading_zeroes = 0;
};

constexpr char null_narrow_1009ff1c[] = "(null)";
constexpr wchar_t null_wide_1009ff0c[] = L"(null)";
const char* volatile null_narrow_100b2088 = null_narrow_1009ff1c;
const wchar_t* volatile null_wide_100b208c = null_wide_1009ff0c;

constexpr std::size_t scratch_size = 512;

int append_digit(int value, unsigned digit) {
    return static_cast<int>(static_cast<unsigned>(value) * 10u + digit);
}

template<class T>
int string_length(const T* data, int limit) {
    auto remaining = limit == -1 ? static_cast<unsigned>(INT_MAX) : static_cast<unsigned>(limit);
    const auto* end = data;
    while (remaining && *end) {
        --remaining;
        ++end;
    }
    return static_cast<int>(end - data);
}

std::uint64_t integer_argument(std::va_list& arguments, unsigned flags) {
    if (flags & integer64) return take_argument<std::uint64_t>(arguments);
    const auto word = take_argument<std::uint32_t>(arguments);
    if (flags & short_size) {
        if (flags & signed_output) return static_cast<std::int16_t>(word);
        return static_cast<std::uint16_t>(word);
    }
    if (flags & signed_output) return static_cast<std::int32_t>(word);
    return word;
}

Text format_integer(char* end, unsigned char type, Options& options, std::va_list& arguments,
                    char (&prefix)[2], int& prefix_length) {
    auto& flags = options.flags;
    if (type == 'd' || type == 'i') flags |= signed_output;
    if (type == 'p') options.precision = 8;
    const unsigned radix = (type == 'x' || type == 'X' || type == 'p') ? 16 : type == 'o' ? 8 : 10;
    if (options.precision >= 0) flags &= ~zero_pad;
    const int minimum = options.precision < 0 ? 1 : options.precision;

    auto value = integer_argument(arguments, flags);
    if ((flags & signed_output) && (value >> 63)) {
        flags |= negative;
        value = 0u - value;
    }
    if (radix == 16 && (flags & alternate) && value) {
        prefix[0] = '0';
        prefix[1] = type == 'x' ? 'x' : 'X';
        prefix_length = 2;
    }

    // 10091D70 and 10086AB0 supply unsigned remainder and quotient.
    const char* digits = type == 'x' ? "0123456789abcdef" : "0123456789ABCDEF";
    auto* begin = end;
    while (value) {
        const auto quotient = value / radix;
        *--begin = digits[static_cast<unsigned>(value - quotient * radix)];
        value = quotient;
    }
    const auto length = static_cast<int>(end - begin);
    auto leading_zeroes = minimum > length ? minimum - length : 0;
    if (radix == 8 && (flags & alternate) && !leading_zeroes) ++leading_zeroes;
    return {begin, length, leading_zeroes};
}

Text format_float(char* buffer, unsigned char type, Options& options, std::va_list& arguments) {
    const int capitals = type == 'E' || type == 'G';
    if (capitals) type += 'a' - 'A';
    auto& precision = options.precision;
    if (precision < 0) precision = 6;
    else if (!precision && type == 'g') precision = 1;

    // Copy both words without loading through x87 before the native hook.
    double value;
    std::memcpy(&value, arguments, sizeof value);
    arguments += sizeof value;
    using FormatFloat = char* (__cdecl*)(const double*, char*, int, int, int);
    using CropZeros = char* (__cdecl*)(char*);
    using ForceDecimal = void (__cdecl*)(char*);
    reinterpret_cast<FormatFloat>(dxg_crt_float_format_100b1db4)(&value, buffer, type, precision, capitals);
    if (options.flags & alternate) {
        if (!precision) reinterpret_cast<ForceDecimal>(dxg_crt_float_decimal_100b1dc0)(buffer);
    } else if (type == 'g') {
        reinterpret_cast<CropZeros>(dxg_crt_float_crop_100b1db8)(buffer);
    }
    options.flags |= signed_output;
    if (*buffer == '-') {
        options.flags |= negative;
        ++buffer;
    }
    return {buffer, static_cast<int>(std::strlen(buffer))};
}

void write_field(Output& output, const Options& options, const Text& text, bool wide,
                 char (&prefix)[2], int prefix_length) {
    const auto flags = options.flags;
    if ((flags & signed_output) && (flags & (negative | plus | space))) {
        prefix[0] = flags & negative ? '-' : flags & plus ? '+' : ' ';
        prefix_length = 1;
    }
    const auto padding = subtract32(subtract32(options.width, prefix_length), text.leading_zeroes);
    const auto remaining = subtract32(padding, text.length);
    if (!(flags & (left | zero_pad))) output.repeat(' ', remaining);
    output.span(prefix, prefix_length);
    if ((flags & (left | zero_pad)) == zero_pad) output.repeat('0', remaining);
    if (wide && text.length > 0) {
        auto* units = reinterpret_cast<const wchar_t*>(text.bytes);
        for (int i = 0; i < text.length; ++i) {
            char bytes[4];
            const auto length = write_wide_character(bytes, units[i]);
            if (length <= 0) break;
            output.span(bytes, length);
        }
    } else if (text.leading_zeroes) {
        // The precision zeros and digits form one native text segment.
        output.repeat('0', text.leading_zeroes);
        if (output.count() != -1) output.span(text.bytes, text.length);
    } else {
        output.span(text.bytes, text.length);
    }
    if (flags & left) output.repeat(' ', remaining);
}

} // namespace

// 10089FD8. Decode the format, consume the native argument slots, and write each field.
int __cdecl dxg_crt_format_stream_10089fd8(DxgCrtStream* stream, const char* format, std::va_list arguments) {
    Output output(stream);
    State state = literal;
    Options options;
    Text text;
    char scratch[scratch_size];
    for (auto c = static_cast<unsigned char>(*format++); c && output.count() >= 0;
         c = static_cast<unsigned char>(*format++)) {
        state = transitions[character_class(c)][state];
        if (state == size && c == 'I') {
            if (format[0] == '6' && format[1] == '4') {
                options.flags |= integer64;
                format += 2;
                continue;
            }
            state = literal;
        }
        switch (state) {
        case literal:
            if (dxg_crt_character_classes_100b1e70[c] & 0x8000) {
                output.byte(c);
                c = static_cast<unsigned char>(*format++);
            }
            output.byte(c);
            break;
        case percent:
            options = {};
            break;
        case flag:
            switch (c) {
            case '+': options.flags |= plus; break;
            case ' ': options.flags |= space; break;
            case '-': options.flags |= left; break;
            case '0': options.flags |= zero_pad; break;
            case '#': options.flags |= alternate; break;
            }
            break;
        case width:
            if (c == '*') {
                options.width = take_argument<int>(arguments);
                if (options.width < 0) {
                    options.flags |= left;
                    options.width = subtract32(0, options.width);
                }
            } else {
                options.width = append_digit(options.width, c - '0');
            }
            break;
        case dot:
            options.precision = 0;
            break;
        case precision:
            if (c == '*') {
                options.precision = take_argument<int>(arguments);
                if (options.precision < 0) options.precision = -1;
            } else {
                options.precision = append_digit(options.precision, c - '0');
            }
            break;
        case size:
            if (c == 'h') options.flags |= short_size;
            else if (c == 'l') options.flags |= long_size;
            else if (c == 'w') options.flags |= wide_size;
            break;
        case conversion: {
            char prefix[2];
            int prefix_length = 0;
            bool wide = false;
            if ((c == 'C' || c == 'S') && !(options.flags & (long_size | short_size | wide_size)))
                options.flags |= wide_size;
            switch (c) {
            case 'c': case 'C': {
                const auto value = take_argument<std::uint32_t>(arguments);
                if (options.flags & (long_size | wide_size)) {
                    text = {scratch, write_wide_character(scratch, static_cast<wchar_t>(value))};
                    if (text.length < 0) continue;
                } else {
                    scratch[0] = static_cast<char>(value);
                    text = {scratch, 1};
                }
                break;
            }
            case 's': case 'S':
                if (options.flags & (long_size | wide_size)) {
                    auto* string = take_argument<const wchar_t*>(arguments);
                    if (!string) string = null_wide_100b208c;
                    wide = true;
                    text = {reinterpret_cast<const char*>(string), string_length(string, options.precision)};
                } else {
                    auto* string = take_argument<const char*>(arguments);
                    if (!string) string = null_narrow_100b2088;
                    text = {string, string_length(string, options.precision)};
                }
                break;
            case 'Z': { // Length (two bytes), capacity (two bytes), buffer (four bytes).
                const auto* record = take_argument<const std::uint8_t*>(arguments);
                const auto* data = record ? load_unaligned<const char*>(record + 4) : nullptr;
                if (data) {
                    const int length = load_unaligned<std::int16_t>(record);
                    wide = (options.flags & wide_size) != 0;
                    text = {data, wide ? static_cast<int>(static_cast<unsigned>(length) >> 1) : length};
                } else {
                    data = null_narrow_100b2088;
                    text = {data, static_cast<int>(std::strlen(data))};
                }
                break;
            }
            case 'n': {
                auto* destination = take_argument<void*>(arguments);
                const int count = output.count();
                if (options.flags & short_size) {
                    const auto word = static_cast<std::uint16_t>(count);
                    std::memcpy(destination, &word, sizeof word);
                } else {
                    std::memcpy(destination, &count, sizeof count);
                }
                continue;
            }
            case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'p':
                text = format_integer(scratch + sizeof scratch, c, options, arguments, prefix, prefix_length);
                break;
            case 'e': case 'E': case 'f': case 'g': case 'G':
                text = format_float(scratch, c, options, arguments);
                break;
            case 'B':
                // The table admits B. It consumes no argument and reuses the previous text.
                break;
            }
            write_field(output, options, text, wide, prefix, prefix_length);
            break;
        }
        }
    }
    return output.count();
}

} // namespace nr::graphics
