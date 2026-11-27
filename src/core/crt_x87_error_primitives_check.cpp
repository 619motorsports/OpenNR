#include "crt_x87_error.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_x87_error_primitives() {
    alignas(4) std::uint32_t saved_state[27]{};
    static_assert(sizeof(saved_state) == 108);
    const std::uint16_t fixture_control = 0x027F;
    __asm {
        FNSAVE saved_state
        FLDCW fixture_control
        FLD1
    }

    assert(crt_x87_control_006cd762(0, 0) == 0x027F);
    assert(crt_x87_control_006cd762(0x0800, 0x0C00) == 0x027F);
    assert(crt_x87_control_006cd762(0, 0) == 0x0A7F);
    assert(crt_x87_control_006cd762(0x0300, 0x0300) == 0x0A7F);
    assert(crt_x87_control_006cd762(0, 0) == 0x0B7F);
    assert(crt_x87_control_006cd762(0x027F, 0xFFFF) == 0x0B7F);

    double result{};
    result = crt_x87_set_exponent_006cd59d(8.0, 0);
    assert(result == 0.5);
    result = crt_x87_set_exponent_006cd59d(-6.0, 1);
    assert(result == -1.5);
    std::int32_t exponent = 91;
    crt_x87_decompose_006cd684(0.0, &exponent);
    __asm { FSTP result }
    assert(result == 0.0 && exponent == 0);
    crt_x87_decompose_006cd684(8.0, &exponent);
    __asm { FSTP result }
    assert(result == 0.5 && exponent == 4);
    crt_x87_decompose_006cd684(-6.0, &exponent);
    __asm { FSTP result }
    assert(result == -0.75 && exponent == 3);

    const std::uint64_t minimum_bits = 1;
    double minimum{};
    std::memcpy(&minimum, &minimum_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    assert(result == 0.5 && exponent == -1073);
    const std::uint64_t negative_minimum_bits = 0x8000000000000001ULL;
    std::memcpy(&minimum, &negative_minimum_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    assert(result == -0.5 && exponent == -1073);

    const std::uint64_t largest_subnormal_bits = 0x000fffffffffffffULL;
    std::memcpy(&minimum, &largest_subnormal_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    std::uint64_t result_bits{};
    std::memcpy(&result_bits, &result, sizeof(result_bits));
    assert(result_bits == 0x3feffffffffffffeULL && exponent == -1022);

    const std::uint64_t negative_zero_bits = 0x8000000000000000ULL;
    std::memcpy(&minimum, &negative_zero_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    std::memcpy(&result_bits, &result, sizeof(result_bits));
    assert(result_bits == 0 && exponent == 0);

    const std::uint64_t infinity_bits = 0x7ff0000000000000ULL;
    std::memcpy(&minimum, &infinity_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    assert(result == 0.5 && exponent == 1025);

    const std::uint64_t nan_bits = 0x7ff8000000000000ULL;
    std::memcpy(&minimum, &nan_bits, sizeof(minimum));
    crt_x87_decompose_006cd684(minimum, &exponent);
    __asm { FSTP result }
    std::memcpy(&result_bits, &result, sizeof(result_bits));
    assert(result_bits == 0 && exponent == 0);

    const std::int32_t status_before = crt_x87_status_006cd745();
    const std::int32_t status_cleared = crt_x87_clear_status_006cd753();
    assert(status_before == status_cleared);
    assert((status_before & 0x3F) != 0);
    assert((crt_x87_status_006cd745() & 0x3F) == 0);

    std::uint32_t live_bits{};
    __asm {
        FSTP dword ptr live_bits
        FRSTOR saved_state
    }
    assert(live_bits == 0x3F800000U);
}

}

