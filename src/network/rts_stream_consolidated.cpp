#include "../platform/msvc_alias.h"
#include "rts_stream_formatter.h"
#include "physics/rts_native_float_startup.h"
#include "physics/rts_profile_locale.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include "physics/rts_native_scan.h"

// === src/network/rts_stream_formatter.cpp ===
namespace nr2003::network {

// RTS 100254F4. Low nibbles classify bytes 20..78. High nibbles select parser states.
const std::int8_t rts_format_lookup_100254f4[89] = {
    0x06, 0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x00,
    0x10, 0x00, 0x03, 0x06, 0x00, 0x06, 0x02, 0x10,
    0x04, 0x45, 0x45, 0x45, 0x05, 0x05, 0x05, 0x05,
    0x05, 0x35, 0x30, 0x00, 0x50, 0x00, 0x00, 0x00,
    0x00, 0x20, 0x28, 0x38, 0x50, 0x58, 0x07, 0x08,
    0x00, 0x37, 0x30, 0x30, 0x57, 0x50, 0x07, 0x00,
    0x00, 0x20, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x60, 0x68, 0x60, 0x60, 0x60, 0x60, 0x00,
    0x00, 0x70, 0x70, 0x78, 0x78, 0x78, 0x78, 0x08,
    0x07, 0x08, 0x00, 0x00, 0x07, 0x00, 0x08, 0x08,
    0x08, 0x00, 0x00, 0x08, 0x00, 0x08, 0x00, 0x07,
    0x08,
};

namespace {
struct FormatterFrame {
    char buffer[512];
    std::uint32_t double_low;
    std::uint32_t double_high;
    std::uint32_t radix_low;
    std::uint32_t radix_high;
    char narrow[4];
    std::int32_t uppercase;
    std::int32_t state;
    std::int32_t hex_adjust;
    std::int32_t skip;
    std::int32_t wide;
    std::int32_t width;
    std::int32_t prefix_length;
    char unused[2];
    char prefix[2];
    std::int32_t total;
    std::int32_t precision;
    std::int32_t length;
    char* text;
    std::uint32_t flags;
};
NR_ASSERT_LAYOUT_32((sizeof(FormatterFrame) == 0x248), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatterFrame, double_low) == 0x200), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatterFrame, narrow) == 0x210), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatterFrame, prefix) == 0x232), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatterFrame, total) == 0x234), "");
NR_ASSERT_LAYOUT_32((offsetof(FormatterFrame, flags) == 0x244), "");

template<class T> T volatile& at(std::uintptr_t address) {
    return *reinterpret_cast<T volatile*>(address);
}
}

