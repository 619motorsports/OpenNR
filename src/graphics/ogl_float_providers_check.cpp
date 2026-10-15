#include "ogl_float_conversion.h"

namespace nr::graphics {

bool check_ogl_float_providers() {
    struct Case { const char* input; const char* expected; std::uint32_t decimal; };
    const Case cases[] = {
        {"", "", 0x2e}, {"123", "123", 0x2e}, {"123e+000", "123e+000", 0x2e},
        {"1.", "1", 0x2e}, {"1.000", "1", 0x2e}, {"1.2300", "1.23", 0x2e},
        {"1.234", "1.234", 0x2e}, {"0.000e+000", "0e+000", 0x2e},
        {"-1.200E-003", "-1.2E-003", 0x2e}, {".000", "", 0x2e},
        {"1.000x", "1.000x", 0x2e}, {"1,2300e+004", "1,23e+004", 0x7654322c}
    };
    const auto saved = ogl_decimal_point_10072bb0;
    bool passed = true;
    for (const auto& test : cases) {
        char actual[48], expected[48];
        for (std::uint32_t i = 0; i != 48; ++i) actual[i] = expected[i] = static_cast<char>(0xa5);
        std::uint32_t i = 0;
        do { actual[8 + i] = expected[8 + i] = test.input[i]; } while (test.input[i++] != 0);
        i = 0;
        do { expected[8 + i] = test.expected[i]; } while (test.expected[i++] != 0);
        ogl_decimal_point_10072bb0 = test.decimal;
        trim_ogl_float_1005a6c0(actual + 8);
        for (i = 0; i != 48; ++i) if (actual[i] != expected[i]) passed = false;
        if (ogl_decimal_point_10072bb0 != test.decimal) passed = false;
    }
    ogl_decimal_point_10072bb0 = saved;
    return passed;
}

}
