#include "crt_curve_math.h"
#include "crt_math_startup.h"

namespace nr2003::core {

// NR2003.exe 006C510E..006C51DC.
double __cdecl crt_ceil_006c510e(double value) {
    const auto control = static_cast<std::uint32_t>(crt_x87_control_006cd762(
        *reinterpret_cast<volatile std::uint32_t*>(crt_ceil_control_0075cbb4), 0xFFFF));
    double normalized;
    __asm {
        fld value
        fstp normalized
    }
    const auto upper = reinterpret_cast<const volatile std::uint32_t*>(&value)[1];
    if ((upper & 0x7FF00000) == 0x7FF00000) {
        const auto type = crt_special_type_006cd62a(normalized);
        if (type > 0 && type <= 2) {
            crt_x87_control_006cd762(control, 0xFFFF);
            return value;
        }
        if (type == 3) {
            __asm {
                fld value
                fstp normalized
            }
            return crt_quiet_nan_error_006ccdce(12, normalized, control);
        }
        double result;
        __asm {
            fld value
            fadd crt_fdiv_limit_006ffa70
            fstp result
            fld value
            fstp normalized
        }
        return crt_unary_math_error_006cce82(8, 12, normalized, result, control);
    }
    const double rounded = crt_round_x87_006cd58b(normalized);
    std::uint16_t status;
    __asm {
        fld rounded
        fcomp value
        fnstsw ax
        mov status, ax
    }
    // C3 also selects the restore path for an unordered comparison.
    if ((status & 0x4000) || (control & 0x20)) {
        crt_x87_control_006cd762(control, 0xFFFF);
        return rounded;
    }
    double result;
    __asm {
        fld rounded
        fstp result
        fld value
        fstp normalized
    }
    return crt_unary_math_error_006cce82(0x10, 12, normalized, result, control);
}

}
