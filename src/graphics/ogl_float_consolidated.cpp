#include "ogl_float_conversion.h"

// === src/graphics/ogl_float_callbacks.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x1005aa16, 81 bytes. The caller uses only the output buffer.
void __cdecl format_ogl_float_1005aa16(const double* value, char* buffer, std::int32_t format,
                                 std::int32_t precision, std::int32_t capitals) {
    if (format == 'e' || format == 'E') format_ogl_exponential_1005a764(value, buffer, precision, capitals);
    else if (format == 'f') format_ogl_fixed_1005a887(value, buffer, precision);
    else format_ogl_general_1005a983(value, buffer, precision, capitals);
}

// rend_ogl.dll 0x1005a726, 62 bytes.
void __cdecl assign_ogl_float_1005a726(std::int32_t is_double, void* destination, const char* text) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    if (is_double != 0) {
        std::uint32_t converted[2];
        parse_ogl_double_1005fce6(converted, text);
        output[0] = converted[0];
        output[1] = converted[1];
    } else {
        parse_ogl_single_1005fd13(&text, text);
        output[0] = *reinterpret_cast<volatile std::uint32_t*>(&text);
    }
}

// rend_ogl.dll 0x1005a666, 90 bytes.
void __cdecl insert_ogl_decimal_1005a666(char* text) {
    if (lower_ogl_float_character_1005f81a(static_cast<signed char>(ogl_float_read(text))) != 'e') {
        for (;;) {
            ++text;
            const bool multibyte = ogl_multibyte_width_10072bac > 1;
            const auto character = static_cast<signed char>(ogl_float_read(text));
            const auto digit = multibyte
                ? classify_ogl_character_1005d34b(character, 4)
                : *reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const char*>(ogl_character_types_100729a0) + character * 2) & 4;
            if (digit == 0) break;
        }
    }
    const auto decimal = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
    char previous = ogl_float_read(text);
    ogl_float_byte(text) = decimal;
    ++text;
    char written;
    do {
        const auto next = ogl_float_read(text);
        ogl_float_byte(text) = previous;
        previous = next;
        written = ogl_float_read(text++);
    } while (written != 0);
}

// rend_ogl.dll 0x1005a70e, 24 bytes. Ordered comparison includes both signed zeros.
std::int32_t __cdecl sign_ogl_float_1005a70e(const double* value) {
    return *value >= 0.0;
}

}

// === src/graphics/ogl_float_trim.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x1005a6c0, 78 bytes.
void __cdecl trim_ogl_float_1005a6c0(char* text) {
    const auto decimal = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
    char current = ogl_float_read(text);
    while (current != 0 && current != decimal) current = ogl_float_read(++text);
    current = ogl_float_read(text++);
    if (current == 0) return;
    current = ogl_float_read(text);
    while (current != 0 && current != 'e' && current != 'E') current = ogl_float_read(++text);
    char* tail = text;
    do { --text; } while (ogl_float_read(text) == '0');
    if (ogl_float_read(text) == decimal) --text;
    do {
        current = ogl_float_read(tail++);
        ogl_float_byte(++text) = current;
    } while (current != 0);
}

}

// === src/graphics/ogl_float_lower.cpp ===
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {

// rend_ogl.dll 0x1005f81a, 111 bytes.
std::int32_t __cdecl lower_ogl_float_character_1005f81a(std::int32_t character) {
    if (ogl_locale_lcid_1017ab9c == 0)
        return character >= 'A' && character <= 'Z' ? character + 32 : character;
    auto* readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    const bool locked = ogl_locale_writers_10194198 != 0;
    if (locked) {
        InterlockedDecrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    const auto result = lower_ogl_character_1005f889(character);
    if (locked) unlock_ogl_locale_1005b847(19);
    else InterlockedDecrement(readers);
    return result;
}

}

// === src/graphics/ogl_float_conversion_data.cpp ===
namespace nr::graphics {
std::uint32_t ogl_decimal_point_10072bb0 = 0x2e;
const double ogl_float_zero_10067440 = 0.0;
const char ogl_exponent_template_10067448[6] = "e+000";
OglFloatDescriptor ogl_double_descriptor_10072ec8 = {{1024, -1023, 53, 11, 64, 1023}};
OglFloatDescriptor ogl_single_descriptor_10072ee0 = {{128, -127, 24, 8, 32, 127}};
}
