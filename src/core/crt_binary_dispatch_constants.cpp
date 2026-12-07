#include "../platform/msvc_alias.h"
#include "crt_binary_dispatch.h"
#include "crt_x87.h"
#include "crt_x87_error.h"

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
NR_ASSERT_LAYOUT_32((sizeof(CrtX87ErrorFrame) == 32), "");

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
    // IEEE-754 double negative quiet NaN (matches 80-bit crt_x87_nan_0075d5a0).
    constexpr std::uint64_t kIndefiniteNanBits = 0xfff8000000000000ull;
    double result = 0.0;
    std::memcpy(&result, &kIndefiniteNanBits, sizeof(result));
    return result;
}

// Main 006C5234: IEEE-754 truncated remainder (replaces iterative x87 fprem).
double x87_fprem_remainder(double dividend, double divisor) {
    return std::fmod(dividend, divisor);
}

// Main 006CD7E0 / 006CDAB7 / 006CD8AA: binary fmod intrinsic dispatch.
double __cdecl crt_binary_fmod_impl(double dividend, double divisor) {
    std::uint16_t saved_cw = static_cast<std::uint16_t>(
        crt_x87_control_006cd762(0x133fu, 0xffffu));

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
            const auto status_word = static_cast<std::uint16_t>(crt_x87_status_006cd745());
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

    crt_x87_control_006cd762(saved_cw, 0xffffu);
    return result;
}

} // namespace
} // namespace nr2003::core

namespace nr2003::network {

// Main 006C522A: legacy _CIfmod entry kept for link compatibility; callers use std::fmod directly.
void __cdecl model_render_binary_math_006c522a() {
    (void)&nr2003::core::crt_binary_fmod_impl;
}

} // namespace nr2003::network