// rts.dll 10018459, 1825 bytes. The native buffer and adjacent float words share one local frame.
std::int32_t __cdecl rts_format_stream_10018459(
    nr::physics::RtsFile* stream, const char* format, const void* arguments) {
#ifndef _WIN32
    if (!format) return 0;
    char stack_buf[4096];
    std::string heap_buf;
    const char* text = stack_buf;
    int needed = 0;
    if (arguments) {
        va_list ap1;
        std::memcpy(&ap1, arguments, sizeof(ap1));
        va_list ap2;
        va_copy(ap2, ap1);
        needed = std::vsnprintf(stack_buf, sizeof(stack_buf), format, ap1);
        if (needed >= static_cast<int>(sizeof(stack_buf))) {
            heap_buf.resize(static_cast<std::size_t>(needed) + 1u);
            std::vsnprintf(heap_buf.data(), heap_buf.size(), format, ap2);
            text = heap_buf.data();
        }
        va_end(ap2);
    } else {
        needed = std::snprintf(stack_buf, sizeof(stack_buf), "%s", format);
        if (needed >= static_cast<int>(sizeof(stack_buf))) {
            heap_buf.assign(format);
            text = heap_buf.data();
            needed = static_cast<int>(heap_buf.size());
        }
    }
    if (needed < 0) return -1;
    std::int32_t total = 0;
    rts_formatter_text_10018c00(text, needed, stream, &total);
    return total;
#else
    FormatterFrame frame;
    auto& f = *reinterpret_cast<volatile FormatterFrame*>(&frame);
    auto& argument_cursor = *reinterpret_cast<const void* volatile*>(&arguments);
    auto& format_cursor = *reinterpret_cast<const char* volatile*>(&format);
    auto& low_flags = *reinterpret_cast<volatile std::uint8_t*>(&frame.flags);
    auto& high_flags = *(reinterpret_cast<volatile std::uint8_t*>(&frame.flags) + 1);
    auto& word_flags = *reinterpret_cast<volatile std::uint16_t*>(&frame.flags);
    auto* scratch = frame.buffer;
    auto* total = const_cast<std::int32_t*>(&f.total);
    auto* prefix = const_cast<char*>(f.prefix);
    auto* narrow = const_cast<char*>(f.narrow);
    auto* cursor = format_cursor;
    std::int8_t character = at<const std::int8_t>(reinterpret_cast<std::uintptr_t>(cursor));
    cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
    f.length = 0;
    f.total = 0;
    format_cursor = cursor;
    bool first_character = true;
    while (character != 0) {
        const auto cached_precision = f.precision;
        const auto previous_state = first_character ? 0 : f.state;
        first_character = false;
        if (f.total < 0) break;
        std::uint32_t category = 0;
        if (character >= 0x20 && character <= 0x78) {
            category = at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(rts_format_lookup_100254f4) +
                static_cast<std::uint32_t>(character - 0x20)) & 0xf;
        }
        const auto index = category * 8u + static_cast<std::uint32_t>(previous_state);
        const auto next_state = at<const std::int8_t>(reinterpret_cast<std::uintptr_t>(rts_format_lookup_100254f4) + index) >> 4;
        f.state = next_state;
        switch (static_cast<std::uint32_t>(next_state)) {
        case 1:
            at<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&frame.precision)) |= 0xffffffffu;
            f.uppercase = 0;
            f.skip = 0;
            f.width = 0;
            f.prefix_length = 0;
            f.flags = 0;
            f.wide = 0;
            break;
        case 2:
            if (character == ' ') f.flags |= 2;
            else if (character == '#') low_flags |= 0x80;
            else if (character == '+') f.flags |= 1;
            else if (character == '-') f.flags |= 4;
            else if (character == '0') f.flags |= 8;
            break;
        case 3:
            if (character == '*') {
                const auto width = static_cast<std::int32_t>(rts_formatter_argument_10018c38(&arguments));
                f.width = width;
                if (width < 0) {
                    f.flags |= 4;
                    f.width = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(width));
                }
            } else {
                f.width = static_cast<std::int32_t>(static_cast<std::uint32_t>(f.width) * 10u +
                    static_cast<std::uint32_t>(character) - 0x30u);
            }
            break;
        case 4:
            f.precision = 0;
            break;
        case 5:
            if (character == '*') {
                const auto precision = static_cast<std::int32_t>(rts_formatter_argument_10018c38(&arguments));
                f.precision = precision;
                if (precision < 0)
                    at<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&frame.precision)) |= 0xffffffffu;
            } else {
                f.precision = static_cast<std::int32_t>(static_cast<std::uint32_t>(cached_precision) * 10u +
                    static_cast<std::uint32_t>(character) - 0x30u);
            }
            break;
        case 6:
            if (character == 'h') f.flags |= 0x20;
            else if (character == 'l') f.flags |= 0x10;
            else if (character == 'w') high_flags |= 8;
            else if (character == 'I') {
                if (at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(cursor)) == '6' &&
                    at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(cursor) + 1u) == '4') {
                    cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 2u);
                    high_flags |= 0x80;
                    format_cursor = cursor;
                } else {
                    f.state = 0;
                    goto ordinary_character;
                }
            }
            break;
        case 0:
        ordinary_character: {
            auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&nr::physics::rts_profile_character_pointer_1002c630);
            f.wide = 0;
            if ((at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(table) +
                    static_cast<std::uint8_t>(character) * 2u + 1u) & 0x80) != 0) {
                rts_formatter_character_10018b9a(character,
                    *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
                character = at<const std::int8_t>(reinterpret_cast<std::uintptr_t>(cursor));
                cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
                format_cursor = cursor;
            }
            rts_formatter_character_10018b9a(character,
                *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
            break;
        }
        case 7: {
            switch (character) {
            case 'C':
                if ((word_flags & 0x830) == 0) high_flags |= 8;
                [[fallthrough]];
            case 'c':
                if ((word_flags & 0x810) != 0) {
                    const auto value = rts_formatter_argument_word_10018c55(&arguments);
                    const auto length = rts_formatter_wide_character_1001ccc8(scratch, value);
                    f.length = length;
                    if (length < 0) f.skip = 1;
                } else {
                    const auto value = rts_formatter_argument_10018c38(&arguments);
                    at<std::uint8_t>(reinterpret_cast<std::uintptr_t>(scratch)) = static_cast<std::uint8_t>(value);
                    f.length = 1;
                }
                f.text = scratch;
                goto emit_field;
            case 'S':
                if ((word_flags & 0x830) == 0) high_flags |= 8;
                [[fallthrough]];
            case 's': {
                auto limit = f.precision;
                if (limit == -1) limit = 0x7fffffff;
                auto address = rts_formatter_argument_10018c38(&arguments);
                f.text = reinterpret_cast<char*>(address);
                if ((word_flags & 0x810) != 0) {
                    if (address == 0) {
                        address = reinterpret_cast<std::uintptr_t>(rts_format_null_wide_pointer_1002c614);
                        f.text = reinterpret_cast<char*>(address);
                    }
                    f.wide = 1;
                    auto end = address;
                    while (true) {
                        const auto previous = limit;
                        limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(limit) - 1u);
                        if (previous == 0 || at<const std::uint16_t>(end) == 0) break;
                        end += 2u;
                    }
                    f.length = static_cast<std::int32_t>(end - address) >> 1;
                } else {
                    if (address == 0) {
                        address = reinterpret_cast<std::uintptr_t>(rts_format_null_text_pointer_1002c610);
                        f.text = reinterpret_cast<char*>(address);
                    }
                    auto end = address;
                    while (true) {
                        const auto previous = limit;
                        limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(limit) - 1u);
                        if (previous == 0 || at<const std::uint8_t>(end) == 0) break;
                        ++end;
                    }
                    f.length = static_cast<std::int32_t>(end - address);
                }
                goto emit_field;
            }
            case 'Z': {
                const auto record = rts_formatter_argument_10018c38(&arguments);
                if (record != 0) {
                    const auto data = at<const std::uint32_t>(record + 4u);
                    if (data != 0) {
                        if ((high_flags & 8) != 0) {
                            const auto bytes = static_cast<std::int32_t>(at<const std::int16_t>(record));
                            f.text = reinterpret_cast<char*>(data);
                            f.length = static_cast<std::uint32_t>(bytes) >> 1;
                            f.wide = 1;
                        } else {
                            at<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&frame.wide)) &= 0;
                            f.text = reinterpret_cast<char*>(data);
                            f.length = at<const std::int16_t>(record);
                        }
                        goto emit_field;
                    }
                }
                auto* text = rts_format_null_text_pointer_1002c610;
                f.text = const_cast<char*>(text);
                f.length = static_cast<std::int32_t>(nr::physics::rts_strlen(text));
                goto emit_field;
            }
            case 'E': case 'G':
                f.uppercase = 1;
                character = static_cast<std::int8_t>(static_cast<std::uint8_t>(character) + 0x20u);
                [[fallthrough]];
            case 'e': case 'f': case 'g': {
                f.flags |= 0x40;
                auto* text = scratch;
                f.text = text;
                if (cached_precision < 0) f.precision = 6;
                else if (cached_precision == 0 && character == 'g') f.precision = 1;
                const auto old_cursor = reinterpret_cast<std::uintptr_t>(argument_cursor);
                const auto uppercase = f.uppercase;
                const auto next = old_cursor + 8u;
                argument_cursor = reinterpret_cast<const void*>(next);
                const auto precision = f.precision;
                f.double_low = at<const std::uint32_t>(next - 8u);
                f.double_high = at<const std::uint32_t>(next - 4u);
                nr::physics::rts_float_dispatch.convert(reinterpret_cast<const double*>(&frame.double_low),
                    scratch, character, precision, uppercase);
                const auto alternate = f.flags & 0x80;
                if (alternate != 0 && f.precision == 0)
                    nr::physics::rts_float_dispatch.force_decimal(scratch);
                if (character == 'g' && alternate == 0)
                    nr::physics::rts_float_dispatch.crop_zeros(scratch);
                if (at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(scratch)) == '-') {
                    high_flags |= 1;
                    text = scratch + 1;
                    f.text = text;
                }
                f.length = static_cast<std::int32_t>(nr::physics::rts_strlen(text));
                goto emit_field;
            }
            case 'n': {
                const auto target = rts_formatter_argument_10018c38(&arguments);
                if ((low_flags & 0x20) != 0) {
                    const auto value = at<std::uint16_t>(reinterpret_cast<std::uintptr_t>(&frame.total));
                    at<std::uint16_t>(target) = value;
                } else {
                    const auto value = f.total;
                    at<std::int32_t>(target) = value;
                }
                f.skip = 1;
                goto next_character;
            }
            case 'p': f.precision = 8; [[fallthrough]];
            case 'X': f.hex_adjust = 7; goto hexadecimal;
            case 'x': f.hex_adjust = 0x27;
            hexadecimal:
                f.length = 16;
                if ((low_flags & 0x80) != 0) {
                    const auto adjustment = at<std::uint8_t>(reinterpret_cast<std::uintptr_t>(&frame.hex_adjust));
                    f.prefix[0] = '0';
                    f.prefix_length = 2;
                    f.prefix[1] = static_cast<char>(adjustment + 0x51u);
                }
                break;
            case 'o':
                f.length = 8;
                if ((low_flags & 0x80) != 0) high_flags |= 2;
                break;
            case 'i': case 'd': f.flags |= 0x40; [[fallthrough]];
            case 'u': f.length = 10; break;
            default:
                goto emit_field;
            }
            {
                std::uint32_t low;
                std::uint32_t high;
                if ((high_flags & 0x80) != 0) {
                    const auto value = rts_formatter_argument64_10018c45(&arguments);
                    low = static_cast<std::uint32_t>(value);
                    high = static_cast<std::uint32_t>(value >> 32);
                } else {
                    const bool short_value = (low_flags & 0x20) != 0;
                    const bool signed_value = (low_flags & 0x40) != 0;
                    const auto value = rts_formatter_argument_10018c38(&arguments);
                    if (short_value) {
                        low = signed_value ? static_cast<std::uint32_t>(static_cast<std::int16_t>(value))
                            : static_cast<std::uint16_t>(value);
                        high = static_cast<std::int32_t>(low) < 0 ? 0xffffffffu : 0;
                    } else {
                        low = value;
                        high = signed_value && static_cast<std::int32_t>(value) < 0 ? 0xffffffffu : 0;
                    }
                }
                if ((low_flags & 0x40) != 0 && static_cast<std::int32_t>(high) < 0) {
                    const auto next_low = 0u - low;
                    high = 0u - (high + (low != 0 ? 1u : 0u));
                    low = next_low;
                    high_flags |= 1;
                }
                if ((high_flags & 0x80) == 0) high &= 0;
                if (f.precision < 0) f.precision = 1;
                else f.flags &= 0xfffffff7u;
                if ((low | high) == 0)
                    at<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&frame.prefix_length)) &= 0;
                f.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(scratch) + 511u);
                while (true) {
                    const auto previous = f.precision;
                    f.precision = static_cast<std::int32_t>(static_cast<std::uint32_t>(previous) - 1u);
                    if (previous <= 0 && (low | high) == 0) break;
                    const auto radix = f.length;
                    const auto radix_high = radix < 0 ? 0xffffffffu : 0;
                    f.radix_low = static_cast<std::uint32_t>(radix);
                    f.radix_high = radix_high;
                    const auto value = (static_cast<std::uint64_t>(high) << 32) | low;
                    const auto divisor = (static_cast<std::uint64_t>(radix_high) << 32) | static_cast<std::uint32_t>(radix);
                    const auto remainder = rts_formatter_remainder_1001ca70(value, divisor);
                    auto digit = static_cast<std::int32_t>(static_cast<std::uint32_t>(remainder) + 0x30u);
                    const auto saved_high = f.radix_high;
                    const auto saved_low = f.radix_low;
                    const auto saved_divisor = (static_cast<std::uint64_t>(saved_high) << 32) | saved_low;
                    const auto quotient = rts_formatter_divide_1001ca00(value, saved_divisor);
                    low = static_cast<std::uint32_t>(quotient);
                    high = static_cast<std::uint32_t>(quotient >> 32);
                    if (digit > 0x39)
                        digit = static_cast<std::int32_t>(static_cast<std::uint32_t>(digit) + static_cast<std::uint32_t>(f.hex_adjust));
                    auto* target = f.text;
                    f.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(f.text) - 1u);
                    at<std::uint8_t>(reinterpret_cast<std::uintptr_t>(target)) = static_cast<std::uint8_t>(digit);
                }
                const auto length = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(scratch) + 511u -
                    reinterpret_cast<std::uintptr_t>(f.text));
                f.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(f.text) + 1u);
                f.length = static_cast<std::int32_t>(length);
                if ((high_flags & 2) != 0) {
                    const auto first = at<const std::uint8_t>(reinterpret_cast<std::uintptr_t>(f.text));
                    if (first != '0' || length == 0) {
                        f.text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(f.text) - 1u);
                        auto* target = f.text;
                        at<std::uint8_t>(reinterpret_cast<std::uintptr_t>(target)) = '0';
                        f.length = static_cast<std::int32_t>(length + 1u);
                    }
                }
            }
        emit_field:
            if (f.skip == 0) {
                const auto emit_flags = f.flags;
                if ((emit_flags & 0x40) != 0) {
                    if ((emit_flags & 0x100) != 0) { f.prefix[0] = '-'; f.prefix_length = 1; }
                    else if ((emit_flags & 1) != 0) { f.prefix[0] = '+'; f.prefix_length = 1; }
                    else if ((emit_flags & 2) != 0) { f.prefix[0] = ' '; f.prefix_length = 1; }
                }
                const auto padding = static_cast<std::int32_t>(static_cast<std::uint32_t>(f.width) -
                    static_cast<std::uint32_t>(f.prefix_length) - static_cast<std::uint32_t>(f.length));
                if ((emit_flags & 0xc) == 0)
                    rts_formatter_repeat_10018bcf(' ', padding,
                        *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
                {
                    auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
                    const auto bytes = f.prefix_length;
                    rts_formatter_text_10018c00(prefix, bytes, file, total);
                }
                if ((emit_flags & 8) != 0 && (emit_flags & 4) == 0)
                    rts_formatter_repeat_10018bcf('0', padding,
                        *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
                if (f.wide != 0 && f.length > 0) {
                    auto register_word = static_cast<std::uint32_t>(f.length);
                    auto address = reinterpret_cast<std::uintptr_t>(f.text);
                    auto remaining = register_word - 1u;
                    do {
                        register_word = (register_word & 0xffff0000u) | at<const std::uint16_t>(address);
                        address += 2u;
                        const auto bytes = rts_formatter_wide_character_1001ccc8(narrow, register_word);
                        if (bytes <= 0) break;
                        rts_formatter_text_10018c00(narrow, bytes,
                            *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
                        register_word = remaining;
                        --remaining;
                    } while (register_word != 0);
                } else {
                    auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
                    const auto bytes = f.length;
                    auto* text = f.text;
                    rts_formatter_text_10018c00(text, bytes, file, total);
                }
                if ((emit_flags & 4) != 0)
                    rts_formatter_repeat_10018bcf(' ', padding,
                        *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream), total);
            }
            break;
        }
        }
    next_character:
        cursor = format_cursor;
        character = at<const std::int8_t>(reinterpret_cast<std::uintptr_t>(cursor));
        cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
        format_cursor = cursor;
    }
    return f.total;
