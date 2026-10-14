#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D6678..006D66D4, recovered mbtowc locale boundary.
std::int32_t __cdecl crt_multibyte_character_006d6678(wchar_t* output, const char* input, std::uint32_t count) {
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    const auto result = crt_multibyte_character_native_006d66d5(output, input, count);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return result;
}

// NR2003.exe 006D66D5..006D679D, recovered _mbtowc_lk.
std::int32_t __cdecl crt_multibyte_character_native_006d66d5(wchar_t* output, const char* input, std::uint32_t count) {
    if (input == nullptr || count == 0) return 0;
    const auto character = static_cast<std::uint8_t>(*input);
    if (character == 0) {
        if (output != nullptr) *output = 0;
        return 0;
    }
    if (locale_identifier_00f9f3a8 == 0) {
        if (output != nullptr) *output = character;
        return 1;
    }
    if ((ctype_table_0075d250[character] & 0x8000) != 0) {
        auto width = multibyte_width_0075d45c;
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) goto failed;
            const auto converted = MultiByteToWideChar(locale_codepage_00f9f3b8, 9, input, width, output, output ? 1 : 0);
            width = multibyte_width_0075d45c;
            if (converted != 0) return width;
        }
        if (std::uint32_t(width) <= count && input[1] != 0) return width;
    } else if (MultiByteToWideChar(locale_codepage_00f9f3b8, 9, input, 1, output, output ? 1 : 0) != 0) {
        return 1;
    }
failed:
    *thread_errno_006d0586() = 42;
    return -1;
}

}
