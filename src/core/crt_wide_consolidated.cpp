#include "crt_wide_format_engine.h"
#include "crt_wide_output_native.h"
#include "crt_math_startup.h"
#include "crt_error_text.h"
#include "crt_formatted_output.h"
#include "crt_wide_locale.h"
#include "network/crt_thread.h"

// === src/core/crt_wide_format_engine.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006CF045..006CF771. The following 32 bytes are its private jump table.
std::int32_t __cdecl crt_format_wide_stream_006cf045(CrtStream* volatile stream, const std::uint16_t* volatile format, const void* volatile arguments) {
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
            crt_output_wide_character_006cf792(character, stream, &count);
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
                        const auto converted = crt_multibyte_character_006d6678(reinterpret_cast<std::uint16_t*>(&converted_character), next, multibyte_width_0075d45c);
                        if (converted < 1) break;
                        crt_output_wide_character_006cf792(static_cast<std::uint16_t>(converted_character), stream, &count);
                        next += converted;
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_wide_format_helpers.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006CF792..006CF7B1. Only AX determines failure.
void __cdecl crt_output_wide_character_006cf792(std::uint32_t volatile character, CrtStream* volatile stream, std::int32_t* volatile count) {
    const auto result = crt_put_wide_006d73a1(character, stream);
    auto* current = reinterpret_cast<volatile std::int32_t*>(count);
    if (result == 0xffff) *current |= -1;
    else *current = static_cast<std::int32_t>(std::uint32_t(*current) + 1u);
}
// Main 006CF7B2..006CF7E2.
void __cdecl crt_output_wide_repeated_006cf7b2(std::uint32_t volatile character, std::int32_t repetitions, CrtStream* volatile stream, std::int32_t* count) {
    if (repetitions <= 0) return;
    auto left = repetitions;
    auto* const current = reinterpret_cast<volatile std::int32_t*>(count);
    do {
        crt_output_wide_character_006cf792(character, stream, const_cast<std::int32_t*>(current));
        if (*current == -1) break;
        left = static_cast<std::int32_t>(std::uint32_t(left) - 1u);
    } while (left > 0);
}
// Main 006CF7E3..006CF81B.
void __cdecl crt_output_wide_span_006cf7e3(const std::uint16_t* text, std::int32_t length, CrtStream* volatile stream, std::int32_t* count) {
    if (length <= 0) return;
    auto* next = text;
    auto left = length;
    auto* const current = reinterpret_cast<volatile std::int32_t*>(count);
    do {
        const auto character = (std::uint32_t(left) & 0xffff0000u) | *reinterpret_cast<const volatile std::uint16_t*>(next);
        ++next;
        crt_output_wide_character_006cf792(character, stream, const_cast<std::int32_t*>(current));
        if (*current == -1) break;
        left = static_cast<std::int32_t>(std::uint32_t(left) - 1u);
    } while (left > 0);
}
// Main 006CF81C..006CF828. Advance before reading the argument.
std::uint32_t __cdecl crt_wide_format_argument32_006cf81c(const void** cursor) {
    auto* home = reinterpret_cast<const void* volatile*>(cursor);
    *home = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(*home) + 4u);
    return *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(*home) - 4u);
}
// Main 006CF829..006CF838.
std::uint64_t __cdecl crt_wide_format_argument64_006cf829(const void** cursor) {
    auto* home = reinterpret_cast<const void* volatile*>(cursor);
    *home = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(*home) + 8u);
    const auto* words = reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(*home) - 8u);
    const auto low = words[0];
    const auto high = words[1];
    return (std::uint64_t(high) << 32) | low;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_wide_output_native.cpp ===
