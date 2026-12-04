#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {

// rend_ogl.dll 100641F0..100642BF, 208 bytes. Keep both raw words across lowercase calls.
#pragma optimize("",off)
__declspec(noinline) int __cdecl compare_ogl_name_100641f0(
    const char* volatile first_home, const char* volatile second_home) {
    using U = std::uint32_t;
    auto* second = reinterpret_cast<const volatile std::uint8_t*>(second_home);
    auto* first = reinterpret_cast<const volatile std::uint8_t*>(first_home);
    if (*static_cast<const volatile U*>(&ogl_locale_lcid_1017ab9c) == 0) {
        U character = 0xff;
        while (character != 0) {
            const U right = *second++;
            const U left = *first++;
            character = right;
            if (left == right) continue;
            const U right_folded = (right + (((right - 0x41u) & 0xffu) < 0x1au ? 0x20u : 0u)) & 0xffu;
            const U left_folded = (left + (((left - 0x41u) & 0xffu) < 0x1au ? 0x20u : 0u)) & 0xffu;
            if (left_folded != right_folded) return left_folded < right_folded ? -1 : 1;
            character = left_folded;
        }
        return 0;
    }
    auto* readers = reinterpret_cast<volatile long*>(&ogl_locale_readers_1019419c);
    _InterlockedIncrement(readers);
    const bool locked = *static_cast<const volatile std::int32_t*>(&ogl_locale_writers_10194198) > 0;
    if (locked) {
        _InterlockedDecrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    U second_word = 0xff;
    U first_word = 0;
    while ((second_word & 0xffu) != 0) {
        second_word = (second_word & 0xffffff00u) | *second++;
        first_word = (first_word & 0xffffff00u) | *first++;
        if ((second_word & 0xffu) == (first_word & 0xffu)) continue;
        const U saved_second = second_word;
        first_word = static_cast<U>(lower_ogl_character_1005f889(static_cast<int>(first_word)));
        second_word = static_cast<U>(lower_ogl_character_1005f889(static_cast<int>(saved_second)));
        const U left = first_word & 0xffu;
        const U right = second_word & 0xffu;
        if (left != right) {
            second_word = left < right ? 0xffffffffu : 1u;
            break;
        }
    }
    const auto result = static_cast<int>(second_word);
    if (locked) unlock_ogl_locale_1005b847(19);
    else _InterlockedDecrement(readers);
    return result;
}
#pragma optimize("",on)

// rend_ogl.dll 1005F889..1005F953, 203 bytes. The mapper uses the public character word.
#pragma optimize("g",off)
__declspec(noinline) int __cdecl lower_ogl_character_1005f889(int volatile character_home) {
    using U = std::uint32_t;
    if (*static_cast<const volatile U*>(&ogl_locale_lcid_1017ab9c) == 0) {
        const auto character = character_home;
        return character >= 'A' && character <= 'Z' ? character + 0x20 : character;
    }
    const auto character = character_home;
    if (character < 0x100) {
        U classified;
        if (*static_cast<const volatile int*>(&ogl_multibyte_width_10072bac) > 1) {
            classified = classify_ogl_character_1005d34b(character, 1);
        } else {
            const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            classified = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(character) * 2u) & 1u;
        }
        if (classified == 0) return character;
    }
    const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
    const auto high = static_cast<std::uint8_t>(U(character) >> 8);
    const auto lead = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(high) * 2u + 1u);
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(&character_home);
    int count;
    if ((lead & 0x80u) != 0) {
        bytes[2] &= 0;
        bytes[0] = high;
        bytes[1] = static_cast<std::uint8_t>(character);
        count = 2;
    } else {
        bytes[1] &= 0;
        bytes[0] = static_cast<std::uint8_t>(character);
        count = 1;
    }
    std::uint8_t output[4];
    const auto locale = *static_cast<const volatile U*>(&ogl_locale_lcid_1017ab9c);
    const auto mapped = map_ogl_characters_10063234(locale, 0x100,
        const_cast<const char*>(reinterpret_cast<volatile char*>(&character_home)), count, output, 3, 0, 1);
    if (mapped == 0) return character;
    if (mapped == 1) return *static_cast<const volatile std::uint8_t*>(output);
    const U upper = *static_cast<const volatile std::uint8_t*>(output + 1);
    const U lower = *static_cast<const volatile std::uint8_t*>(output);
    return static_cast<int>((upper << 8) | lower);
}
#pragma optimize("",on)

}
#pragma optimize("", on)

