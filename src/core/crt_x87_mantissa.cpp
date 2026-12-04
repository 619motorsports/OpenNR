#include "crt_x87_error.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#define NR2003_X87_SET_EXPONENT crt_x87_set_exponent_006cd0ad
#define NR2003_X87_DECOMPOSE crt_x87_decompose_006cd194
namespace nr2003::server {
#else
#define NR2003_X87_SET_EXPONENT crt_x87_set_exponent_006cd59d
#define NR2003_X87_DECOMPOSE crt_x87_decompose_006cd684
namespace nr2003::core {
#endif

// Main 006CD59D / Server 006CD0AD: replace binary64 biased exponent with (exponent + 0x3FE).
double __cdecl NR2003_X87_SET_EXPONENT(double value, std::int32_t exponent) {
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const std::uint64_t biased = static_cast<std::uint64_t>(exponent + 0x3fe) & 0x7ffull;
    bits = (bits & 0x800fffffffffffffull) | (biased << 52);
    double result = 0.0;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

// Main 006CD684 / Server 006CD194: decompose binary64 into base-2 exponent.
void __cdecl NR2003_X87_DECOMPOSE(double value, std::int32_t* out_exponent) {
    if (value == 0.0 || std::isnan(value)) {
        *out_exponent = 0;
        return;
    }
    int exponent = 0;
    (void)std::frexp(value, &exponent);
    *out_exponent = static_cast<std::int32_t>(exponent);
}

} // namespace

#undef NR2003_X87_DECOMPOSE
#undef NR2003_X87_SET_EXPONENT
