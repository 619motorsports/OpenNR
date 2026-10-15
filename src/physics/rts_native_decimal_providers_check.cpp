#include "rts_native_float_binary.h"

namespace nr::physics {

bool check_rts_native_decimal_providers() {
    struct ParseCase {
        const char* text;
        std::uint32_t end_offset;
        std::int32_t status;
        RtsWord96 expected;
        std::int32_t keep = 1, default_exponent = 0, default_fraction = 0, implicit_exponent = 0;
    };
    const ParseCase parses[] = {
        {"", 0, 4, {{0, 0, 0}}}, {"x", 0, 4, {{0, 0, 0}}},
        {" \t\n\rx", 4, 4, {{0, 0, 0}}}, {" \t-x", 0, 4, {{0, 0, 0x80000000}}},
        {"-", 0, 4, {{0, 0, 0x80000000}}}, {".", 0, 4, {{0, 0, 0}}},
        {".x", 0, 4, {{0, 0, 0}}}, {"-.x", 0, 4, {{0, 0, 0x80000000}}},
        {"0", 1, 0, {{0, 0, 0}}}, {"-0", 2, 0, {{0, 0, 0x80000000}}},
        {"0001x", 4, 0, {{0, 0, 0x3fff8000}}}, {"1", 1, 0, {{0, 0, 0x3fff8000}}},
        {"1.5", 3, 0, {{0, 0, 0x3fffc000}}}, {"0.5", 3, 0, {{0, 0, 0x3ffe8000}}},
        {".5", 2, 0, {{0, 0, 0x3ffe8000}}}, {"1.", 2, 0, {{0, 0, 0x3fff8000}}},
        {"12.5", 4, 0, {{0, 0, 0x4002c800}}}, {"125e-1", 6, 0, {{0, 0, 0x4002c800}}},
        {"1e+", 1, 0, {{0, 0, 0x3fff8000}}}, {"1e-x", 1, 0, {{0, 0, 0x3fff8000}}},
        {"1D2x", 3, 0, {{0, 0, 0x4005c800}}},
        {"1d-2x", 4, 0, {{0xd70a3d71, 0x0a3d70a3, 0x3ff8a3d7}}},
        {"1e5000", 6, 0, {{0, 0, 0x7fff8000}}}, {"1e-5000", 7, 0, {{0, 0, 0}}},
        {"1e5201", 6, 2, {{0, 0, 0x7fff8000}}}, {"1e-5201", 7, 1, {{0, 0, 0}}},
        {"1e99999x", 7, 2, {{0, 0, 0x7fff8000}}}, {"1e-99999x", 8, 1, {{0, 0, 0}}},
        {"1e000x", 5, 0, {{0, 0, 0x3fff8000}}}, {"0e99999x", 7, 0, {{0, 0, 0}}},
        {"1+2x", 1, 0, {{0, 0, 0x3fff8000}}},
        {"1+2x", 3, 0, {{0, 0, 0x4005c800}}, 1, 0, 0, 1},
        {"1-2x", 3, 0, {{0xd70a3d71, 0x0a3d70a3, 0x3ff8a3d7}}, 1, 0, 0, 1},
        {"1+x", 1, 0, {{0, 0, 0x3fff8000}}, 1, 0, 0, 1},
        {"1", 1, 0, {{0, 0, 0x4002a000}}, 1, 2, 1},
        {"1e0", 3, 0, {{0xcccccccd, 0xcccccccc, 0x3ffbcccc}}, 1, 2, 1},
        {"1.", 2, 0, {{0, 0, 0x4005c800}}, 1, 2, 1},
        {"1\xff", 1, 0, {{0, 0, 0x3fff8000}}}, {"\v1", 0, 4, {{0, 0, 0}}},
        {"1000000000000000000000065", 25, 0, {{0xa1000046, 0x1bcecced, 0x404ed3c2}}},
        {"1000000000000000000000060", 25, 0, {{0xa1000046, 0x1bcecced, 0x404ed3c2}}},
        {"1000000000000000000000099", 25, 0, {{0xa1000064, 0x1bcecced, 0x404ed3c2}}},
        {"1234567890", 10, 0, {{0, 0x05a40000, 0x401d932c}}, 0}
    };
    const auto saved_width = rts_profile_multibyte_width_1002c83c;
    const auto saved_point = rts_decimal_point_1002c840;
    const auto saved_table = rts_profile_character_pointer_1002c630;
    bool passed = true;
    rts_decimal_point_1002c840 = '.';
    for (int width = 1; width != 3; ++width) {
        rts_profile_multibyte_width_1002c83c = width;
        for (const auto& test : parses) {
            std::uint8_t source[64];
            std::uint8_t original[64];
            for (auto& byte : source) byte = 0x5a;
            unsigned length = 0;
            do { source[length + 4] = static_cast<std::uint8_t>(test.text[length]); } while (test.text[length++] != 0);
            for (unsigned i = 0; i != 64; ++i) original[i] = source[i];
            struct { std::uint32_t before; RtsWord96 value; std::uint32_t after; } got{
                0xa55aa55a, {{0xcccccccc, 0xcccccccc, 0xcccccccc}}, 0x5aa55aa5};
            const char* end = nullptr;
            const auto status = rts_strgtold12_10022243(reinterpret_cast<RtsExtended12*>(&got.value), &end,
                reinterpret_cast<const char*>(source + 4), test.keep, test.default_exponent,
                test.default_fraction, test.implicit_exponent);
            passed = passed && status == test.status && end == reinterpret_cast<const char*>(source + 4 + test.end_offset) &&
                got.before == 0xa55aa55a && got.after == 0x5aa55aa5;
            for (unsigned i = 0; i != 3; ++i) passed = passed && got.value.words[i] == test.expected.words[i];
            for (unsigned i = 0; i != 64; ++i) passed = passed && source[i] == original[i];
        }
    }
    rts_decimal_point_1002c840 = ',';
    RtsWord96 comma;
    const char comma_text[] = "1,5x";
    const char* comma_end;
    passed = rts_strgtold12_10022243(reinterpret_cast<RtsExtended12*>(&comma), &comma_end,
        comma_text, 1, 0, 0, 0) == 0 && passed;
    passed = passed && comma_end == comma_text + 3 && comma.words[0] == 0 &&
        comma.words[1] == 0 && comma.words[2] == 0x3fffc000;
    rts_profile_multibyte_width_1002c83c = saved_width;
    rts_decimal_point_1002c840 = saved_point;
    passed = passed && rts_profile_character_pointer_1002c630 == saved_table;

    struct FormatCase {
        RtsExtended10 input;
        std::int32_t precision, mode, status;
        std::int16_t point;
        char sign;
        const char* digits;
        std::uint8_t touched;
    };
    const FormatCase formats[] = {
        {{0, 0, 0}, 17, 0, 1, 0, ' ', "0", 2},
        {{0, 0, 0x8000}, 17, 0, 1, 0, ' ', "0", 2},
        {{0, 0x80000000, 0x3fff}, 17, 0, 1, 1, ' ', "1", 18},
        {{0, 0xc0000000, 0x3fff}, 17, 0, 1, 1, ' ', "15", 18},
        {{0, 0xc8000000, 0x4002}, 17, 0, 1, 2, ' ', "125", 18},
        {{0, 0xf9c00000, 0x4008}, 2, 0, 1, 4, ' ', "1", 3},
        {{0, 0x9c400000, 0x4009}, 2, 0, 1, 4, ' ', "13", 3},
        {{0, 0x80000000, 0x3fff}, 0, 0, 1, 0, ' ', "0", 2},
        {{0, 0xc0000000, 0x3fff}, 1, 0, 1, 1, ' ', "2", 2},
        {{0, 0x80000000, 0x3ffc}, 2, 0, 1, 0, ' ', "13", 3},
        {{0, 0x80000000, 0x403f}, 21, 0, 1, 20, ' ', "18446744073709551616", 22},
        {{0, 0x80000000, 0x3bcd}, 17, 0, 1, -323, ' ', "49406564584124654", 18},
        {{0xfffff800, 0xffffffff, 0x43fe}, 17, 0, 1, 309, ' ', "17976931348623157", 18},
        {{0, 0x80000000, 0x7fff}, 17, 0, 0, 1, ' ', "1#INF", 6},
        {{0, 0x80000000, 0xffff}, 17, 0, 0, 1, '-', "1#INF", 6},
        {{0, 0xc0000000, 0x7fff}, 17, 0, 0, 1, ' ', "1#QNAN", 7},
        {{0, 0xc0000000, 0xffff}, 17, 0, 0, 1, '-', "1#IND", 6},
        {{1, 0x80000000, 0x7fff}, 17, 0, 0, 1, ' ', "1#SNAN", 7},
        {{1, 0xc0000000, 0xffff}, 17, 0, 0, 1, '-', "1#QNAN", 7},
        {{0, 0xc8000000, 0x4002}, 1, 1, 1, 2, ' ', "125", 4},
        {{0, 0x80000000, 0x3ffc}, 0, 1, 1, 0, ' ', "0", 2},
        {{0, 0x9c400000, 0x4009}, -2, 1, 1, 4, ' ', "13", 3}
    };
    for (const auto& test : formats) {
        struct { std::uint32_t before; RtsDecimalDigits value; std::uint32_t after; } got;
        got.before = 0xa55aa55a;
        got.after = 0x5aa55aa5;
        for (auto& byte : reinterpret_cast<std::uint8_t(&)[28]>(got.value)) byte = 0xa5;
        const auto status = rts_ldtoa_10022750(test.input, test.precision, test.mode, &got.value);
        unsigned count = 0;
        while (test.digits[count] != 0) ++count;
        passed = passed && status == test.status && got.value.decimal_point == test.point && got.value.sign == test.sign &&
            got.value.digit_count == count && got.before == 0xa55aa55a && got.after == 0x5aa55aa5;
        for (unsigned i = 0; i <= count; ++i) passed = passed && got.value.digits[i] == test.digits[i];
        for (unsigned i = test.touched; i != 24; ++i) passed = passed && static_cast<std::uint8_t>(got.value.digits[i]) == 0xa5;
    }
    return passed;
}

}
