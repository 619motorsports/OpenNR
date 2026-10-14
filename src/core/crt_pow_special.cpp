#include "crt_pow.h"
#include "crt_math_startup.h"
#include <cstring>

namespace nr2003::core {
namespace {

std::uint16_t compare_status(double left, double right) {
    std::uint16_t status;
    __asm {
        fld left
        fcomp right
        fnstsw ax
        mov status, ax
    }
    return status;
}

double load_store(double value) {
    __asm {
        fld value
        fstp value
    }
    return value;
}

double negate(double value) {
    __asm {
        fld value
        fchs
        fstp value
    }
    return value;
}

}

// NR2003.exe 006C7A00..006C7A91, recovered _fpclass.
std::int32_t __cdecl crt_fpclass_006c7a00(double value) {
    std::uint32_t words[2];
    std::memcpy(words, &value, sizeof(value));
    const auto high = words[1];
    const bool negative = (high & 0x80000000) != 0;
    if ((high & 0x7ff00000) == 0x7ff00000) {
        // The original load/store quiets signaling NaNs before classification.
        switch (crt_special_type_006cd62a(load_store(value))) {
        case 1: return 0x200;
        case 2: return 4;
        case 3: return 2;
        default: return 1;
        }
    }
    if ((high & 0x7ff00000) == 0 && ((high & 0xfffff) != 0 || words[0] != 0))
        return negative ? 0x10 : 0x80;
    if ((compare_status(value, 0.0) & 0x4000) != 0) return negative ? 0x20 : 0x40;
    return negative ? 8 : 0x100;
}

// NR2003.exe 006D013C..006D01A0, ordinary CRT integer-parity helper.
std::int32_t __cdecl crt_pow_parity_006d013c(double value) {
    if ((crt_fpclass_006c7a00(load_store(value)) & 0x90) != 0) return 0;
    const auto rounded = crt_round_x87_006cd58b(load_store(value));
    // Original JNZ accepts unordered comparisons, not only equal finite values.
    if ((compare_status(rounded, value) & 0x4000) == 0) return 0;
    __asm {
        fld value
        fdiv qword ptr [crt_pow_two_006fffc8]
        fstp value
    }
    const auto half_rounded = crt_round_x87_006cd58b(load_store(value));
    return (compare_status(half_rounded, value) & 0x4000) != 0 ? 2 : 1;
}

// NR2003.exe 006D000C..006D013B, ordinary CRT power special-case helper.
std::int32_t __cdecl crt_pow_special_006d000c(double base, double exponent, double* output) {
    const auto base_status = compare_status(base, 0.0);
    const auto absolute_base = (base_status & 0x100) != 0 ? negate(base) : load_store(base);
    std::uint32_t base_words[2], exponent_words[2];
    std::memcpy(base_words, &base, sizeof(base));
    std::memcpy(exponent_words, &exponent, sizeof(exponent));
    const auto infinity_value = [] {
        double infinity;
        std::memcpy(&infinity, crt_x87_infinity_0075d560, sizeof(infinity));
        return infinity;
    };
    if (exponent_words[0] == 0 &&
        (exponent_words[1] == 0x7ff00000 || exponent_words[1] == 0xfff00000)) {
        const bool above = (compare_status(absolute_base, crt_fdiv_limit_006ffa70) & 0x4100) == 0;
        if (above) {
            *output = exponent_words[1] == 0x7ff00000 ? load_store(infinity_value()) : 0.0;
            return 0;
        }
        const bool below = (compare_status(absolute_base, crt_fdiv_limit_006ffa70) & 0x100) != 0;
        if (below) {
            *output = exponent_words[1] == 0x7ff00000 ? 0.0 : load_store(infinity_value());
            return 0;
        }
        *output = load_store(crt_modf_nan_0075d568);
        return 1;
    }
    if (base_words[0] != 0 ||
        (base_words[1] != 0x7ff00000 && base_words[1] != 0xfff00000)) return 0;
    const auto parity = base_words[1] == 0xfff00000 ? crt_pow_parity_006d013c(load_store(exponent)) : 0;
    const auto status = compare_status(exponent, 0.0);
    if ((status & 0x4100) == 0) {
        const auto infinity = infinity_value();
        *output = parity == 1 ? negate(infinity) : load_store(infinity);
    } else if ((compare_status(exponent, 0.0) & 0x100) != 0) {
        *output = parity == 1 ? load_store(crt_pow_negative_zero_0075d580) : 0.0;
    } else {
        *output = 1.0;
    }
    return 0;
}

}
