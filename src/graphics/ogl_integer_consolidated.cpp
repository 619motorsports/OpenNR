#include "../platform/msvc_alias.h"
#include "ogl_integer_runtime.h"

// === src/graphics/ogl_integer_parse.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10062FA6..100631AA, 517 bytes. Radix, flags and end remain live public words.
#pragma optimize("g",off)
__declspec(noinline) std::int32_t __cdecl parse_ogl_integer_core_10062fa6(
    const char* volatile text_home, char** volatile end_home,
    int volatile radix_home, std::uint32_t volatile flags_home) {
    using U = std::uint32_t;
    const U input = reinterpret_cast<U>(text_home);
    auto byte = *reinterpret_cast<const volatile std::uint8_t*>(input);
    U next = input + 1u;
    U value = 0;
    for (;;) {
        U classified;
        if (*static_cast<volatile int*>(&ogl_multibyte_width_10072bac) > 1) {
            classified = classify_ogl_character_1005d34b(byte, 8);
        } else {
            const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            classified = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(byte) * 2u) & 8u;
        }
        if (classified == 0) break;
        byte = *reinterpret_cast<const volatile std::uint8_t*>(next);
        ++next;
    }
    if (byte == '-') flags_home |= 2u;
    else if (byte != '+') goto radix;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(next);
    ++next;
radix:
    const auto radix = radix_home;
    if (radix < 0 || radix == 1 || radix > 36) {
        auto* output = end_home;
        if (output) *reinterpret_cast<volatile U*>(output) = input;
        return 0;
    }
    if (radix == 0) {
        if (byte != '0') {
            radix_home = 10;
            goto digits;
        }
        const auto following = *reinterpret_cast<const volatile std::uint8_t*>(next);
        if (following != 'x' && following != 'X') {
            radix_home = 8;
            goto digits;
        }
        radix_home = 16;
    }
    if (radix_home == 16 && byte == '0') {
        const auto following = *reinterpret_cast<const volatile std::uint8_t*>(next);
        if (following == 'x' || following == 'X') {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(next + 1u);
            next += 2u;
        }
    }
digits:
    const U cutoff = 0xffffffffu / static_cast<U>(radix_home);
    for (;;) {
        U classified;
        U digit;
        if (*static_cast<volatile int*>(&ogl_multibyte_width_10072bac) > 1) {
            classified = classify_ogl_character_1005d34b(byte, 4);
        } else {
            const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            classified = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(byte) * 2u) & 4u;
        }
        if (classified != 0) {
            digit = static_cast<U>(static_cast<std::int32_t>(static_cast<std::int8_t>(byte))) - 0x30u;
        } else {
            if (*static_cast<volatile int*>(&ogl_multibyte_width_10072bac) > 1) {
                classified = classify_ogl_character_1005d34b(byte, 0x103);
            } else {
                const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
                classified = *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<U>(table) + U(byte) * 2u) & 0x103u;
            }
            if (classified == 0) break;
            digit = static_cast<U>(upper_ogl_character_10063fde(static_cast<std::int8_t>(byte))) - 0x37u;
        }
        if (digit >= static_cast<U>(radix_home)) break;
        const U previous = value;
        flags_home |= 8u;
        if (previous > cutoff || (previous == cutoff && digit > 0xffffffffu % static_cast<U>(radix_home))) {
            flags_home |= 4u;
        } else {
            value = previous * static_cast<U>(radix_home) + digit;
        }
        const U address = next;
        ++next;
        byte = *reinterpret_cast<const volatile std::uint8_t*>(address);
    }
    const U flags = flags_home;
    --next;
    auto* output = end_home;
    if ((flags & 8u) == 0) {
        if (output) next = reinterpret_cast<U>(text_home);
        value = 0;
    } else if ((flags & 4u) != 0 || ((flags & 1u) == 0
        && (((flags & 2u) != 0 && value > 0x80000000u)
            || ((flags & 2u) == 0 && value > 0x7fffffffu)))) {
        auto* error = ogl_error_pointer_100626b5();
        const U unsigned_result = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home) & 1u;
        *static_cast<volatile std::int32_t*>(error) = 0x22;
        if (unsigned_result != 0) value = 0xffffffffu;
        else value = (flags_home & 2u) != 0 ? 0x80000000u : 0x7fffffffu;
    }
    if (output) *reinterpret_cast<volatile U*>(output) = next;
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&flags_home) & 2u) != 0) value = 0u - value;
    return static_cast<std::int32_t>(value);
}
#pragma optimize("",on)

}
#pragma optimize("", on)

// === src/graphics/ogl_integer_error.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100626B5..100626BD, 9 bytes. Use the genuine module TLS producer.
__declspec(noinline) std::int32_t* __cdecl ogl_error_pointer_100626b5() {
    return reinterpret_cast<std::int32_t*>(
        reinterpret_cast<std::uintptr_t>(get_ogl_thread_state_1005ed6f()) + 8u);
}

}

// === src/graphics/ogl_integer_state.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x100729a8, EOF followed by all 256 original byte-code entries.
unsigned short ogl_character_table_100729a8[257] = {
    0x0000, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0020, 0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0020,
    0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0048, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084,
    0x0084, 0x0084, 0x0084, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0020, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000
};
const unsigned short* ogl_character_types_100729a0 = ogl_character_table_100729a8 + 1;
std::int32_t ogl_multibyte_width_10072bac = 1;

// Two independent original loader-zero DWORD fields, without a locale object.
std::int32_t ogl_locale_writers_10194198 = 0;
std::int32_t ogl_locale_readers_1019419c = 0;

NR_ASSERT_LAYOUT_32((sizeof(ogl_character_table_100729a8) == 514), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_character_types_100729a0) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_multibyte_width_10072bac) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_locale_writers_10194198) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_locale_readers_1019419c) == 4), "");

}
