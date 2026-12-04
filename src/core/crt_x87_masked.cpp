#include "crt_x87_error.h"

#include <cfenv>
#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006ccd82
#define NR2003_X87_RAISE_FLAGS crt_x87_raise_flags_006cd295
#define NR2003_X87_INFINITY crt_x87_infinity_0075c5d0
#define NR2003_X87_MAXIMUM crt_x87_maximum_0075c5e0
namespace nr2003::server {
#else
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006cd272
#define NR2003_X87_RAISE_FLAGS crt_x87_raise_flags_006cd785
#define NR2003_X87_INFINITY crt_x87_infinity_0075d560
#define NR2003_X87_MAXIMUM crt_x87_maximum_0075d570
namespace nr2003::core {
#endif

namespace {

double load_double_from_words(const std::uint32_t words[2]) {
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

} // namespace

// Main 006CD272 / Server 006CCD82: handle masked floating-point exceptions and adjust result.
std::uint8_t __cdecl NR2003_X87_HANDLE_MASKED(
    std::uint32_t cause, double* result, std::uint32_t control) {
    std::uint32_t unhandled = cause & 0x1fu;

    if ((cause & 0x08u) != 0 && (control & 0x01u) != 0) {
        // Masked invalid operation.
        NR2003_X87_RAISE_FLAGS(0x01u);
        unhandled &= ~0x08u;
    } else if ((cause & 0x04u) != 0 && (control & 0x04u) != 0) {
        // Masked divide-by-zero.
        NR2003_X87_RAISE_FLAGS(0x04u);
        unhandled &= ~0x04u;
    } else if ((cause & 0x01u) != 0 && (control & 0x08u) != 0) {
        // Masked overflow: select +/-infinity or +/-DBL_MAX based on rounding mode.
        NR2003_X87_RAISE_FLAGS(0x08u);
        const double infinity = load_double_from_words(NR2003_X87_INFINITY);
        const double maximum = load_double_from_words(NR2003_X87_MAXIMUM);
        const bool positive = (*result > 0.0);
        switch (control & 0x0c00u) {
        case 0x0000u: // Round to nearest
            *result = positive ? infinity : -infinity;
            break;
        case 0x0400u: // Round toward -infinity
            *result = positive ? maximum : -infinity;
            break;
        case 0x0800u: // Round toward +infinity
            *result = positive ? infinity : -maximum;
            break;
        case 0x0c00u: // Round toward zero
            *result = positive ? maximum : -maximum;
            break;
        default:
            break;
        }
        unhandled &= ~0x01u;
    } else if ((cause & 0x02u) != 0 && (control & 0x10u) != 0) {
        // Masked underflow: denormalize scaled result or flush to zero.
        bool raise_underflow = (cause & 0x10u) != 0;
        const double current = *result;
        if (current == 0.0 || std::isnan(current)) {
            raise_underflow = true;
        } else {
            int exponent = 0;
            const double mantissa = std::frexp(current, &exponent);
            const std::int32_t adjusted_exponent = static_cast<std::int32_t>(exponent) - 1536;
            if (adjusted_exponent < -1074) {
                *result = 0.0;
                raise_underflow = true;
            } else {
                const bool negative = (mantissa < 0.0);
                std::uint64_t mantissa_bits = 0;
                std::memcpy(&mantissa_bits, &mantissa, sizeof(mantissa_bits));
                std::uint64_t subnormal_bits =
                    (mantissa_bits & 0x000fffffffffffffull) | 0x0010000000000000ull;

                if (adjusted_exponent < -1021) {
                    const std::int32_t shift = -1021 - adjusted_exponent;
                    for (std::int32_t i = 0; i < shift; ++i) {
                        if ((subnormal_bits & 1ull) != 0) {
                            raise_underflow = true;
                        }
                        subnormal_bits >>= 1;
                    }
                }
                if (negative) {
                    subnormal_bits |= 0x8000000000000000ull;
                }
                std::memcpy(result, &subnormal_bits, sizeof(subnormal_bits));
            }
        }
        if (raise_underflow) {
            NR2003_X87_RAISE_FLAGS(0x10u);
        }
        unhandled &= ~0x02u;
    }

    if ((cause & 0x10u) != 0 && (control & 0x20u) != 0) {
        // Masked inexact result.
        NR2003_X87_RAISE_FLAGS(0x20u);
        unhandled &= ~0x10u;
    }

    return unhandled == 0 ? 1u : 0u;
}

// Main 006CD785 / Server 006CD295: raise floating-point exception status flags.
void __cdecl NR2003_X87_RAISE_FLAGS(std::uint32_t flags) {
    int excepts = 0;
    if (flags & 0x01u) excepts |= FE_INVALID;
    if (flags & 0x08u) excepts |= FE_OVERFLOW;
    if (flags & 0x10u) excepts |= FE_UNDERFLOW;
    if (flags & 0x04u) excepts |= FE_DIVBYZERO;
    if (flags & 0x20u) excepts |= FE_INEXACT;
    if (excepts != 0) {
        std::feraiseexcept(excepts);
    }
}

} // namespace

#undef NR2003_X87_HANDLE_MASKED
#undef NR2003_X87_RAISE_FLAGS
#undef NR2003_X87_INFINITY
#undef NR2003_X87_MAXIMUM