#pragma optimize("", off)
namespace nr2003::core {
namespace {
CrtDescriptor* descriptor_record(std::int32_t descriptor) {
    if (descriptor == -1) return &crt_bad_descriptor_0075da60;
    const auto slot = reinterpret_cast<std::uintptr_t>(crt_descriptor_blocks_00faeb80) +
        static_cast<std::uint32_t>(descriptor >> 5) * 4u;
    auto* block = *reinterpret_cast<CrtDescriptor* volatile*>(slot);
    return reinterpret_cast<CrtDescriptor*>(reinterpret_cast<std::uintptr_t>(block) +
        (static_cast<std::uint32_t>(descriptor) & 31u) * 0x24u);
}
}

// Main 006D73A1..006D7499 uses the incoming stream word as conversion output storage.
std::uint16_t __cdecl crt_put_wide_006d73a1(volatile std::uint32_t character, CrtStream* volatile stream) {
    auto* captured = stream;
    auto& current = *static_cast<volatile CrtStream*>(captured);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&captured->flags) & 0x40u) == 0) {
        auto* descriptor = descriptor_record(current.descriptor);
        if ((static_cast<volatile std::uint8_t&>(descriptor->flags) & 0x80u) != 0) {
            using ConvertWord = std::int32_t (__cdecl*)(char*, std::uint32_t);
            const auto convert = reinterpret_cast<ConvertWord>(crt_wide_character_006d7144);
            const auto converted = convert(reinterpret_cast<char*>(const_cast<CrtStream**>(&stream)), character);
            if (converted == -1) {
                *thread_errno_006d0586() = 42;
                return 0xffff;
            }
            const auto total = converted == 1 ? 1u : 2u;
            for (unsigned index = 0; index != total; ++index) {
                const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(current.remaining) - 1u);
                current.remaining = remaining;
                const auto* scratch = reinterpret_cast<const volatile std::uint8_t*>(&stream);
                std::int32_t result;
                if (remaining < 0) result = crt_flush_character_006cc4ac(static_cast<std::int8_t>(scratch[index]), captured);
                else {
                    auto* destination = current.current;
                    const auto byte = scratch[index];
                    *static_cast<volatile std::uint8_t*>(destination) = byte;
                    // The one-byte and second-byte paths read before increment; the first of two reads after it.
                    if (total == 2 && index == 0) {
                        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
                        result = scratch[index];
                    } else {
                        result = scratch[index];
                        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
                    }
                }
                if (result == -1) return 0xffff;
            }
            return static_cast<std::uint16_t>(character);
        }
    }
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(current.remaining) - 2u);
    current.remaining = remaining;
    if (remaining < 0) return static_cast<std::uint16_t>(crt_flush_wide_006d8f34(static_cast<std::uint16_t>(character), captured));
    auto* destination = current.current;
    *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(character);
    current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 2u);
    return static_cast<std::uint16_t>(character);
}

// Main 006D8F34..006D905A reuses the incoming stream word as the write-result count.
std::uint32_t __cdecl crt_flush_wide_006d8f34(volatile std::uint32_t character, CrtStream* volatile stream) {
    auto* captured = stream;
    auto& current = *static_cast<volatile CrtStream*>(captured);
    auto flags = current.flags;
    const auto descriptor = current.descriptor;
    if ((flags & 0x82u) == 0 || (flags & 0x40u) != 0) {
        current.flags = flags | 0x20u;
        return 0xffff;
    }
    if ((flags & 1u) != 0) {
        current.remaining = 0;
        if ((flags & 0x10u) == 0) {
            current.flags = flags | 0x20u;
            return 0xffff;
        }
        current.current = current.buffer;
        current.flags = flags & ~1u;
    }
    flags = current.flags;
    current.remaining = 0;
    stream = nullptr;
    flags = (flags & ~0x10u) | 2u;
    current.flags = flags;
    if ((flags & 0x10cu) == 0) {
        if ((captured != &crt_static_streams_0075cc90[1] && captured != &crt_static_streams_0075cc90[2]) ||
                crt_descriptor_is_tty_006d711b(descriptor) == 0) crt_allocate_stream_buffer_006d646f(captured);
    }
    std::uint32_t pending;
    std::uint32_t saved_character;
    if ((*reinterpret_cast<volatile std::uint16_t*>(&captured->flags) & 0x108u) != 0) {
        auto* base = current.buffer;
        pending = reinterpret_cast<std::uintptr_t>(current.current) - reinterpret_cast<std::uintptr_t>(base);
        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + 2u);
        const auto capacity = *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(captured) + 0x18);
        current.remaining = static_cast<std::int32_t>(capacity - 2u);
        if (static_cast<std::int32_t>(pending) > 0) {
            stream = reinterpret_cast<CrtStream*>(static_cast<std::uint32_t>(crt_write_descriptor_006d3dac(descriptor, base, pending)));
        } else if ((static_cast<volatile std::uint8_t&>(descriptor_record(descriptor)->flags) & 0x20u) != 0) {
            crt_seek_descriptor_006d46fa(descriptor, 0, 2);
        }
        base = current.buffer;
        saved_character = character;
        *reinterpret_cast<volatile std::uint16_t*>(base) = static_cast<std::uint16_t>(saved_character);
    } else {
        saved_character = character;
        pending = 2;
        *reinterpret_cast<volatile std::uint16_t*>(&character) = static_cast<std::uint16_t>(saved_character);
        stream = reinterpret_cast<CrtStream*>(static_cast<std::uint32_t>(crt_write_descriptor_006d3dac(
            descriptor, const_cast<const std::uint32_t*>(&character), pending)));
    }
    if (reinterpret_cast<std::uintptr_t>(stream) == pending) return saved_character & 0xffffu;
    current.flags |= 0x20u;
    return 0xffff;
}

}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/core/crt_wide_character.cpp ===
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr2003::core {

// Main 006D7144. Use the locale lock only when a writer is active.
std::int32_t __cdecl crt_wide_character_006d7144(char* output, std::uint16_t unit) {
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    const auto written = crt_wide_character_native_006d719d(output, unit);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return written;
}

}

