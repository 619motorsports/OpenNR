#include "crt_curve_math.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 006C6A24..006C6B44.
double __cdecl crt_modf_006c6a24(double value, double* integral) {
    const auto control = static_cast<std::uint32_t>(crt_x87_control_006cd762(0, 0));
    crt_x87_control_006cd762(crt_modf_control_0075cc30, 0xFFFF);
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL) {
        *integral = crt_modf_nan_0075d568;
        // The original x87 load/store quiets signaling NaNs before classification.
        double normalized;
        __asm {
            fld value
            fstp normalized
        }
        const auto type = crt_special_type_006cd62a(normalized);
        if (type > 0 && type <= 2) {
            *integral = normalized;
            const auto result = crt_copy_sign_006c75e6(0.0, normalized);
            crt_x87_control_006cd762(control, 0xFFFF);
            return result;
        }
        if (type == 3) {
            *integral = normalized;
            return crt_quiet_nan_error_006ccdce(28, normalized, control);
        }
        double result;
        const double one = 1.0;
        __asm {
            fld normalized
            fadd one
            fstp result
        }
        *integral = result;
        return crt_unary_math_error_006cce82(8, 28, normalized, result, control);
    }
    double result = value;
    if (value == 0.0) {
        *integral = value;
    } else {
        const auto rounded = crt_round_x87_006cd58b(value);
        *integral = rounded;
        // SSE can have a different rounding mode from the original x87 subtraction.
        __asm {
            fld value
            fsub rounded
            fstp result
        }
    }
    crt_x87_control_006cd762(control, 0xFFFF);
    return result;
}

}
