#include "crt_float_entries.h"

namespace nr2003::core {

// Main 006CBC69 inserts the locale separator before the suffix.
void __cdecl crt_float_decimal_006cbc69(char* text) {
    if (lower_char_006c6254(static_cast<std::int8_t>(*text)) != 'e') {
        bool is_digit;
        do {
            const auto byte = static_cast<std::int8_t>(*++text);
            is_digit = multibyte_width_0075d45c > 1
                ? (classify_character_006cbb7b(byte, 4) != 0)
                : ((ctype_table_0075d250[byte] & 4) != 0);
        } while (is_digit);
    }
    const char decimal = crt_decimal_point_0075d460;
    char next = *text;
    *text++ = decimal;
    char current;
    do {
        current = next;
        next = *static_cast<const volatile char*>(text);
        *text++ = current;
    } while (current);
}

}