// === src/core/crt_wide_character_native.cpp ===
namespace nr2003::core {

int locale_wide_map_api_00f9f54c;
int locale_wide_type_api_00f9f554;

// 006D5D98.
std::int32_t __cdecl map_game_view_wide_locale_006d5d98(std::uint32_t locale, std::uint32_t flags,
    const std::uint16_t* text, std::int32_t length, std::uint16_t* output,
    std::int32_t capacity, std::uint32_t codepage) {
    return legacy_crt::map_wide(locale_wide_map_api_00f9f54c, locale_codepage_00f9f3b8, locale, flags,
        reinterpret_cast<const wchar_t*>(text), length, reinterpret_cast<wchar_t*>(output), capacity, codepage);
}

// 006D64B3. The ANSI API may report a different number of types than UTF-16 units.
std::int32_t __cdecl classify_game_view_wide_span_006d64b3(std::uint32_t kind, const std::uint16_t* text,
    std::int32_t count, std::uint16_t* output, std::uint32_t codepage, std::uint32_t locale) {
    if (!locale_wide_type_api_00f9f554) {
        WORD sample;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &sample)) locale_wide_type_api_00f9f554 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &sample)) locale_wide_type_api_00f9f554 = 2;
    }
    const auto* words = reinterpret_cast<const wchar_t*>(text);
    if (locale_wide_type_api_00f9f554 == 1) return GetStringTypeW(kind, words, count, output);
    if (locale_wide_type_api_00f9f554 != 2) return 0;
    if (!codepage) codepage = locale_codepage_00f9f3b8;
    constexpr auto options = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int size = WideCharToMultiByte(codepage, options, words, count, nullptr, 0, nullptr, nullptr);
    if (!size) return 0;
    char* bytes = static_cast<char*>(std::malloc(static_cast<std::size_t>(size)));
    if (!bytes) return 0;
    auto _free_bytes = ::nr::make_scope_exit([&]() { std::free(bytes); });
    std::memset(bytes, 0, size);
    if (!WideCharToMultiByte(codepage, options, words, count, bytes, size, nullptr, nullptr)) return 0;
    WORD* types = static_cast<WORD*>(std::malloc((size + 1u) * sizeof(WORD)));
    if (!types) return 0;
    auto _free_types = ::nr::make_scope_exit([&]() { std::free(types); });
    if (!locale) locale = locale_identifier_00f9f3a8;
    types[count - 1] = types[count] = 0xffff;
    const auto mapped = GetStringTypeA(locale, kind, bytes, size, types);
    if (types[count - 1] == 0xffff || types[count] != 0xffff) return 0;
    std::memcpy(output, types, static_cast<std::uint32_t>(count) * sizeof(WORD));
    return mapped;
}

// 006D719D.
std::int32_t __cdecl crt_wide_character_native_006d719d(char* output, std::uint16_t unit) {
    if (!output) return 0;
    if (!locale_identifier_00f9f3a8) {
        if (unit <= 0xff) {
            *output = static_cast<char>(unit);
            return 1;
        }
    } else {
        const auto input = static_cast<wchar_t>(unit);
        BOOL used_default = FALSE;
        const auto written = WideCharToMultiByte(locale_codepage_00f9f3b8, WC_COMPOSITECHECK | WC_SEPCHARS,
            &input, 1, output, multibyte_width_0075d45c, nullptr, &used_default);
        if (written && !used_default) return written;
    }
    *thread_errno_006d0586() = 42;
    return -1;
}

}
