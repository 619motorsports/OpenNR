#include "crt_float_entries.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_float_entries() {
    assert(crt_decimal_point_0075d460 == '.' && multibyte_width_0075d45c == 1);
    struct TextCase { const char* input; const char* expected; };
    const TextCase trims[] = {
        {"1.2300", "1.23"}, {"1.000", "1"}, {"0.000", "0"},
        {"-1.2300e+04", "-1.23e+04"}, {"1.2300E-02", "1.23E-02"},
        {"1.e+03", "1e+03"}, {"123", "123"}, {"", ""}
    };
    for (const auto& item : trims) {
        char buffer[64];
        std::memset(buffer, 0x5A, sizeof(buffer));
        std::strcpy(buffer + 1, item.input);
        crt_float_output_006cbcc3(buffer + 1);
        assert(std::strcmp(buffer + 1, item.expected) == 0);
        assert(buffer[0] == 0x5A && buffer[63] == 0x5A);
    }
    const TextCase inserts[] = {
        {"123e+04", "123.e+04"}, {"-123E+04", "-123.E+04"},
        {"e+00", ".e+00"}, {"E-02", ".E-02"}, {"123", "123."}
    };
    for (const auto& item : inserts) {
        char buffer[64];
        std::memset(buffer, 0x5A, sizeof(buffer));
        std::strcpy(buffer + 1, item.input);
        crt_float_decimal_006cbc69(buffer + 1);
        assert(std::strcmp(buffer + 1, item.expected) == 0);
        assert(buffer[0] == 0x5A && buffer[63] == 0x5A);
    }
    alignas(4) unsigned char saved_fpu[108];
    __asm {
        lea eax, saved_fpu
        fnsave [eax]
    }
    const std::uint64_t bits[] = {
        0, 0x8000000000000000ULL, 0x3FF0000000000000ULL,
        0xBFF0000000000000ULL, 0x7FF0000000000000ULL,
        0xFFF0000000000000ULL, 0x7FF8000000000000ULL
    };
    const std::int32_t expected[] = {1, 1, 1, 0, 1, 0, 0};
    for (unsigned i = 0; i < 7; ++i) {
        double value;
        std::memcpy(&value, &bits[i], sizeof(value));
        assert(crt_float_adjust_006cbd11(&value) == expected[i]);
    }
    __asm {
        lea eax, saved_fpu
        frstor [eax]
    }
}

}
