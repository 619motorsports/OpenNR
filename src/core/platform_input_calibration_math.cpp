#include "../platform/msvc_alias.h"
#include "platform_input_calibration_math.h"

#pragma STDC FENV_ACCESS ON
#if defined(NR2003_INPUT_CALIBRATION_X87)
NR_ASSERT_X87_80();
#endif

namespace nr2003::input_calibration {

std::uint32_t axis_limit(std::int32_t origin, std::int32_t span, bool upper) {
    constexpr double margin = 0.02;
    constexpr double bias = 0.5;
    const auto offset = static_cast<long double>(span) * margin;
    const auto position = static_cast<long double>(origin);
    const auto limit = upper ? (position + bias) - offset : (offset + position) + bias;
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(limit));
}

// Server 005D05E5. The two distances and upper limit have separate float stores.
AxisCurve fit_axis_curve(std::int32_t lower, std::int32_t center, std::int32_t upper) {
    const auto lo = static_cast<long double>(lower);
    const auto mid = static_cast<long double>(center);
    const auto hi = static_cast<long double>(upper);
    const volatile float hi_single = static_cast<float>(hi);
    const volatile float from_low = static_cast<float>(mid - lo);
    const volatile float from_high = static_cast<float>(mid - hi);
    const auto divisor = ((lo - hi_single) * from_low) * from_high;
    const auto inverse = 1.0L / (divisor < 1.0L ? 1.0L : divisor);
    const auto lo_sq = lo * lo;
    const auto hi_sq = static_cast<long double>(hi_single) * hi_single;
    const auto mid_sq = mid * mid;
    return {
        static_cast<float>((((mid + mid) - lo) - hi_single) * inverse),
        static_cast<float>(((lo_sq + hi_sq) - (mid_sq + mid_sq)) * inverse),
        static_cast<float>(((((hi_single + lo) * mid - lo_sq) - hi_sq) * inverse) * mid),
        from_low, from_high, hi_single,
    };
}

AxisLine fit_axis_line(std::int32_t lower, float upper) {
    const auto lo = static_cast<long double>(lower);
    const auto hi = static_cast<long double>(upper);
    const auto slope = hi <= lo ? 0.0L : 1.0L / (hi - lo);
    return {static_cast<float>(slope), static_cast<float>(-(slope * lo))};
}

float round_axis_limit(std::int32_t limit) {
    return static_cast<float>(static_cast<long double>(limit));
}

bool negative_axis_slope(float quadratic, float linear, std::int32_t lower, const float* upper) {
    const auto endpoint = upper ? static_cast<long double>(*upper) : static_cast<long double>(lower);
    const auto quadratic_term = endpoint * quadratic;
    return ((quadratic_term + quadratic_term) + linear) < 0.0L;
}

bool right_span_is_longer(float left, float right) {
    return static_cast<long double>(right) * right > static_cast<long double>(left) * left;
}

bool small_axis_span(std::int32_t span, std::int32_t center) {
    return static_cast<long double>(span) / (center ? center : 1) < 0.2f;
}

float evaluate_axis_curve(std::int32_t sample, float quadratic, float linear, float constant) {
    const auto x = static_cast<long double>(sample);
    return static_cast<float>(((x * quadratic + linear) * x) + constant);
}

float reverse_axis_value(float value) {
    return static_cast<float>(1.0L - value);
}

}
