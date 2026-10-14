#include "sound_curves.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <xmmintrin.h>

namespace nr2003::menus {

// Compile-only until the complete native table dependencies close.
void check_bezier_initialization_precision() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    BezierSoundCurve curve{};
    curve.table = sound_decoder_type_2_table_006f38b0;
    curve.controls[0] = {0, 1};
    curve.controls[1] = {0, 2};
    curve.controls[2] = {1, 4};
    curve.controls[3] = {1, 8};
    curve.range = {-2, 6, 0.125f};
    curve.scale = 2;
    curve.callbacks[0] = reinterpret_cast<const void*>(evaluate_bezier_first_004e9130);
    curve.callbacks[1] = reinterpret_cast<const void*>(evaluate_bezier_cached_004e9180);
    curve.callbacks[2] = reinterpret_cast<const void*>(evaluate_bezier_last_004e9200);
    const float inputs[] = {-3, -2, 0, 2, 6, 7};
    SoundCurvePoint expected[6], samples[257];
    float slopes[4];
    for (const std::uint16_t control : {std::uint16_t(0x027F), std::uint16_t(0x037F), std::uint16_t(0x0A7F)}) {
        __asm { fldcw control }
        _mm_setcsr(saved_mxcsr & ~0xE040U);
        curve.cached = 0;
        SoundCurvePoint point;
        assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 0.5f, 0));
        assert(point.input == 2 && point.output == 6.75f);
        initialize_bezier_curve_004e93c0(&curve, nullptr);
        assert(curve.cached == 1);
        assert(curve.samples[0].input == -2 && curve.samples[0].output == 2);
        assert(curve.samples[255].input == 6 && curve.samples[255].output == 16);
        assert(std::memcmp(&curve.samples[255], &curve.samples[256], sizeof(SoundCurvePoint)) == 0);
        std::memcpy(samples, curve.samples, sizeof(samples));
        std::memcpy(slopes, &curve.first_output_slope, sizeof(slopes));
        for (int index = 0; index != 6; ++index) {
            assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &expected[index], inputs[index], 1));
        }
        for (const auto rounding : {0x2000U, 0x4000U, 0x6000U}) {
            _mm_setcsr((saved_mxcsr & ~0xE040U) | rounding);
            curve.cached = 0;
            assert(evaluate_bezier_curve_004e9250(&curve, nullptr, &point, 0.5f, 0));
            assert(point.input == 2 && point.output == 6.75f);
            initialize_bezier_curve_004e93c0(&curve, nullptr);
            assert(std::memcmp(samples, curve.samples, sizeof(samples)) == 0);
            assert(std::memcmp(slopes, &curve.first_output_slope, sizeof(slopes)) == 0);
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

// The canonical table keeps this check compile-only with the Bezier check.
void check_exponential_initialization_precision() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    ExponentialSoundCurve curve{};
    curve.table = sound_decoder_type_1_table_006f3884;
    curve.callbacks[0] = reinterpret_cast<const void*>(evaluate_exponential_boundary_004e9500);
    curve.callbacks[1] = reinterpret_cast<const void*>(evaluate_exponential_first_004e9510);
    curve.callbacks[2] = reinterpret_cast<const void*>(evaluate_exponential_cached_004e9540);
    std::uint8_t expected[sizeof(curve)];
    for (const std::uint16_t control : {std::uint16_t(0x027F), std::uint16_t(0x037F), std::uint16_t(0x0A7F)}) {
        __asm { fldcw control }
        for (const auto sign : {1.0f, -1.0f}) {
            for (const auto rounding : {0U, 0x2000U, 0x4000U, 0x6000U}) {
                _mm_setcsr((saved_mxcsr & ~0xE040U) | rounding);
                curve.center = 3;
                curve.plateau_width = 2;
                curve.first_exponent = 1;
                curve.last_exponent = 2;
                curve.first_output = 0;
                curve.last_output = 0;
                curve.center_output = sign;
                initialize_exponential_curve_004e98f0(&curve, nullptr);
                assert(curve.cached == 1 && curve.center == 3 && curve.plateau_width == 2);
                assert(curve.first_exponent == 1 && curve.last_exponent == 2);
                assert(curve.center_output == sign && curve.first_output == 0 && curve.last_output == 0);
                assert(curve.first_range.minimum < 0 && curve.first_range.maximum == 0);
                assert(curve.last_range.minimum == 0 && curve.last_range.maximum > 0);
                assert(curve.first_range.reciprocal > 0 && curve.last_range.reciprocal > 0);
                assert(curve.sample_tables[0] == curve.first_samples && curve.sample_tables[1] == curve.last_samples);
                assert(curve.ranges[0] == &curve.first_range && curve.ranges[1] == &curve.last_range);
                assert(std::memcmp(&curve.first_samples[127], &curve.first_samples[128], sizeof(SoundCurvePoint)) == 0);
                assert(curve.last_samples[128].output == curve.boundary_outputs[1]);
                if (!rounding) std::memcpy(expected, &curve, sizeof(curve));
                else assert(std::memcmp(expected, &curve, sizeof(curve)) == 0);
                std::uint16_t current_control, status;
                __asm {
                    fnstcw current_control
                    fnstsw status
                }
                assert(current_control == control && (status & 0x3800) == 0);
            }
        }
    }
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

}