#endif
}

}

// === src/network/rts_stream_formatter_arguments.cpp ===
namespace nr2003::network {

// rts.dll 10018C38, 13 bytes. The argument cursor is reloaded after its native DWORD increment.
std::uint32_t __cdecl rts_formatter_argument_10018c38(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 4u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    return *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
}

// rts.dll 10018C45, 16 bytes. Preserve the separate low-DWORD then high-DWORD reads.
std::uint64_t __cdecl rts_formatter_argument64_10018c45(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 8u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(address - 8u);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

// rts.dll 10018C55, 14 bytes. Only AX changes after the full cursor reload.
std::uint32_t __cdecl rts_formatter_argument_word_10018c55(const void** arguments) {
    auto& cursor = *reinterpret_cast<const void* volatile*>(arguments);
    cursor = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(cursor) + 4u);
    const auto address = reinterpret_cast<std::uintptr_t>(cursor);
    const auto word = *reinterpret_cast<const volatile std::uint16_t*>(address - 4u);
    return (address & 0xffff0000u) | word;
}

}

// === src/network/rts_stream_formatter_output.cpp ===
namespace nr2003::network {

// rts.dll 10018B9A, 53 bytes. Reload the cursor after the character store can alias it.
std::int32_t* __cdecl rts_formatter_character_10018b9a(
    std::int32_t character, nr::physics::RtsFile* stream, std::int32_t* count) {
    auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
    const auto remaining = static_cast<std::uint32_t>(file->count) - 1u;
    file->count = static_cast<std::int32_t>(remaining);
    std::int32_t result;
    if (static_cast<std::int32_t>(remaining) >= 0) {
        auto* target = file->cursor;
        const auto value = *reinterpret_cast<volatile std::uint8_t*>(&character);
        *reinterpret_cast<volatile std::uint8_t*>(target) = value;
        file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(file->cursor) + 1u);
        result = value;
    } else {
        const auto value = *reinterpret_cast<volatile std::int32_t*>(&character);
        result = rts_flush_character_10018341(value, file);
    }
    auto* output = *reinterpret_cast<std::int32_t* volatile*>(&count);
    auto& bits = *reinterpret_cast<volatile std::uint32_t*>(output);
    if (result == -1) bits |= 0xffffffffu;
    else bits = bits + 1u;
    return output;
}

