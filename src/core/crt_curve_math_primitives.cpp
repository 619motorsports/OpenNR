#include "crt_curve_math.h"
#include "task_clock_math.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 006CD62A..006CD683.
std::int32_t __cdecl crt_special_type_006cd62a(double value) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    const auto high = static_cast<std::uint32_t>(bits >> 32);
    const auto low = static_cast<std::uint32_t>(bits);
    if (high == 0x7FF00000 && low == 0) return 1;
    if (high == 0xFFF00000 && low == 0) return 2;
    if ((high & 0x7FF80000) == 0x7FF80000) return 3;
    if ((high & 0x7FF80000) == 0x7FF00000 && ((high & 0x7FFFF) || low)) return 4;
    return 0;
}

// NR2003.exe 006C75E6..006C7606.
double __cdecl crt_copy_sign_006c75e6(double number, double sign) {
    std::uint64_t magnitude, sign_bits;
    std::memcpy(&magnitude, &number, sizeof(magnitude));
    std::memcpy(&sign_bits, &sign, sizeof(sign_bits));
    magnitude = (magnitude & 0x7FFFFFFFFFFFFFFFULL) | (sign_bits & 0x8000000000000000ULL);
    std::memcpy(&number, &magnitude, sizeof(number));
    return number;
}

// NR2003.exe 006CD58B..006CD59C. FRNDINT uses the live x87 control word.
double __cdecl crt_round_x87_006cd58b(double value) {
    double result;
    __asm {
        fld value
        frndint
        fstp result
    }
    return result;
}

// ABI bridge only. The recovered conversion consumes ST0 and returns EDX:EAX.
std::int64_t __cdecl crt_ftol_double(double value) {
    std::int64_t result;
    __asm {
        fld value
        call ftol_006c5018
        mov dword ptr result, eax
        mov dword ptr result[4], edx
    }
    return result;
}

}
