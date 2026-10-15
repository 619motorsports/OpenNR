#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1001e808, 93 bytes. Retain the actual locale reader/writer boundary.
std::int32_t __cdecl rts_mbtowc_1001e808(wchar_t* output, const char* input, std::uint32_t count) {
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto result = rts_mbtowc_lk_1001e865(output, input, count);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return result;
}

// rts.dll 0x1001e865, 201 bytes. Keep the native failed-conversion fallback and partial output.
std::int32_t __cdecl rts_mbtowc_lk_1001e865(wchar_t* output, const char* input, std::uint32_t count) {
    if (input == nullptr || count == 0) return 0;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (character == 0) {
        if (output != nullptr) *reinterpret_cast<volatile wchar_t*>(output) = 0;
        return 0;
    }
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        if (output != nullptr) *reinterpret_cast<volatile wchar_t*>(output) = character;
        return 1;
    }
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + character * 2 + 1) & 0x80) != 0) {
        auto width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) goto failed;
            const auto converted = MultiByteToWideChar(rts_locale_codepage, 9, input, width, output, output ? 1 : 0);
            width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
            if (converted != 0) return width;
        }
        if (static_cast<std::uint32_t>(width) <= count &&
                *reinterpret_cast<const volatile std::uint8_t*>(input + 1) != 0) return width;
    } else if (MultiByteToWideChar(rts_locale_codepage, 9, input, 1, output, output ? 1 : 0) != 0) {
        return 1;
    }
failed:
    *rts_errno() = 42;
    return -1;
}

}
