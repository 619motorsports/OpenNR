#include "crt_locale.h"

namespace nr2003::core {

std::int32_t __cdecl lower_char_006c6254(std::int32_t value) {
    if (locale_identifier_00f9f3a8 == 0) return value >= 'A' && value <= 'Z' ? value + 32 : value;
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    value = locale_lower_006c62c3(value);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return value;
}

std::int32_t __cdecl locale_lower_006c62c3(std::int32_t value) {
    if (locale_identifier_00f9f3a8 == 0) return value >= 'A' && value <= 'Z' ? value + 32 : value;
    if (value < 256) {
        std::uint32_t uppercase;
        if (multibyte_width_0075d45c <= 1) {
            const auto address = reinterpret_cast<std::uintptr_t>(ctype_table_0075d250)
                + static_cast<std::uint32_t>(value) * 2;
            uppercase = *reinterpret_cast<const std::uint8_t*>(address) & 1;
        } else {
            uppercase = classify_character_006cbb7b(value, 1);
        }
        if (uppercase == 0) return value;
    }
    char encoded[4];
    const auto high = (static_cast<std::uint32_t>(value) >> 8) & 0xFF;
    const auto type = ctype_table_0075d250[high];
    std::int32_t count;
    if ((type & 0x8000) != 0) {
        encoded[0] = static_cast<char>(high);
        encoded[1] = static_cast<char>(value);
        encoded[2] = 0;
        count = 2;
    } else {
        encoded[0] = static_cast<char>(value);
        encoded[1] = 0;
        count = 1;
    }
    std::uint8_t output[4];
    const auto result = locale_map_006d02c4(locale_identifier_00f9f3a8, 0x100, encoded, count, output, 3, 0, 1);
    if (result == 0) return value;
    if (result == 1) return output[0];
    return (static_cast<std::uint32_t>(output[1]) << 8) | output[0];
}

}
