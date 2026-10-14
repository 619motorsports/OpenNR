#include "sound_curves.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>

namespace nr2003::menus {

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
}

}
