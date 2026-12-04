#include "crt_pow.h"

#include <cmath>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)

namespace nr2003::server {
namespace {

double load_double_from_words(const std::uint32_t words[2]) {
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

} // namespace

// Server 006C7510..006C75A1, recovered _fpclass.
std::int32_t __cdecl crt_fpclass_006c7510(double value) {
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const auto high = static_cast<std::uint32_t>(bits >> 32);
    const auto low = static_cast<std::uint32_t>(bits);
    const bool negative = (high & 0x80000000u) != 0;
    const auto exponent = high & 0x7ff00000u;

    if (exponent == 0x7ff00000u) {
        if ((high & 0x000fffffu) == 0 && low == 0) {
            return negative ? 0x004 : 0x200; // _FPCLASS_NINF / _FPCLASS_PINF
        }
        // Original x87 load/store quieted signaling NaNs before classification.
        return 0x002; // _FPCLASS_QNAN
    }
    if (exponent == 0) {
        if ((high & 0x000fffffu) != 0 || low != 0) {
            return negative ? 0x010 : 0x080; // _FPCLASS_ND / _FPCLASS_PD
        }
        return negative ? 0x020 : 0x040; // _FPCLASS_NZ / _FPCLASS_PZ
    }
    return negative ? 0x008 : 0x100; // _FPCLASS_NN / _FPCLASS_PN
}

// Server 006CFC4C..006CFCB0: classify integer parity (0 = non-integer, 1 = odd, 2 = even).
std::int32_t __cdecl crt_pow_parity_006cfc4c(double value) {
    if ((crt_fpclass_006c7510(value) & 0x90) != 0) {
        return 0;
    }
    const double rounded = crt_round_x87_006cd09b(value);
    if (!(rounded == value || std::isnan(rounded) || std::isnan(value))) {
        return 0;
    }
    const double half = value / crt_pow_two_006fefc8;
    const double half_rounded = crt_round_x87_006cd09b(half);
    return (half_rounded == half || std::isnan(half_rounded) || std::isnan(half)) ? 2 : 1;
}

// Server 006CFB1C..006CFC4B: pow special-case handler for infinite base or exponent.
std::int32_t __cdecl crt_pow_special_006cfb1c(double base, double exponent, double* output) {
    constexpr std::uint64_t positive_infinity_bits = 0x7ff0000000000000ull;
    constexpr std::uint64_t negative_infinity_bits = 0xfff0000000000000ull;

    const double absolute_base = (base < 0.0) ? -base : base;
    const double infinity = load_double_from_words(crt_x87_infinity_0075c5d0);

    std::uint64_t exponent_bits = 0;
    std::memcpy(&exponent_bits, &exponent, sizeof(exponent_bits));
    if (exponent_bits == positive_infinity_bits || exponent_bits == negative_infinity_bits) {
        const bool positive_exp = (exponent_bits == positive_infinity_bits);
        if (absolute_base > crt_fdiv_limit_006fea70) {
            *output = positive_exp ? infinity : 0.0;
            return 0;
        }
        if (absolute_base < crt_fdiv_limit_006fea70 || std::isnan(absolute_base)) {
            *output = positive_exp ? 0.0 : infinity;
            return 0;
        }
        *output = crt_modf_nan_0075c5d8;
        return 1;
    }

    std::uint64_t base_bits = 0;
    std::memcpy(&base_bits, &base, sizeof(base_bits));
    if (base_bits != positive_infinity_bits && base_bits != negative_infinity_bits) {
        return 0;
    }

    const std::int32_t parity = (base_bits == negative_infinity_bits)
        ? crt_pow_parity_006cfc4c(exponent)
        : 0;

    if (exponent > 0.0) {
        *output = (parity == 1) ? -infinity : infinity;
    } else if (exponent < 0.0 || std::isnan(exponent)) {
        *output = (parity == 1) ? crt_pow_negative_zero_0075c5f0 : 0.0;
    } else {
        *output = 1.0;
    }
    return 0;
}

} // namespace nr2003::server

#else

#include "crt_math_startup.h"

namespace nr2003::core {
namespace {

double load_double_from_words(const std::uint32_t words[2]) {
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

} // namespace

// NR2003.exe 006C7A00..006C7A91, recovered _fpclass.
std::int32_t __cdecl crt_fpclass_006c7a00(double value) {
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const auto high = static_cast<std::uint32_t>(bits >> 32);
    const auto low = static_cast<std::uint32_t>(bits);
    const bool negative = (high & 0x80000000u) != 0;
    const auto exponent = high & 0x7ff00000u;

    if (exponent == 0x7ff00000u) {
        if ((high & 0x000fffffu) == 0 && low == 0) {
            return negative ? 0x004 : 0x200; // _FPCLASS_NINF / _FPCLASS_PINF
        }
        // Original x87 load/store quieted signaling NaNs before classification.
        return 0x002; // _FPCLASS_QNAN
    }
    if (exponent == 0) {
        if ((high & 0x000fffffu) != 0 || low != 0) {
            return negative ? 0x010 : 0x080; // _FPCLASS_ND / _FPCLASS_PD
        }
        return negative ? 0x020 : 0x040; // _FPCLASS_NZ / _FPCLASS_PZ
    }
    return negative ? 0x008 : 0x100; // _FPCLASS_NN / _FPCLASS_PN
}

// NR2003.exe 006D013C..006D01A0, ordinary CRT integer-parity helper.
std::int32_t __cdecl crt_pow_parity_006d013c(double value) {
    if ((crt_fpclass_006c7a00(value) & 0x90) != 0) {
        return 0;
    }
    const double rounded = crt_round_x87_006cd58b(value);
    if (!(rounded == value || std::isnan(rounded) || std::isnan(value))) {
        return 0;
    }
    const double half = value / crt_pow_two_006fffc8;
    const double half_rounded = crt_round_x87_006cd58b(half);
    return (half_rounded == half || std::isnan(half_rounded) || std::isnan(half)) ? 2 : 1;
}

// NR2003.exe 006D000C..006D013B, ordinary CRT power special-case helper.
std::int32_t __cdecl crt_pow_special_006d000c(double base, double exponent, double* output) {
    constexpr std::uint64_t positive_infinity_bits = 0x7ff0000000000000ull;
    constexpr std::uint64_t negative_infinity_bits = 0xfff0000000000000ull;

    const double absolute_base = (base < 0.0) ? -base : base;
    const double infinity = load_double_from_words(crt_x87_infinity_0075d560);

    std::uint64_t exponent_bits = 0;
    std::memcpy(&exponent_bits, &exponent, sizeof(exponent_bits));
    if (exponent_bits == positive_infinity_bits || exponent_bits == negative_infinity_bits) {
        const bool positive_exp = (exponent_bits == positive_infinity_bits);
        if (absolute_base > crt_fdiv_limit_006ffa70) {
            *output = positive_exp ? infinity : 0.0;
            return 0;
        }
        if (absolute_base < crt_fdiv_limit_006ffa70 || std::isnan(absolute_base)) {
            *output = positive_exp ? 0.0 : infinity;
            return 0;
        }
        *output = crt_modf_nan_0075d568;
        return 1;
    }

    std::uint64_t base_bits = 0;
    std::memcpy(&base_bits, &base, sizeof(base_bits));
    if (base_bits != positive_infinity_bits && base_bits != negative_infinity_bits) {
        return 0;
    }

    const std::int32_t parity = (base_bits == negative_infinity_bits)
        ? crt_pow_parity_006d013c(exponent)
        : 0;

    if (exponent > 0.0) {
        *output = (parity == 1) ? -infinity : infinity;
    } else if (exponent < 0.0 || std::isnan(exponent)) {
        *output = (parity == 1) ? crt_pow_negative_zero_0075d580 : 0.0;
    } else {
        *output = 1.0;
    }
    return 0;
}

} // namespace nr2003::core

#endif