// rts.dll 10018BCF, 49 bytes. Retain the native full register result on every exit.
std::uint32_t __cdecl rts_formatter_repeat_10018bcf(std::int32_t character, std::int32_t count,
    nr::physics::RtsFile* stream, std::int32_t* output) {
    const auto initial = *reinterpret_cast<volatile std::int32_t*>(&count);
    auto remaining = static_cast<std::uint32_t>(initial) - 1u;
    if (initial <= 0) return static_cast<std::uint32_t>(initial);
    auto* total = *reinterpret_cast<std::int32_t* volatile*>(&output);
    do {
        auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
        const auto value = *reinterpret_cast<volatile std::int32_t*>(&character);
        auto* result = rts_formatter_character_10018b9a(value, file, total);
        if (*reinterpret_cast<volatile std::int32_t*>(total) == -1)
            return reinterpret_cast<std::uintptr_t>(result);
        const auto previous = static_cast<std::int32_t>(remaining);
        --remaining;
        if (previous <= 0) return static_cast<std::uint32_t>(previous);
    } while (true);
}

// rts.dll 10018C00, 56 bytes. Each source character enters the output helper with signed extension.
std::uint32_t __cdecl rts_formatter_text_10018c00(const char* text, std::int32_t count,
    nr::physics::RtsFile* stream, std::int32_t* output) {
    const auto initial = *reinterpret_cast<volatile std::int32_t*>(&count);
    auto remaining = static_cast<std::uint32_t>(initial) - 1u;
    if (initial <= 0) return static_cast<std::uint32_t>(initial);
    auto* total = *reinterpret_cast<std::int32_t* volatile*>(&output);
    auto* cursor = *reinterpret_cast<const char* volatile*>(&text);
    do {
        const auto value = *reinterpret_cast<const volatile std::int8_t*>(cursor);
        cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
        auto* file = *reinterpret_cast<nr::physics::RtsFile* volatile*>(&stream);
        auto* result = rts_formatter_character_10018b9a(value, file, total);
        if (*reinterpret_cast<volatile std::int32_t*>(total) == -1)
            return reinterpret_cast<std::uintptr_t>(result);
        const auto previous = static_cast<std::int32_t>(remaining);
        --remaining;
        if (previous <= 0) return static_cast<std::uint32_t>(previous);
    } while (true);
}

}

