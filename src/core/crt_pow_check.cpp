#include "crt_pow.h"
#include "../menus/sound_curves.h"

#include <cassert>
#include <cstring>
#include <initializer_list>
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

std::int32_t classify_raw(std::uint64_t bits) {
    std::int32_t result;
    __asm {
        push dword ptr [bits + 4]
        push dword ptr bits
        call crt_fpclass_006c7a00
        add esp, 8
        mov result, eax
    }
    return result;
}

}

void check_crt_pow() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    const auto saved_fast_mode = crt_x87_fast_mode_00f9f1cc;
    __asm { fnsave saved_state }
    _mm_setcsr((saved_mxcsr & ~0xE040U) | 0x2000U);
    struct Case { double base, exponent, result; };
    const Case cases[] = {
        {2.0, 3.0, 8.0}, {2.0, -3.0, 0.125}, {4.0, 0.5, 2.0},
        {-2.0, 3.0, -8.0}, {-2.0, 4.0, 16.0}, {0.0, 0.0, 1.0},
        {0.0, 2.0, 0.0}, {-0.0, 3.0, -0.0}, {-0.0, 2.0, 0.0}
    };
    for (const std::uint16_t control : {std::uint16_t(0x027f), std::uint16_t(0x037f), std::uint16_t(0x0a7f)}) {
        for (const auto mode : {0, 1}) {
            crt_x87_fast_mode_00f9f1cc = mode;
            crt_x87_control_006cd762(control, 0xffff);
            for (const auto& item : cases) {
                assert(bits_of(crt_pow_double(item.base, item.exponent)) == bits_of(item.result));
                assert(crt_x87_control_006cd762(0, 0) == control);
            }
        }
    }
    crt_x87_control_006cd762(0x027f, 0xffff);
    assert(crt_fpclass_006c7a00(1.0) == 0x100);
    assert(crt_fpclass_006c7a00(-1.0) == 8);
    assert(crt_fpclass_006c7a00(0.0) == 0x40);
    assert(crt_fpclass_006c7a00(-0.0) == 0x20);
    assert(crt_fpclass_006c7a00(from_bits(1)) == 0x80);
    assert(crt_fpclass_006c7a00(from_bits(0x8000000000000001ULL)) == 0x10);
    const auto infinity = from_bits(0x7ff0000000000000ULL);
    const auto nan = from_bits(0x7ff8000000000001ULL);
    assert(crt_fpclass_006c7a00(infinity) == 0x200);
    assert(crt_fpclass_006c7a00(-infinity) == 4);
    assert(crt_fpclass_006c7a00(nan) == 2);
    crt_x87_clear_status_006cd753();
    assert(classify_raw(0x7ff0000000000001ULL) == 2);
    std::uint16_t status;
    __asm { fnstsw status }
    assert((status & 1) != 0);
    assert(crt_pow_parity_006d013c(3.0) == 1);
    assert(crt_pow_parity_006d013c(-4.0) == 2);
    assert(crt_pow_parity_006d013c(3.5) == 0);
    assert(crt_pow_parity_006d013c(from_bits(1)) == 0);
    assert(crt_pow_parity_006d013c(nan) == 2);
    double output = 19.0;
    assert(crt_pow_special_006d000c(2.0, 3.0, &output) == 0 && output == 19.0);
    assert(crt_pow_special_006d000c(2.0, infinity, &output) == 0 && output == infinity);
    assert(crt_pow_special_006d000c(0.5, infinity, &output) == 0 && output == 0.0);
    assert(crt_pow_special_006d000c(1.0, infinity, &output) == 1 && crt_special_type_006cd62a(output) == 3);
    assert(crt_pow_special_006d000c(-infinity, 3.0, &output) == 0 && output == -infinity);
    assert(crt_pow_special_006d000c(-infinity, -3.0, &output) == 0 && bits_of(output) == 0x8000000000000000ULL);
    assert(crt_pow_special_006d000c(infinity, nan, &output) == 0 && output == 0.0);
    assert(crt_pow_special_006d000c(-infinity, nan, &output) == 0 && output == 0.0);
    assert(crt_pow_special_006d000c(nan, infinity, &output) == 0 && output == 0.0);
    assert(crt_pow_special_006d000c(nan, -infinity, &output) == 0 && output == infinity);
    crt_x87_fast_mode_00f9f1cc = 1;
    assert(crt_special_type_006cd62a(crt_pow_double(-2.0, 0.5)) == 3);
    assert(crt_pow_double(0.0, -2.0) == infinity);
    assert(crt_pow_double(2.0, infinity) == infinity);
    assert(crt_pow_double(-infinity, 3.0) == -infinity);
    const double sentinel = 19.0;
    double underlying;
    __asm { fld sentinel }
    assert(crt_pow_double(2.0, infinity) == infinity);
    __asm { fstp underlying }
    assert(underlying == sentinel);
    menus::ExponentialSoundCurve curve{};
    curve.center_output = 1;
    curve.first_exponent = curve.last_exponent = 1;
    menus::SoundCurvePoint point{};
    assert(menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, 0, 0));
    assert(point.input == 0 && point.output == 1);
    for (const float input : {-1.0f, 1.0f}) {
        assert(menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, input, 0));
        assert(point.input == input && point.output == static_cast<float>(1.0 / 2.7182818286));
    }
    const std::uint32_t signaling_nan = 0x7f800001;
    std::memcpy(&curve.center_output, &signaling_nan, 4);
    crt_x87_clear_status_006cd753();
    menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, 0, 0);
    std::uint32_t output_bits;
    std::memcpy(&output_bits, &point.output, 4);
    __asm { fnstsw status }
    assert(output_bits == signaling_nan && (status & 1) == 0);
    curve.center_output = 1;
    curve.cached = 1;
    curve.first_range = {-1, 0, 1};
    curve.last_range = {0, 1, 1};
    curve.ranges[0] = &curve.first_range;
    curve.ranges[1] = &curve.last_range;
    curve.sample_tables[0] = curve.first_samples;
    curve.sample_tables[1] = curve.last_samples;
    curve.boundary_outputs[0] = -7;
    curve.boundary_outputs[1] = 9;
    curve.callbacks[0] = reinterpret_cast<const void*>(menus::evaluate_exponential_boundary_004e9500);
    curve.callbacks[1] = reinterpret_cast<const void*>(menus::evaluate_exponential_first_004e9510);
    curve.callbacks[2] = reinterpret_cast<const void*>(menus::evaluate_exponential_cached_004e9540);
    for (int index = 0; index != 129; ++index)
        curve.first_samples[index] = curve.last_samples[index] = {float(index), float(index * 2)};
    for (const float input : {-0.5f, 0.5f}) {
        menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, input, 0);
        assert(point.input == input && point.output == 127);
    }
    menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, -2, 0);
    assert(point.input == -2 && point.output == -7);
    menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, 2, 0);
    assert(point.input == 2 && point.output == 9);
    curve.first_output = 4;
    curve.first_range.reciprocal = 1.0f / 128.0f;
    menus::evaluate_exponential_curve_004e9570(&curve, nullptr, &point, -1.5f, 0);
    assert(point.input == -1.5f && point.output == 1.984375f);
    crt_x87_fast_mode_00f9f1cc = saved_fast_mode;
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

}
