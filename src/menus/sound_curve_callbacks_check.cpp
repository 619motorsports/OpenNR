#include "sound_curves.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <xmmintrin.h>

namespace nr2003::menus {
namespace {

void check_exponential_callback_precision() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    ExponentialSoundCurve curve{};
    curve.first_output = 0.1f;
    const SoundCurvePoint samples[] = {{3, 0.2f}, {7, 0.9f}};
    const float fractions[] = {-0.5f, 0.1f, 0.25f, 1};
    SoundCurvePoint expected[4][2];
    SoundCurvePoint point{17, 19};
    for (const std::uint16_t control : {std::uint16_t(0x027F), std::uint16_t(0x037F), std::uint16_t(0x0A7F)}) {
        __asm { fldcw control }
        _mm_setcsr(saved_mxcsr & ~0xE040U);
        for (int index = 0; index != 4; ++index) {
            evaluate_exponential_first_004e9510(&curve, nullptr, &point, 0, fractions[index], samples, 0);
            expected[index][0] = point;
            evaluate_exponential_cached_004e9540(&curve, nullptr, &point, 0, fractions[index], samples, 0);
            expected[index][1] = point;
        }
        for (const auto rounding : {0x2000U, 0x4000U, 0x6000U}) {
            _mm_setcsr((saved_mxcsr & ~0xE040U) | rounding);
            for (int index = 0; index != 4; ++index) {
                evaluate_exponential_first_004e9510(&curve, nullptr, &point, 0, fractions[index], samples, 0);
                assert(point.input == 17 && std::memcmp(&point, &expected[index][0], sizeof(point)) == 0);
                evaluate_exponential_cached_004e9540(&curve, nullptr, &point, 0, fractions[index], samples, 0);
                assert(point.input == 17 && std::memcmp(&point, &expected[index][1], sizeof(point)) == 0);
            }
        }
        std::uint16_t current_control, status;
        __asm {
            fnstcw current_control
            fnstsw status
        }
        assert(current_control == control && (status & 0x3800) == 0);
    }
    curve.first_output = 10;
    SoundCurvePoint aliased[] = {{3, 2}, {7, 6}};
    evaluate_exponential_first_004e9510(&curve, nullptr, &aliased[0], 0, -0.5f, aliased, 0);
    assert(aliased[0].input == 3 && aliased[0].output == 6);
    aliased[0].output = 2;
    evaluate_exponential_cached_004e9540(&curve, nullptr, &aliased[0], 0, 0.25f, aliased, 0);
    assert(aliased[0].input == 3 && aliased[0].output == 3);
    const std::uint32_t signaling_bits = 0x7F800001U;
    float signaling;
    std::memcpy(&signaling, &signaling_bits, sizeof(signaling));
    for (const auto callback : {evaluate_exponential_first_004e9510, evaluate_exponential_cached_004e9540}) {
        __asm { fnclex }
        _mm_setcsr(saved_mxcsr & ~0xE041U);
        callback(&curve, nullptr, &point, 0, signaling, samples, 0);
        std::uint16_t status;
        __asm { fnstsw status }
        assert((status & 1) == 1 && (_mm_getcsr() & 1) == 0);
        assert(point.input == 17 && std::isnan(point.output));
    }
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

void check_bezier_precision() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    BezierSoundCurve curve{};
    curve.controls[0] = {0, 1};
    curve.controls[1] = {0, 2};
    curve.controls[2] = {1, 4};
    curve.controls[3] = {1, 8};
    curve.range = {-2, 6, 0.125f};
    curve.scale = 2;
    curve.callbacks[0] = reinterpret_cast<const void*>(evaluate_bezier_first_004e9130);
    curve.callbacks[1] = reinterpret_cast<const void*>(evaluate_bezier_cached_004e9180);
    curve.callbacks[2] = reinterpret_cast<const void*>(evaluate_bezier_last_004e9200);
    for (int index = 0; index != 257; ++index) {
        curve.samples[index] = {static_cast<float>(index), static_cast<float>(index * 2)};
    }
    curve.first_input_slope = 1;
    curve.first_output_slope = 2;
    curve.last_input_slope = 3;
    curve.last_output_slope = 4;
    const float inputs[] = {-3, -2, 0, 2, 6, 7};
    const float parameters[] = {-1, 0, 0.1f, 0.5f, 1, 2};
    SoundCurvePoint expected[6], uncached[6];
    for (const std::uint16_t control : {std::uint16_t(0x027F), std::uint16_t(0x037F), std::uint16_t(0x0A7F)}) {
        __asm { fldcw control }
        _mm_setcsr(saved_mxcsr & ~0xE040U);
        curve.cached = 0;
        SoundCurvePoint point;
        assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 0.5f, 0));
        assert(point.input == 2 && point.output == 6.75f);
        for (int index = 0; index != 6; ++index) {
            assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &uncached[index], parameters[index], 0));
        }
        curve.cached = 1;
        for (int index = 0; index != 6; ++index) {
            assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &expected[index], inputs[index], 1));
        }
        for (const auto rounding : {0x2000U, 0x4000U, 0x6000U}) {
            _mm_setcsr((saved_mxcsr & ~0xE040U) | rounding);
            curve.cached = 0;
            assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 0.5f, 0));
            assert(point.input == 2 && point.output == 6.75f);
            for (int index = 0; index != 6; ++index) {
                assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, parameters[index], 0));
                assert(std::memcmp(&point, &uncached[index], sizeof(point)) == 0);
            }
            curve.cached = 1;
            for (int index = 0; index != 6; ++index) {
                assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, inputs[index], 1));
                assert(std::memcmp(&point, &expected[index], sizeof(point)) == 0);
            }
            std::uint16_t current_control, status;
            __asm {
                fnstcw current_control
                fnstsw status
            }
            assert(current_control == control && (status & 0x3800) == 0);
        }
    }
    curve.cached = 0;
    SoundCurvePoint point;
    evaluate_bezier_curve_004e9250(&curve, nullptr, &point, -1, 0);
    assert(point.input == -2 && point.output == 2);
    evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 2, 0);
    assert(point.input == 6 && point.output == 16);
    evaluate_bezier_curve_004e9250(&curve, nullptr, &point,
        std::numeric_limits<float>::quiet_NaN(), 0);
    assert(std::isnan(point.input) && std::isnan(point.output));
    curve.scale = -1;
    evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 0.5f, 0);
    assert(point.input == 2 && point.output == 0);
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

}

