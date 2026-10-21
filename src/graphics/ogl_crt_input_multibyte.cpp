#include "ogl_crt_input.h"
#include "ogl_integer_runtime.h"
#include "ogl_text_wrappers.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {
// rend_ogl.dll 10062261..100622BD. Capture the decrement provider after incrementing.
std::int32_t __cdecl ogl_scan_multibyte_10062261(wchar_t* output, const char* input, std::uint32_t count) {
    auto* const readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    auto volatile decrement = &InterlockedDecrement;
    const bool locked = *reinterpret_cast<const volatile std::int32_t*>(&ogl_locale_writers_10194198) != 0;
    if (locked) {
        decrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    const auto result = ogl_scan_multibyte_lk_100622be(output, input, count);
    if (locked) unlock_ogl_locale_1005b847(19);
    else decrement(readers);
    return result;
}

// rend_ogl.dll 100622BE..10062386. Retain the native failed-conversion fallback.
std::int32_t __cdecl ogl_scan_multibyte_lk_100622be(wchar_t* output, const char* input, std::uint32_t count) {
    if (!input || !count) return 0;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (!character) {
        if (output) *reinterpret_cast<volatile wchar_t*>(output) = 0;
        return 0;
    }
    if (*reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_lcid_1017ab9c) == 0) {
        if (output) *reinterpret_cast<volatile wchar_t*>(output) = character;
        return 1;
    }
    const auto* const table = ogl_character_types_100729a0;
    const auto lead_high = *(reinterpret_cast<const volatile std::uint8_t*>(table + character) + 1);
    if (!(lead_high & 0x80u)) {
        const auto codepage = *reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_codepage_1017abac);
        if (MultiByteToWideChar(codepage, 9, input, 1, output, output ? 1 : 0)) return 1;
    } else {
        auto width = *reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac);
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) {
                *ogl_error_pointer_100626b5() = 42;
                return -1;
            }
            const auto codepage = *reinterpret_cast<const volatile std::uint32_t*>(&ogl_locale_codepage_1017abac);
            const auto result = MultiByteToWideChar(codepage, 9, input, width, output, output ? 1 : 0);
            width = *reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac);
            if (result) return width;
        }
        if (count >= static_cast<std::uint32_t>(width) &&
            *reinterpret_cast<const volatile std::uint8_t*>(input + 1) != 0) return width;
    }
    *ogl_error_pointer_100626b5() = 42;
    return -1;
}
}
