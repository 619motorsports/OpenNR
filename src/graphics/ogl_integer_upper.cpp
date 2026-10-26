#include "ogl_integer_runtime.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {

// rend_ogl.dll 10063FDE..1006404C, 111 bytes. Publish the result before releasing readers or the lock.
#pragma optimize("g",off)
__declspec(noinline) int __cdecl upper_ogl_character_10063fde(int volatile character_home) {
    if (*static_cast<const volatile std::uint32_t*>(&ogl_locale_lcid_1017ab9c) == 0) {
        const auto character = character_home;
        return character >= 'a' && character <= 'z' ? character - 0x20 : character;
    }
    auto* readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    const bool locked = *static_cast<const volatile std::int32_t*>(&ogl_locale_writers_10194198) != 0;
    auto volatile decrement = &InterlockedDecrement;
    if (locked) {
        decrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    character_home = upper_ogl_character_private_1006404d(character_home);
    if (locked) unlock_ogl_locale_1005b847(19);
    else decrement(readers);
    return character_home;
}

// rend_ogl.dll 1006404D..10064118, 204 bytes. The mapper consumes the actual public character word.
__declspec(noinline) int __cdecl upper_ogl_character_private_1006404d(int volatile character_home) {
    using U = std::uint32_t;
    if (*static_cast<const volatile U*>(&ogl_locale_lcid_1017ab9c) == 0) {
        const auto character = character_home;
        return character >= 'a' && character <= 'z' ? character - 0x20 : character;
    }
    const auto character = character_home;
    if (character < 0x100) {
        U classified;
        if (*static_cast<const volatile int*>(&ogl_multibyte_width_10072bac) > 1) {
            classified = classify_ogl_character_1005d34b(character, 2);
        } else {
            const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
            classified = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(character) * 2u) & 2u;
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
    const auto mapped = map_ogl_characters_10063234(locale, 0x200,
        const_cast<const char*>(reinterpret_cast<volatile char*>(&character_home)), count, output, 3, 0, 1);
    if (mapped == 0) return character;
    if (mapped == 1) return *static_cast<const volatile std::uint8_t*>(output);
    const U upper = *static_cast<const volatile std::uint8_t*>(output + 1);
    const U lower = *static_cast<const volatile std::uint8_t*>(output);
    return static_cast<int>((upper << 8) | lower);
}
#pragma optimize("",on)

}
