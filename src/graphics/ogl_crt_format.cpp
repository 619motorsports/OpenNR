#include "ogl_crt_format.h"

namespace nr::graphics {
namespace {

constexpr std::uint8_t format_class(unsigned character) {
    if (character >= '1' && character <= '9') return 5;
    switch (character) {
    case '%': return 1;
    case '.': return 2;
    case '*': return 3;
    case '0': return 4;
    case ' ': case '#': case '+': case '-': return 6;
    case 'F': case 'I': case 'L': case 'N': case 'h': case 'l': case 'w': return 7;
    }
    for (char conversion : "BCEGSXZcdefginopsux")
        if (character == static_cast<unsigned>(conversion)) return 8;
    return 0;
}

// The native table packs the ASCII class below the state transition.
constexpr auto format_states_100674f0 = [] {
    constexpr std::uint8_t transitions[9][8]{
        {},
        {1, 0, 0, 0, 0, 0, 0, 1}, // percent
        {0, 4, 4, 4, 0, 0, 0, 0}, // dot
        {0, 3, 3, 0, 5, 0, 0, 0}, // star
        {0, 2, 2, 3, 5, 5, 0, 0}, // zero
        {0, 3, 3, 3, 5, 5, 0, 0}, // digit
        {0, 2, 2, 0, 0, 0, 0, 0}, // flag
        {0, 6, 6, 6, 6, 6, 6, 0}, // size
        {0, 7, 7, 7, 7, 7, 7, 0}, // conversion
    };
    struct Table { std::uint8_t bytes[0x78 - 0x20 + 1]; } table{};
    for (unsigned index = 0; index < sizeof(table.bytes); ++index) {
        const auto state = index < sizeof(transitions) ? transitions[index / 8][index % 8] : 0;
        table.bytes[index] = static_cast<std::uint8_t>((state << 4) | format_class(index + 0x20));
    }
    return table;
}();

constexpr char null_text_1006755c[] = "(null)";
constexpr wchar_t null_wide_1006754c[] = L"(null)";
static_assert(sizeof(wchar_t) == 2);

struct FormatScratch {
    char buffer[512];
    volatile std::uint32_t float_low, float_high;
    volatile std::uint32_t divisor_low, divisor_high;
    volatile std::uint32_t wide_buffer;
    volatile std::uint32_t capitals, state, hex_offset, skip, wide;
    volatile std::uint32_t width, prefix_length, prefix;
    volatile std::uint32_t count, precision, length, text, flags;
};
static_assert(sizeof(FormatScratch) == 584);
static_assert(offsetof(FormatScratch, float_low) == 0x200 && offsetof(FormatScratch, float_high) == 0x204);
static_assert(offsetof(FormatScratch, divisor_low) == 0x208 && offsetof(FormatScratch, divisor_high) == 0x20c);
static_assert(offsetof(FormatScratch, wide_buffer) == 0x210 && offsetof(FormatScratch, capitals) == 0x214);
static_assert(offsetof(FormatScratch, state) == 0x218 && offsetof(FormatScratch, hex_offset) == 0x21c);
static_assert(offsetof(FormatScratch, skip) == 0x220 && offsetof(FormatScratch, wide) == 0x224);
static_assert(offsetof(FormatScratch, width) == 0x228 && offsetof(FormatScratch, prefix_length) == 0x22c);
static_assert(offsetof(FormatScratch, prefix) == 0x230 && offsetof(FormatScratch, count) == 0x234);
static_assert(offsetof(FormatScratch, precision) == 0x238 && offsetof(FormatScratch, length) == 0x23c);
static_assert(offsetof(FormatScratch, text) == 0x240 && offsetof(FormatScratch, flags) == 0x244);
}

const char* volatile ogl_null_text_pointer_10072960 = null_text_1006755c;
const wchar_t* volatile ogl_null_wide_pointer_10072964 = null_wide_1006754c;

// rend_ogl.dll 1005B913, 1825 bytes. The format and vararg words are actual incoming words.
__declspec(noinline) std::int32_t __cdecl ogl_format_stream_1005b913(OglCrtStream*, const char*, const void*) {
    FormatScratch scratch;
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto& low_flags = *reinterpret_cast<volatile std::uint8_t*>(&scratch.flags);
    auto& high_flags = reinterpret_cast<volatile std::uint8_t*>(&scratch.flags)[1];
    auto& flags_word = *reinterpret_cast<volatile std::uint16_t*>(&scratch.flags);
    auto prefix = reinterpret_cast<volatile std::uint8_t*>(&scratch.prefix) + 2;
    auto count = reinterpret_cast<volatile std::int32_t*>(&scratch.count);
    auto cursor = packet[1];
    std::uint32_t previous_state = 0;
    auto character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
    ++cursor;
    scratch.length = 0;
    scratch.count = 0;
    packet[1] = cursor;
    while (character) {
        std::uint32_t precision_epoch;
        // The first native epoch reads ambient bits, not an indeterminate C++ scalar value.
        __asm {
            mov eax, scratch.precision
            mov precision_epoch, eax
        }
        if (static_cast<std::int32_t>(scratch.count) < 0) break;
        std::uint32_t kind = 0;
        if (character >= 0x20 && character <= 0x78)
            kind = format_states_100674f0.bytes[character - 0x20] & 15u;
        const auto transition = static_cast<std::int8_t>(format_states_100674f0.bytes[previous_state + kind * 8u]);
        const auto state = static_cast<std::int32_t>(transition) >> 4;
        scratch.state = static_cast<std::uint32_t>(state);
        bool literal = state == 0;
        switch (state) {
        case 1:
            __asm { or scratch.precision, 0xffffffff }
            scratch.capitals = 0;
            scratch.skip = 0;
            scratch.width = 0;
            scratch.prefix_length = 0;
            scratch.flags = 0;
            scratch.wide = 0;
            break;
        case 2:
            switch (character) {
            case ' ': scratch.flags |= 2u; break;
            case '#': low_flags |= 0x80u; break;
            case '+': scratch.flags |= 1u; break;
            case '-': scratch.flags |= 4u; break;
            case '0': scratch.flags |= 8u; break;
            }
            break;
        case 3:
            if (character == '*') {
                const auto value = ogl_format_argument_1005c0f2(packet + 2);
                scratch.width = value;
                if (static_cast<std::int32_t>(value) < 0) {
                    scratch.flags |= 4u;
                    scratch.width = 0u - value;
                }
            } else scratch.width = scratch.width * 10u + static_cast<std::uint32_t>(character) - 0x30u;
            break;
        case 4:
            scratch.precision = 0;
            break;
        case 5:
            if (character == '*') {
                const auto value = ogl_format_argument_1005c0f2(packet + 2);
                scratch.precision = value;
                if (static_cast<std::int32_t>(value) < 0) scratch.precision |= 0xffffffffu;
            } else scratch.precision = precision_epoch * 10u + static_cast<std::uint32_t>(character) - 0x30u;
            break;
        case 6:
            switch (character) {
            case 'h': scratch.flags |= 0x20u; break;
            case 'l': scratch.flags |= 0x10u; break;
            case 'w': high_flags |= 8u; break;
            case 'I':
                if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == '6' &&
                    *reinterpret_cast<const volatile std::uint8_t*>(cursor + 1u) == '4') {
                    cursor += 2;
                    high_flags |= 0x80u;
                    packet[1] = cursor;
                } else {
                    scratch.state = 0;
                    literal = true;
                }
                break;
            }
            break;
        }
        if (literal) {
            auto types = *reinterpret_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            scratch.wide = 0;
            const auto index = static_cast<std::uint8_t>(character);
            if (reinterpret_cast<const volatile std::uint8_t*>(types)[index * 2u + 1u] & 0x80u) {
                ogl_output_character_1005c054(static_cast<std::uint32_t>(character), reinterpret_cast<OglCrtStream*>(packet[0]), count);
                character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
                ++cursor;
                packet[1] = cursor;
            }
            ogl_output_character_1005c054(static_cast<std::uint32_t>(character), reinterpret_cast<OglCrtStream*>(packet[0]), count);
        } else if (state == 7) {
            bool numeric = false;
            if (character == 'C' || character == 'c') {
                if (character == 'C' && !(flags_word & 0x830u)) high_flags |= 8u;
                if (flags_word & 0x810u) {
                    auto argument_cursor = packet + 2;
                    auto destination = scratch.buffer;
                    std::int32_t converted;
                    // The reader's cursor word remains pending below the converter's two words.
                    __asm {
                        push argument_cursor
                        call ogl_format_argument16_1005c10f
                        push eax
                        push destination
                        call ogl_format_wide_character_10061d0b
                        add esp, 0xc
                        mov converted, eax
                    }
                    scratch.length = static_cast<std::uint32_t>(converted);
                    if (converted < 0) scratch.skip = 1;
                } else {
                    const auto value = ogl_format_argument_1005c0f2(packet + 2);
                    *reinterpret_cast<volatile std::uint8_t*>(scratch.buffer) = static_cast<std::uint8_t>(value);
                    scratch.length = 1;
                }
                scratch.text = reinterpret_cast<std::uintptr_t>(scratch.buffer);
            } else if (character == 'S' || character == 's') {
                if (character == 'S' && !(flags_word & 0x830u)) high_flags |= 8u;
                auto remaining = scratch.precision;
                if (remaining == 0xffffffffu) remaining = 0x7fffffffu;
                auto text = ogl_format_argument_1005c0f2(packet + 2);
                const auto wide = (flags_word & 0x810u) != 0;
                scratch.text = text;
                if (!text) {
                    const void* fallback = wide ? static_cast<const void*>(ogl_null_wide_pointer_10072964)
                                                : static_cast<const void*>(ogl_null_text_pointer_10072960);
                    text = reinterpret_cast<std::uintptr_t>(fallback);
                    scratch.text = text;
                }
                auto scan = text;
                if (wide) {
                    scratch.wide = 1;
                    while (remaining-- && *reinterpret_cast<const volatile std::uint16_t*>(scan)) scan += 2;
                    scratch.length = static_cast<std::uint32_t>(static_cast<std::int32_t>(scan - text) >> 1);
                } else {
                    while (remaining-- && *reinterpret_cast<const volatile std::uint8_t*>(scan)) ++scan;
                    scratch.length = scan - text;
                }
            } else if (character == 'Z') {
                auto record = ogl_format_argument_1005c0f2(packet + 2);
                auto text = record ? *reinterpret_cast<const volatile std::uint32_t*>(record + 4u) : 0u;
                if (!text) {
                    const auto* null_text = ogl_null_text_pointer_10072960;
                    scratch.text = reinterpret_cast<std::uintptr_t>(null_text);
                    scratch.length = ogl_strlen_1005d2d0(null_text);
                } else if (high_flags & 8u) {
                    const auto length = static_cast<std::uint32_t>(static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int16_t*>(record))) >> 1;
                    scratch.text = text;
                    scratch.length = length;
                    scratch.wide = 1;
                } else {
                    scratch.wide &= 0;
                    scratch.text = text;
                    scratch.length = static_cast<std::uint32_t>(static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int16_t*>(record)));
                }
            } else if (character == 'E' || character == 'G' || character == 'e' || character == 'f' || character == 'g') {
                if (character == 'E' || character == 'G') {
                    scratch.capitals = 1;
                    character = static_cast<std::int8_t>(character + 0x20);
                }
                scratch.flags |= 0x40u;
                auto text = scratch.buffer;
                scratch.text = reinterpret_cast<std::uintptr_t>(text);
                if (static_cast<std::int32_t>(precision_epoch) < 0) scratch.precision = 6;
                else if (!precision_epoch && character == 'g') scratch.precision = 1;
                auto argument_cursor = packet[2];
                auto capitals = scratch.capitals;
                __asm { push capitals }
                argument_cursor += 8;
                packet[2] = argument_cursor;
                auto precision = scratch.precision;
                __asm { push precision }
                scratch.float_low = *reinterpret_cast<const volatile std::uint32_t*>(argument_cursor - 8u);
                scratch.float_high = *reinterpret_cast<const volatile std::uint32_t*>(argument_cursor - 4u);
                auto format = static_cast<std::int32_t>(character);
                auto value = const_cast<const std::uint32_t*>(&scratch.float_low);
                __asm {
                    push format
                    push text
                    push value
                    call dword ptr [ogl_float_format_100727f4]
                }
                const auto alternate = scratch.flags & 0x80u;
                __asm { add esp, 0x14 }
                if (alternate && scratch.precision == 0) ogl_float_decimal_10072800(scratch.buffer);
                if (character == 'g' && !alternate) ogl_float_trim_100727f8(scratch.buffer);
                if (*reinterpret_cast<volatile std::uint8_t*>(scratch.buffer) == '-') {
                    high_flags |= 1u;
                    text = scratch.buffer + 1;
                    scratch.text = reinterpret_cast<std::uintptr_t>(text);
                }
                scratch.length = ogl_strlen_1005d2d0(text);
            } else if (character == 'n') {
                const auto destination = ogl_format_argument_1005c0f2(packet + 2);
                if (low_flags & 0x20u)
                    *reinterpret_cast<volatile std::uint16_t*>(destination) = *reinterpret_cast<volatile std::uint16_t*>(&scratch.count);
                else *reinterpret_cast<volatile std::uint32_t*>(destination) = scratch.count;
                scratch.skip = 1;
            } else {
                switch (character) {
                case 'p': scratch.precision = 8; [[fallthrough]];
                case 'X': scratch.hex_offset = 7; goto hexadecimal;
                case 'x': scratch.hex_offset = 0x27;
                hexadecimal:
                    scratch.length = 16;
                    if (low_flags & 0x80u) {
                        const auto offset = *reinterpret_cast<volatile std::uint8_t*>(&scratch.hex_offset);
                        prefix[0] = '0';
                        scratch.prefix_length = 2;
                        prefix[1] = static_cast<std::uint8_t>(offset + 0x51u);
                    }
                    numeric = true;
                    break;
                case 'o':
                    scratch.length = 8;
                    if (low_flags & 0x80u) high_flags |= 2u;
                    numeric = true;
                    break;
                case 'd': case 'i': scratch.flags |= 0x40u; [[fallthrough]];
                case 'u': scratch.length = 10; numeric = true; break;
                }
            }
            if (numeric) {
                std::uint32_t low, high;
                if (high_flags & 0x80u) {
                    OglFormatDoubleWord value;
                    value.value = ogl_format_argument64_1005c0ff(packet + 2);
                    low = value.words.low;
                    high = value.words.high;
                } else if (low_flags & 0x20u) {
                    const auto is_signed = (low_flags & 0x40u) != 0;
                    const auto value = ogl_format_argument_1005c0f2(packet + 2);
                    low = is_signed ? static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))) : static_cast<std::uint16_t>(value);
                    high = static_cast<std::int32_t>(low) < 0 ? 0xffffffffu : 0u;
                } else {
                    const auto is_signed = (low_flags & 0x40u) != 0;
                    low = ogl_format_argument_1005c0f2(packet + 2);
                    high = is_signed && static_cast<std::int32_t>(low) < 0 ? 0xffffffffu : 0u;
                }
                if ((low_flags & 0x40u) && static_cast<std::int32_t>(high) < 0) {
                    const auto old_low = low;
                    low = 0u - low;
                    high = 0u - (high + static_cast<std::uint32_t>(old_low != 0));
                    high_flags |= 1u;
                }
                if (!(high_flags & 0x80u)) high = 0;
                if (static_cast<std::int32_t>(scratch.precision) < 0) scratch.precision = 1;
                else scratch.flags &= 0xfffffff7u;
                if (!(low | high)) scratch.prefix_length &= 0;
                const auto end = reinterpret_cast<std::uintptr_t>(scratch.buffer + 511);
                scratch.text = end;
                for (;;) {
                    const auto precision = scratch.precision;
                    scratch.precision = precision - 1u;
                    if (static_cast<std::int32_t>(precision) <= 0 && !(low | high)) break;
                    const auto radix = scratch.length;
                    const auto radix_high = static_cast<std::int32_t>(radix) < 0 ? 0xffffffffu : 0u;
                    auto numerator_low = low;
                    auto numerator_high = high;
                    __asm {
                        push radix_high
                        push radix
                        push numerator_high
                        push numerator_low
                    }
                    scratch.divisor_low = radix;
                    scratch.divisor_high = radix_high;
                    OglFormatDoubleWord remainder;
                    __asm {
                        call ogl_format_unsigned_remainder_10061dd0
                        mov remainder.words.low, eax
                        mov remainder.words.high, edx
                    }
                    const auto denominator_high = scratch.divisor_high;
                    __asm { push denominator_high }
                    auto digit = remainder.words.low + 0x30u;
                    const auto denominator_low = scratch.divisor_low;
                    OglFormatDoubleWord quotient;
                    __asm {
                        push denominator_low
                        push numerator_high
                        push numerator_low
                        call ogl_format_unsigned_divide_1005a3a0
                        mov quotient.words.low, eax
                        mov quotient.words.high, edx
                    }
                    low = quotient.words.low;
                    high = quotient.words.high;
                    if (static_cast<std::int32_t>(digit) > 0x39) digit += scratch.hex_offset;
                    const auto destination = scratch.text;
                    scratch.text = destination - 1u;
                    *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(digit);
                }
                const auto length = end - scratch.text;
                scratch.text = scratch.text + 1u;
                scratch.length = length;
                if ((high_flags & 2u) &&
                    (*reinterpret_cast<const volatile std::uint8_t*>(scratch.text) != '0' || !length)) {
                    scratch.text = scratch.text - 1u;
                    const auto padded_length = length + 1u;
                    const auto destination = scratch.text;
                    *reinterpret_cast<volatile std::uint8_t*>(destination) = '0';
                    scratch.length = padded_length;
                }
            }
            if (scratch.skip == 0) {
                const auto saved_flags = scratch.flags;
                if (saved_flags & 0x40u) {
                    if (saved_flags & 0x100u) { prefix[0] = '-'; scratch.prefix_length = 1; }
                    else if (saved_flags & 1u) { prefix[0] = '+'; scratch.prefix_length = 1; }
                    else if (saved_flags & 2u) { prefix[0] = ' '; scratch.prefix_length = 1; }
                }
                const auto padding = scratch.width - scratch.prefix_length - scratch.length;
                if (!(saved_flags & 12u)) ogl_repeat_character_1005c089(' ', static_cast<std::int32_t>(padding), reinterpret_cast<OglCrtStream*>(packet[0]), count);
                ogl_output_span_1005c0ba(reinterpret_cast<const char*>(const_cast<const std::uint8_t*>(prefix)), static_cast<std::int32_t>(scratch.prefix_length), reinterpret_cast<OglCrtStream*>(packet[0]), count);
                if ((saved_flags & 8u) && !(saved_flags & 4u)) ogl_repeat_character_1005c089('0', static_cast<std::int32_t>(padding), reinterpret_cast<OglCrtStream*>(packet[0]), count);
                if (scratch.wide && static_cast<std::int32_t>(scratch.length) > 0) {
                    auto bits = scratch.length;
                    auto text = scratch.text;
                    auto remaining = bits - 1u;
                    do {
                        bits = (bits & 0xffff0000u) | *reinterpret_cast<const volatile std::uint16_t*>(text);
                        ++text;
                        ++text;
                        // The native argument retains the upper half of EAX before MOV AX.
                        const auto converted = ogl_format_wide_character_10061d0b(reinterpret_cast<char*>(const_cast<std::uint32_t*>(&scratch.wide_buffer)), bits);
                        if (converted <= 0) break;
                        ogl_output_span_1005c0ba(reinterpret_cast<const char*>(const_cast<const std::uint32_t*>(&scratch.wide_buffer)), converted, reinterpret_cast<OglCrtStream*>(packet[0]), count);
                        bits = remaining;
                        --remaining;
                    } while (bits);
                } else {
                    std::uint32_t text;
                    // Native %B can pass ambient text bits with a zero length.
                    __asm {
                        mov eax, scratch.text
                        mov text, eax
                    }
                    ogl_output_span_1005c0ba(reinterpret_cast<const char*>(text), static_cast<std::int32_t>(scratch.length), reinterpret_cast<OglCrtStream*>(packet[0]), count);
                }
                if (low_flags & 4u) ogl_repeat_character_1005c089(' ', static_cast<std::int32_t>(padding), reinterpret_cast<OglCrtStream*>(packet[0]), count);
            }
        }
        cursor = packet[1];
        character = *reinterpret_cast<const volatile std::int8_t*>(cursor);
        ++cursor;
        packet[1] = cursor;
        if (character) previous_state = scratch.state;
    }
    return static_cast<std::int32_t>(scratch.count);
}

}
