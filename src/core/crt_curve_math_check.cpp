#include "crt_curve_math.h"

#include <cassert>
#include <cstring>
#include <xmmintrin.h>

namespace nr2003::core {
namespace {
double from_bits(std::uint64_t bits) {
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
std::uint64_t bits_of(double value) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
std::int32_t classify_raw_bits(std::uint64_t bits) {
    std::int32_t result;
    // Pass raw double argument bytes without an x87 load quieting the NaN.
    __asm {
        push dword ptr [bits + 4]
        push dword ptr bits
        call crt_special_type_006cd62a
        add esp, 8
        mov result, eax
    }
    return result;
}
}

void check_crt_curve_math() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    _mm_setcsr((saved_mxcsr & ~0xE040U) | 0x2000U);
    crt_x87_control_006cd762(0x0A7F, 0xFFFF);
    struct Case { double input, integral, fraction; };
    const Case cases[] = {
        {3.5, 3.0, 0.5}, {-3.5, -3.0, -0.5}, {-4.0, -4.0, 0.0},
        {0.0, 0.0, 0.0}, {-0.0, -0.0, -0.0},
        {4503599627370496.0, 4503599627370496.0, 0.0},
        {from_bits(1), 0.0, from_bits(1)},
        {from_bits(0x7FF0000000000000ULL), from_bits(0x7FF0000000000000ULL), 0.0},
        {from_bits(0xFFF0000000000000ULL), from_bits(0xFFF0000000000000ULL), -0.0}
    };
    for (const auto& item : cases) {
        double integral;
        const auto fraction = crt_modf_006c6a24(item.input, &integral);
        assert(bits_of(integral) == bits_of(item.integral));
        assert(bits_of(fraction) == bits_of(item.fraction));
        assert(crt_x87_control_006cd762(0, 0) == 0x0A7F);
    }
    assert(crt_special_type_006cd62a(1.0) == 0);
    assert(crt_special_type_006cd62a(from_bits(0x7FF0000000000000ULL)) == 1);
    assert(crt_special_type_006cd62a(from_bits(0xFFF0000000000000ULL)) == 2);
    assert(crt_special_type_006cd62a(from_bits(0x7FF8000000001234ULL)) == 3);
    assert(classify_raw_bits(0x7FF0000000001234ULL) == 4);
    assert(bits_of(crt_copy_sign_006c75e6(0.0, -1.0)) == 0x8000000000000000ULL);
    assert(crt_ftol_double(3.75) == 3);
    assert(crt_ftol_double(-3.75) == -3);
    assert(crt_ftol_double(4294967296.0) == 4294967296LL);
    assert(crt_math_error_type_006cd55e(0x2F) == 5);
    assert(crt_math_error_type_006cd55e(0x0F) == 1);
    assert(crt_math_error_type_006cd55e(7) == 2);
    assert(crt_math_error_type_006cd55e(3) == 3);
    assert(crt_math_error_type_006cd55e(2) == 4);
    assert(crt_math_error_type_006cd55e(0) == 0);
    assert(std::strcmp(crt_math_name_006cd539(28), "modf") == 0);
    assert(crt_math_name_006cd539(-1) == nullptr);
    _mm_setcsr(saved_mxcsr);
    __asm { frstor saved_state }
}

}