// === src/network/rts_stream_formatter_wide.cpp ===
namespace nr2003::network {
using namespace nr::physics;

// rts.dll 1001CCC8, 89 bytes. The original character argument slot also holds the final result.
std::int32_t __cdecl rts_formatter_wide_character_1001ccc8(char* output, std::uint32_t character) {
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto value = *reinterpret_cast<volatile std::uint32_t*>(&character);
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    *reinterpret_cast<volatile std::int32_t*>(&character) = rts_formatter_wide_character_locked_1001cd21(target, value);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return *reinterpret_cast<volatile std::int32_t*>(&character);
}

// rts.dll 1001CD21, 105 bytes. The output argument slot becomes the API's default-character result.
std::int32_t __cdecl rts_formatter_wide_character_locked_1001cd21(char* output, std::uint32_t character) {
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    if (target == nullptr) return 0;
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        const auto value = *reinterpret_cast<volatile std::uint16_t*>(&character);
        if (value <= 0xff) {
            *reinterpret_cast<volatile std::uint8_t*>(target) = static_cast<std::uint8_t>(value);
            return 1;
        }
    } else {
        auto& used_default = *reinterpret_cast<volatile std::uint32_t*>(&output);
        used_default &= 0;
        const auto width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        const auto codepage = *reinterpret_cast<volatile std::uint32_t*>(&rts_locale_codepage);
        const auto result = WideCharToMultiByte(codepage, 0x220,
            reinterpret_cast<LPCWSTR>(&character), 1, target, width, nullptr,
            reinterpret_cast<BOOL*>(&output));
        if (result != 0 && used_default == 0) return result;
    }
    *rts_errno() = 42;
    return -1;
}

}

// === src/network/rts_stream_formatter_divide.cpp ===
namespace nr2003::network {

// rts.dll 1001CA00, 104 bytes. Unsigned 64-bit division (__stdcall, EDX:EAX, RET 16).
std::uint64_t __stdcall rts_formatter_divide_1001ca00(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend / divisor;
}

// rts.dll 1001CA70, 117 bytes. Unsigned 64-bit remainder (__stdcall, EDX:EAX, RET 16).
std::uint64_t __stdcall rts_formatter_remainder_1001ca70(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend % divisor;
}

}
