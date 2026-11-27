#include "crt_float_entries.h"
#include <cstring>

namespace nr2003::core {

std::int32_t __cdecl crt_float_adjust_006cbd11(const double* value) {
    return *value >= 0.0;
}

// NR2003.exe 0x006C75E6.
double __cdecl crt_copysign_006c75e6(double number, double sign) {
    std::uint64_t number_bits{};
    std::uint64_t sign_bits{};
    std::memcpy(&number_bits, &number, sizeof(number_bits));
    std::memcpy(&sign_bits, &sign, sizeof(sign_bits));

    const auto result_bits = (number_bits & 0x7fffffffffffffffULL) |
                             (sign_bits & 0x8000000000000000ULL);
    double result{};
    std::memcpy(&result, &result_bits, sizeof(result));
    return result;
}

}

