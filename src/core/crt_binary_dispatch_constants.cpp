#include "crt_binary_dispatch.h"
#include "crt_x87.h"

#include <cmath>
#include <cstdint>
#include <cstring>

namespace nr2003::core {
namespace {

struct CrtX87ErrorFrame {
    std::int32_t type;
    const char* name;
    double arg1;
    double arg2;
    double retval;
};
static_assert(sizeof(CrtX87ErrorFrame) == 32);

enum class OperandClass : std::uint8_t {
    Normal = 0,
    ZeroOrDenormal = 1,
    Nan = 2,
    Infinity = 3,
};

OperandClass classify_double(double value, bool& is_qnan) {
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const std::uint64_t exp = (bits >> 52) & 0x7ffu;
    const std::uint64_t mantissa = bits & 0x000fffffffffffffull;
    is_qnan = false;
    if (exp == 0) {
        return OperandClass::ZeroOrDenormal;
    }
    if (exp == 0x7ffu) {
        if (mantissa == 0) {
            return OperandClass::Infinity;
        }
        is_qnan = (mantissa & 0x0008000000000000ull) != 0;
        return OperandClass::Nan;
    }
    return OperandClass::Normal;
}

double load_indefinite_nan() {
    double result = 0.0;
    __asm {
        fld tbyte ptr [crt_x87_nan_0075d5a0]
        fstp qword ptr result
    }
    return result;
}

// Main 006C5234: iterative x87 fprem remainder.
double x87_fprem_remainder(double dividend, double divisor) {
    double result = 0.0;
    __asm {
        fld qword ptr divisor
        fld qword ptr dividend
    fprem_loop:
        fprem
        fnstsw ax
        sahf
        jp fprem_loop
        fstp qword ptr result
        fstp st(0)
    }
    return result;
}

// Main 006CD7E0 / 006CDAB7 / 006CD8AA: binary fmod intrinsic dispatch.
double __cdecl crt_binary_fmod_impl(double dividend, double divisor) {
    std::uint16_t saved_cw = 0;
    const std::uint16_t internal_cw = 0x133fu;
    __asm {
        fnstcw word ptr saved_cw
        fldcw word ptr internal_cw
    }

    bool dividend_qnan = false;
    bool divisor_qnan = false;
    const OperandClass dividend_class = classify_double(dividend, dividend_qnan);
    const OperandClass divisor_class = classify_double(divisor, divisor_qnan);

    double result = 0.0;
    std::int32_t error_code = 0;

    if (dividend_class == OperandClass::Normal && divisor_class == OperandClass::Normal) {
        result = x87_fprem_remainder(dividend, divisor);
    } else if (dividend_class == OperandClass::ZeroOrDenormal &&
               divisor_class == OperandClass::Normal) {
        result = 0.0;
    } else if (dividend_class == OperandClass::Nan && divisor_class == OperandClass::Nan) {
        error_code = (divisor_qnan && dividend_qnan) ? 7 : 1;
        result = dividend + divisor;
    } else if (dividend_class == OperandClass::Nan) {
        error_code = dividend_qnan ? 7 : 1;
        result = dividend + divisor;
    } else if (divisor_class == OperandClass::Nan) {
        error_code = divisor_qnan ? 7 : 1;
        result = dividend + divisor;
    } else {
        result = load_indefinite_nan();
        error_code = 1;
    }

    if (crt_x87_fast_mode_00f9f1cc == 0) {
        if (error_code == 0 && (saved_cw & 0x20u) == 0) {
            std::uint16_t status_word = 0;
            __asm {
                fnstsw word ptr status_word
            }
            if ((status_word & 0x20u) != 0) {
                error_code = 8;
            }
        }
        if (error_code != 0) {
            CrtX87ErrorFrame frame{error_code, "fmod", dividend, divisor, result};
            crt_x87_error_dispatch_006d7209(0x16, &frame, &saved_cw);
            result = frame.retval;
        }
    }

    __asm {
        fldcw word ptr saved_cw
    }
    return result;
}

} // namespace
} // namespace nr2003::core

namespace nr2003::network {

// Main 006C522A: x87 stack-register entry (_CIfmod); ST(1) = dividend, ST(0) = divisor -> ST(0).
__declspec(naked) void __cdecl model_render_binary_math_006c522a() {
    __asm {
        sub esp, 16
        fstp qword ptr [esp + 8]
        fstp qword ptr [esp]
        call nr2003::core::crt_binary_fmod_impl
        add esp, 16
        ret
    }
}

} // namespace nr2003::network
