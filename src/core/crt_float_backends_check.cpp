#include "crt_float_backends.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_float_backends() {
    struct Digits { std::int32_t sign, position; std::uint32_t status; const char* text; };
    static_assert(sizeof(Digits) == 16 && offsetof(Digits, text) == 12);
    struct RoundCase { const char* text; int count; const char* expected; int carry; };
    const RoundCase cases[] = {
        {"12345", 3, "123", 0}, {"12355", 3, "124", 0},
        {"999", 2, "100", 1}, {"1", 3, "100", 0},
        {"500", 0, "1", 1}, {"499", 0, "", 0}, {"123", -1, "", 0}
    };
    for (const auto& item : cases) {
        Digits digits{0, 3, 17, item.text};
        char buffer[64];
        std::memset(buffer, '!', sizeof(buffer));
        crt_round_float_digits_006d6f89(buffer + 1, item.count, &digits);
        assert(std::strcmp(buffer + 1, item.expected) == 0);
        assert(digits.position == 3 + item.carry && digits.sign == 0 && digits.status == 17 && digits.text == item.text);
        assert(buffer[0] == '!' && buffer[63] == '!');
    }
    char text[64]{};
    Digits fixed{0, 2, 0, "123456"};
    crt_round_float_digits_006d6f89(text, 5, &fixed);
    crt_write_float_fixed_006cbedf(text, 3, &fixed, 0);
    assert(std::strcmp(text, "12.346") == 0);
    std::memset(text, 0, sizeof(text));
    Digits exponential{0, 3, 0, "12345"};
    crt_round_float_digits_006d6f89(text + 1, 3, &exponential);
    crt_write_float_exponent_006cbdc8(text, 2, 1, &exponential, 0);
    assert(std::strcmp(text, "1.23E+002") == 0);
    struct BinaryCase { std::uint64_t input, expected_double; std::uint32_t expected_float; };
    const BinaryCase values[] = {
        {0, 0, 0}, {0x8000000000000000ULL, 0, 0},
        {0x3FF0000000000000ULL, 0x3FF0000000000000ULL, 0x3F800000},
        {0xBFF0000000000000ULL, 0xBFF0000000000000ULL, 0xBF800000},
        {0x401A000000000000ULL, 0x401A000000000000ULL, 0x40D00000}
    };
    for (const auto& item : values) {
        double input;
        std::memcpy(&input, &item.input, 8);
        unsigned char original[12];
        std::memset(original, 0x5A, sizeof(original));
        crt_double_to_extended_006d705c(original, &input);
        assert(original[10] == 0x5A && original[11] == 0x5A);
        unsigned char extended[12]{};
        std::memcpy(extended + 2, original, 10);
        double output = 0;
        float single = 0;
        assert(crt_extended_to_double_006d6e5b(extended, &output) == 0);
        assert(crt_extended_to_float_006d6e71(extended, &single) == 0);
        std::uint64_t double_bits;
        std::uint32_t single_bits;
        std::memcpy(&double_bits, &output, 8);
        std::memcpy(&single_bits, &single, 4);
        assert(double_bits == item.expected_double && single_bits == item.expected_float);
    }
}

}
