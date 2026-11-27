#include "crt_x87_error.h"
#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006CD59D returns the adjusted double in x87 ST0.
double __cdecl crt_x87_set_exponent_006cd59d(double value, std::int32_t exponent) {
    std::uint64_t bits{};
    std::memcpy(&bits, &value, sizeof(bits));

    const std::uint32_t adjusted = static_cast<std::uint32_t>(exponent) + 0x3feu;
    const std::uint16_t exponent_word = static_cast<std::uint16_t>(adjusted << 4);
    bits = (bits & 0x800fffffffffffffULL) |
           (static_cast<std::uint64_t>(exponent_word) << 48);

    double result{};
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

// NR2003.exe 0x006CD684 returns the normalized mantissa in x87 ST0.
void __cdecl crt_x87_decompose_006cd684(double value, std::int32_t* exponent_out) {
    std::uint64_t bits{};
    std::memcpy(&bits, &value, sizeof(bits));

    std::uint16_t compare_status{};
    __asm {
        FLD qword ptr value
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FNSTSW AX
        MOV compare_status, AX
    }

    std::int32_t exponent{};
    std::uint64_t result_bits{};
    if ((compare_status & 0x4000) == 0) {
        const std::uint16_t exponent_field =
            static_cast<std::uint16_t>((bits >> 52) & 0x7ff);
        if (exponent_field == 0) {
            std::int32_t result_exponent = -1021;
            std::uint16_t sign_status{};
            __asm {
                FLD qword ptr value
                FCOMP qword ptr [crt_x87_zero_006ffab8]
                FNSTSW AX
                MOV sign_status, AX
            }
            const bool is_negative = (sign_status & 0x0100) != 0;

            while ((bits & (1ULL << 52)) == 0) {
                bits <<= 1;
                --result_exponent;
            }
            bits &= ~(1ULL << 52);
            if (is_negative) {
                bits |= 0x8000000000000000ULL;
            }
            result_bits = (bits & 0x800fffffffffffffULL) | (0x3feULL << 52);
            exponent = result_exponent;
        } else {
            result_bits = (bits & 0x800fffffffffffffULL) | (0x3feULL << 52);
            exponent = static_cast<std::int32_t>(exponent_field) - 0x3fe;
        }
    }

    double result{};
    std::memcpy(&result, &result_bits, sizeof(result));
    *exponent_out = exponent;
    __asm { FLD qword ptr result }
}

}

