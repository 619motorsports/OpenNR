#include "rts_native_float_conversion.h"

namespace nr::physics {

bool check_rts_native_cropzeros() {
    struct Case { const char* input; const char* expected; std::uint32_t decimal; };
    const Case cases[] = {
        {"", "", 0x2e}, {"123", "123", 0x2e}, {"123e+000", "123e+000", 0x2e},
        {"1.", "1", 0x2e}, {"1.000", "1", 0x2e}, {"1.2300", "1.23", 0x2e},
        {"1.234", "1.234", 0x2e}, {"0.000e+000", "0e+000", 0x2e},
        {"-1.200E-003", "-1.2E-003", 0x2e}, {".000", "", 0x2e},
        {"1.000x", "1.000x", 0x2e}, {"1,2300e+004", "1,23e+004", 0x7654322c}
    };
    const auto saved = rts_decimal_point_1002c840;
    bool passed = true;
    for (const auto& test : cases) {
        char actual[48], expected[48];
        for (std::uint32_t i = 0; i != 48; ++i) actual[i] = expected[i] = static_cast<char>(0xa5);
        std::uint32_t i = 0;
        do { actual[8 + i] = expected[8 + i] = test.input[i]; } while (test.input[i++] != 0);
        i = 0;
        do { expected[8 + i] = test.expected[i]; } while (test.expected[i++] != 0);
        rts_decimal_point_1002c840 = test.decimal;
        rts_cropzeros_10019f73(actual + 8);
        for (i = 0; i != 48; ++i) if (actual[i] != expected[i]) passed = false;
        if (rts_decimal_point_1002c840 != test.decimal) passed = false;
    }
    rts_decimal_point_1002c840 = saved;
    return passed;
}

}
