#include "crt_scan.h"
#include "../graphics/startup_graphics_options.h"

#include <cassert>
#include <cstring>
#include <initializer_list>
#include <xmmintrin.h>

namespace nr2003::core {

void check_crt_scan() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    const auto saved_width = multibyte_width_0075d45c;
    const auto saved_table = ctype_table_0075d250;
    const auto saved_locale = locale_identifier_00f9f3a8;
    const auto saved_decimal = crt_decimal_point_0075d460;
    CrtFloatEntry saved_entries[6];
    std::memcpy(saved_entries, crt_float_entries_0075d468, sizeof(saved_entries));
    multibyte_width_0075d45c = 1;
    ctype_table_0075d250 = default_ctype_0075d258 + 1;
    locale_identifier_00f9f3a8 = 0;
    crt_decimal_point_0075d460 = '.';
    crt_install_float_entries_006c4e7a();
    std::int32_t first = 19, second = 23, consumed = -1;
    assert(scan_006c4ac9(" -12 34", "%d %d%n", &first, &second, &consumed) == 2);
    assert(first == -12 && second == 34 && consumed == 7);
    assert(scan_006c4ac9("abc", "%d", &first) == 0 && first == -12);
    assert(scan_006c4ac9("", "%d", &first) == -1 && first == -12);
    assert(scan_006c4ac9("1234", "%2d%n%2d", &first, &consumed, &second) == 2);
    assert(first == 12 && second == 34 && consumed == 2);
    assert(scan_006c4ac9("x", "%0d", &first) == 0 && first == 12);
    assert(scan_006c4ac9("0xff 077 42", "%i%i%i", &first, &second, &consumed) == 3);
    assert(first == 255 && second == 63 && consumed == 42);
    assert(scan_006c4ac9("0x10", "%p%n", &first, &consumed) == 1 && first == 0 && consumed == 1);
    assert(scan_006c4ac9("4294967296", "%u", &first) == 1 && first == 0);
    std::int64_t wide = -1;
    assert(scan_006c4ac9("-9223372036854775808", "%I64d", &wide) == 1 && wide == INT64_MIN);
    assert(scan_006c4ac9("ffffffffffffffff", "%I64x", &wide) == 1 && wide == -1);
    assert(scan_006c4ac9("12", "%d%I64n", &first, &wide) == 1 && first == 12 && wide == -1);
    assert(scan_006c4ac9("12 ", "%d%I64n", &first, &wide) == 1 && first == 12 && wide == 0);
    struct GuardedShort { std::uint16_t before, value, after; } narrow{0x1234, 0, 0x5678};
    assert(scan_006c4ac9("65535", "%hd", &narrow.value) == 1 && narrow.value == 0xffff);
    assert(narrow.before == 0x1234 && narrow.after == 0x5678);
    char text[12];
    std::memset(text, 0x55, sizeof(text));
    assert(scan_006c4ac9(" hello next", "%5s", text + 1) == 1 && std::strcmp(text + 1, "hello") == 0);
    assert(text[0] == 0x55 && text[7] == 0x55);
    assert(scan_006c4ac9("ab z", "%*2c %c", text) == 1 && text[0] == 'z');
    assert(scan_006c4ac9("cabZ", "%[c-a]%c", text, text + 8) == 2 && std::strcmp(text, "cab") == 0 && text[8] == 'Z');
    assert(scan_006c4ac9("]x!", "%[]x]%c", text, text + 8) == 2 && std::strcmp(text, "]x") == 0 && text[8] == '!');
    assert(scan_006c4ac9("abc,rest", "%[^,]", text) == 1 && std::strcmp(text, "abc") == 0);
    assert(scan_006c4ac9("skip 9", "%*s%d", &first) == 1 && first == 9);
    wchar_t wide_text[8]{};
    assert(scan_006c4ac9("AB", "%S", wide_text) == 1 && wide_text[0] == L'A' && wide_text[1] == L'B' && wide_text[2] == 0);
    float number;
    double double_number;
    assert(scan_006c4ac9("-1.25e2 0.5", "%f%lf", &number, &double_number) == 2 && number == -125 && double_number == 0.5);
    assert(scan_006c4ac9("%7", "%%%d", &first) == 1 && first == 7);
    for (const std::uint8_t shift : {std::uint8_t(0), std::uint8_t(31), std::uint8_t(32), std::uint8_t(63), std::uint8_t(64)})
        assert(crt_scan_shift_left(0x123456789abcdef0ULL, shift) == (shift < 64 ? 0x123456789abcdef0ULL << shift : 0));
    const std::uint64_t shift_values[] = {0x123456789abcdef0ULL, 0x923456789abcdef0ULL};
    for (const auto value : shift_values) {
        const auto signed_value = static_cast<std::int64_t>(value);
        for (const std::uint8_t shift : {std::uint8_t(0), std::uint8_t(1), std::uint8_t(31),
                std::uint8_t(32), std::uint8_t(63), std::uint8_t(64), std::uint8_t(255)}) {
            const auto expected = shift < 64
                ? static_cast<std::uint64_t>(signed_value >> shift)
                : (signed_value < 0 ? ~std::uint64_t{0} : 0);
            assert(crt_scan_shift_right(value, shift) == expected);
        }
    }
    nr2003::graphics::ProfileSingleValueBool profile{};
    std::uint8_t value = 255;
    profile.destination = &value;
    profile.default_value = 7;
    char zero[] = "0", negative[] = "-2", invalid[] = "bad";
    nr2003::graphics::bool_profile_SetValue_00401250(&profile, nullptr, zero, 1);
    assert(value == 0 && profile.parsed_value == 0);
    nr2003::graphics::bool_profile_SetValue_00401250(&profile, nullptr, negative, 0);
    assert(value == 1 && profile.parsed_value == 0);
    nr2003::graphics::bool_profile_SetValue_00401250(&profile, nullptr, invalid, 1);
    assert(value == 7 && profile.parsed_value == 7);
    multibyte_width_0075d45c = saved_width;
    ctype_table_0075d250 = saved_table;
    locale_identifier_00f9f3a8 = saved_locale;
    crt_decimal_point_0075d460 = saved_decimal;
    std::memcpy(crt_float_entries_0075d468, saved_entries, sizeof(saved_entries));
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

}