void check_sound_curve_callbacks() {
    const double double_constants[] = {2.7182818286, 0.001, 0.00001};
    const std::uint64_t double_bits[] = {0x4005BF0A8B192F43ULL, 0x3F50624DD2F1A9FCULL, 0x3EE4F8B588E368F1ULL};
    for (int index = 0; index != 3; ++index) {
        std::uint64_t bits;
        std::memcpy(&bits, &double_constants[index], 8);
        assert(bits == double_bits[index]);
    }
    const float float_constants[] = {1.0f / 127.0f, 1.0f / 255.0f, 0.001f, 999999.0f};
    const std::uint32_t float_bits[] = {0x3C010204U, 0x3B808081U, 0x3A83126FU, 0x497423F0U};
    for (int index = 0; index != 4; ++index) {
        std::uint32_t bits;
        std::memcpy(&bits, &float_constants[index], 4);
        assert(bits == float_bits[index]);
    }
    BezierSoundCurve bezier{};
    for (int index = 0; index != 257; ++index) {
        bezier.samples[index] = {static_cast<float>(index), static_cast<float>(index * 2)};
    }
    bezier.first_input_slope = 1;
    bezier.first_output_slope = 2;
    bezier.last_input_slope = 3;
    bezier.last_output_slope = 4;
    SoundCurvePoint point{17, 19};
    evaluate_bezier_first_004e9130(&bezier, nullptr, &point, -0.5f, 1);
    assert(point.input == -128 && point.output == -256);
    evaluate_bezier_first_004e9130(&bezier, nullptr, &point, -0.5f, 0);
    assert(point.input == -0.5f && point.output == -256);
    evaluate_bezier_cached_004e9180(&bezier, nullptr, &point, 0.5f, 1);
    assert(point.input == 127.5f && point.output == 255);
    evaluate_bezier_cached_004e9180(&bezier, nullptr, &point, 1, 0);
    assert(point.input == 1 && point.output == 510);
    evaluate_bezier_last_004e9200(&bezier, nullptr, &point, 1.5f, 1);
    assert(point.input == 639 && point.output == 1022);

    ExponentialSoundCurve exponential{};
    exponential.first_output = 10;
    const SoundCurvePoint samples[] = {{3, 2}, {7, 6}};
    point.input = 17;
    evaluate_exponential_boundary_004e9500(&exponential, nullptr, &point, -1, 0, samples, 9);
    assert(point.input == 17 && point.output == 9);
    evaluate_exponential_first_004e9510(&exponential, nullptr, &point, 0, -0.5f, samples, 0);
    assert(point.input == 17 && point.output == 6);
    evaluate_exponential_cached_004e9540(&exponential, nullptr, &point, 0, 0.25f, samples, 0);
    assert(point.input == 17 && point.output == 3);

    LinearSoundCurve linear{};
    linear.first = {2, 4};
    linear.last = {6, 12};
    initialize_linear_curve_004e9c20(&linear, nullptr);
    assert(linear.slope == 2 && linear.intercept == 0);
    assert(evaluate_linear_curve_004e9bd0(&linear, nullptr, &point, 3, 0));
    assert(point.input == 3 && point.output == 6);
    evaluate_linear_curve_004e9bd0(&linear, nullptr, &point, -1, 0);
    assert(point.input == -1 && point.output == 0);
    evaluate_linear_curve_004e9bd0(&linear, nullptr, &point,
        std::numeric_limits<float>::quiet_NaN(), 0);
    assert(std::isnan(point.input) && point.output == 0);
    linear.last.input = linear.first.input;
    linear.first.output = -3;
    initialize_linear_curve_004e9c20(&linear, nullptr);
    assert(linear.slope == 2 && linear.intercept == 0);
    evaluate_linear_curve_004e9bd0(&linear, nullptr, &point, 5, 0);
    assert(point.input == 5 && point.output == 0);
    check_bezier_precision();
    check_exponential_callback_precision();
}

}
