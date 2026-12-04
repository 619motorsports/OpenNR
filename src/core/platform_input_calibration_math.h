#pragma once

#include <cstdint>

namespace nr2003::input_calibration {

struct AxisCurve {
    float quadratic, linear, constant;
    float center_from_low, center_from_high, rounded_high;
};

struct AxisLine {
    float linear, constant;
};

std::uint32_t axis_limit(std::int32_t origin, std::int32_t span, bool upper);
AxisCurve fit_axis_curve(std::int32_t lower, std::int32_t center, std::int32_t upper);
AxisLine fit_axis_line(std::int32_t lower, float upper);
float round_axis_limit(std::int32_t limit);
bool negative_axis_slope(float quadratic, float linear, std::int32_t lower, const float* upper);
bool right_span_is_longer(float left, float right);
bool small_axis_span(std::int32_t span, std::int32_t center);
float evaluate_axis_curve(std::int32_t sample, float quadratic, float linear, float constant);
float reverse_axis_value(float value);

}
