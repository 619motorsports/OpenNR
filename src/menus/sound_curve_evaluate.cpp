#include "sound_curves.h"
#include "../core/crt_curve_math.h"

#include <cmath>
#include <cstring>

namespace nr2003::menus {
namespace {

void evaluate_curve(void* curve, const void* const* table, SoundCurvePoint* point, float input) {
    using Evaluate = bool (__thiscall*)(void*, SoundCurvePoint*, float, std::uint8_t);
    reinterpret_cast<Evaluate>(table[1])(curve, point, input, 1);
}

}

bool __fastcall evaluate_bezier_curve_004e9250(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    if (curve->cached) {
        const double normalized = (static_cast<double>(input) - curve->range.minimum) * curve->range.reciprocal;
        const float parameter = static_cast<float>(normalized);
        const int index = (normalized >= 0 ? 1 : 0) - (normalized <= 1 ? 1 : 0);
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, float, std::uint8_t);
        reinterpret_cast<Callback>(curve->callbacks[index + 1])(curve, point, parameter, remap);
        return true;
    }

    if (input < 0) input = 0;
    else if (input > 1) input = 1;
    const double parameter = input;
    const double square = parameter * parameter;
    const double cube = square * parameter;
    const double remaining = 1.0 - parameter;
    const double remaining_square = remaining * remaining;
    const double remaining_cube = remaining_square * remaining;
    const double output = ((remaining_square * curve->controls[1].output * parameter +
        remaining * curve->controls[2].output * square) * 3.0 +
        remaining_cube * curve->controls[0].output + cube * curve->controls[3].output) * curve->scale;
    point->output = static_cast<float>(output);
    point->input = static_cast<float>((static_cast<double>(curve->range.maximum) - curve->range.minimum) *
        ((remaining_square * curve->controls[1].input * parameter +
          remaining * curve->controls[2].input * square) * 3.0 +
         remaining_cube * curve->controls[0].input + cube * curve->controls[3].input) + curve->range.minimum);
    if (point->output < 0) point->output = 0;
    return true;
}

void __fastcall initialize_bezier_curve_004e93c0(BezierSoundCurve* curve, void*) {
    curve->cached = 0;
    for (std::int32_t index = 0; index != 256; ++index) {
        const float input = static_cast<float>(static_cast<double>(index) * (1.0f / 255.0f));
        evaluate_curve(curve, curve->table, &curve->samples[index], input);
    }
    const double first_input = static_cast<double>(curve->samples[1].input) - curve->samples[0].input;
    curve->samples[256] = curve->samples[255];
    curve->cached = 1;
    curve->first_input_slope = static_cast<float>(first_input * 256.0);
    curve->first_output_slope = static_cast<float>(
        (static_cast<double>(curve->samples[1].output) - curve->samples[0].output) * 256.0);
    curve->last_input_slope = static_cast<float>(
        (static_cast<double>(curve->samples[255].input) - curve->samples[254].input) * 256.0);
    curve->last_output_slope = static_cast<float>(
        (static_cast<double>(curve->samples[255].output) - curve->samples[254].output) * 256.0);
}

bool __fastcall evaluate_exponential_curve_004e9570(
    ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t) {
    const double distance = static_cast<double>(input) - curve->center;
    point->input = input;
    const float half_width = static_cast<float>(static_cast<double>(curve->plateau_width) * 0.5);
    if (distance >= -static_cast<double>(half_width) && distance <= half_width) {
        point->output = curve->center_output;
        return true;
    }
    const float shifted = static_cast<float>(distance < -static_cast<double>(half_width)
        ? distance + half_width : distance - half_width);

    if (curve->cached) {
        std::uint32_t bits;
        std::memcpy(&bits, &shifted, 4);
        const auto side = 1U - (bits >> 31);
        const auto* samples = curve->sample_tables[side];
        const auto* range = curve->ranges[side];
        double integral;
        const double fraction = nr2003::core::crt_modf_006c6a24(
            (static_cast<double>(shifted) - range->minimum) * range->reciprocal * 127.0, &integral);
        const auto index = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(nr2003::core::crt_ftol_double(integral)));
        const int outside = index < 0 || index >= 128 ? 1 : 0;
        const int before_first = index == 0 && fraction < 0 ? 1 : 0;
        const int nonnegative = (!outside || before_first) && fraction >= 0 ? 1 : 0;
        const int callback_index = outside + 3 * nonnegative + 2 * before_first;
        std::uintptr_t callback;
        std::memcpy(&callback, reinterpret_cast<const std::uint8_t*>(&curve->boundary_outputs[1]) +
            callback_index * sizeof(callback), sizeof(callback));
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, std::int32_t, float,
            const SoundCurvePoint*, float);
        reinterpret_cast<Callback>(callback)(curve, point, index, static_cast<float>(fraction),
            samples, curve->boundary_outputs[index > 0 ? 1 : 0]);
        return true;
    }

    constexpr double base = 2.7182818286;
    if (input < static_cast<double>(curve->center) - half_width) {
        const double exponent = -static_cast<double>(shifted) * shifted /
            (static_cast<double>(curve->first_exponent) * curve->first_exponent);
        point->output = static_cast<float>((static_cast<double>(curve->center_output) - curve->first_output) *
            nr2003::core::crt_pow_double(base, exponent) + curve->first_output);
    } else if (input > static_cast<double>(curve->center) + half_width) {
        const double exponent = -static_cast<double>(shifted) * shifted /
            (static_cast<double>(curve->last_exponent) * curve->last_exponent);
        point->output = static_cast<float>((static_cast<double>(curve->center_output) - curve->last_output) *
            nr2003::core::crt_pow_double(base, exponent) + curve->last_output);
    } else {
        point->output = curve->center_output;
    }
    return true;
}

float __fastcall exponential_curve_extent_004e9770(ExponentialSoundCurve* curve, void*) {
    const float tolerance_scale = 0.001f;
    float step = static_cast<float>(static_cast<double>(curve->last_exponent) * tolerance_scale * 10.0);
    float position = 0;
    SoundCurvePoint point;
    evaluate_curve(curve, curve->table, &point, 0);
    float previous_output = point.output;
    if (point.output < static_cast<double>(curve->last_output) + 0.001) return position;

    for (;;) {
        float candidate = static_cast<float>(static_cast<double>(position) + step);
        evaluate_curve(curve, curve->table, &point, candidate);
        const double threshold = static_cast<double>(curve->last_output) + 0.001;
        if (!(point.output <= threshold)) {
            position = candidate;
            continue;
        }
        if (std::fabs(static_cast<double>(previous_output) - point.output) < 0.001) return position;

        step = static_cast<float>(static_cast<double>(step) * 0.5);
        candidate = static_cast<float>(static_cast<double>(position) + step);
        evaluate_curve(curve, curve->table, &point, candidate);
        while (point.output <= static_cast<double>(curve->last_output) + 0.001) {
            step = static_cast<float>(static_cast<double>(step) * 0.5);
            candidate = static_cast<float>(static_cast<double>(position) + step);
            evaluate_curve(curve, curve->table, &point, candidate);
        }
        position = candidate;
        previous_output = point.output;
        step = static_cast<float>(static_cast<double>(step) * 0.5);
    }
}

void __fastcall initialize_exponential_curve_004e98f0(ExponentialSoundCurve* curve, void*) {
    const float first_output = curve->first_output;
    const float last_output = curve->last_output;
    const float center = curve->center;
    const float first_exponent = curve->first_exponent;
    const float last_exponent = curve->last_exponent;
    const float center_output = curve->center_output;
    const float plateau_width = curve->plateau_width;
    curve->cached = 0;
    curve->center = 0;
    curve->plateau_width = 0;
    if (center_output < 0) {
        curve->center_output = -curve->center_output;
        curve->first_output = -curve->first_output;
        curve->last_output = -curve->last_output;
    }
    curve->last_output = first_output;
    curve->last_exponent = curve->first_exponent;
    const double first_extent = exponential_curve_extent_004e9770(curve, nullptr);
    curve->first_range.minimum = static_cast<float>(-first_extent);
    curve->first_range.maximum = 0;
    curve->first_range.reciprocal = !(first_extent < 0.00001)
        ? static_cast<float>(1.0 / first_extent) : 999999.0f;
    for (std::int32_t index = 0; index != 128; ++index) {
        const float input = static_cast<float>(static_cast<double>(index) * (1.0f / 127.0f) *
            -curve->first_range.minimum + curve->first_range.minimum);
        evaluate_curve(curve, curve->table, &curve->first_samples[index], input);
    }

    curve->last_output = last_output;
    curve->last_exponent = last_exponent;
    curve->last_range.minimum = 0;
    const double last_extent = exponential_curve_extent_004e9770(curve, nullptr);
    curve->last_range.maximum = static_cast<float>(last_extent);
    const double last_span = last_extent - curve->last_range.minimum;
    curve->last_range.reciprocal = !(last_span < 0.00001)
        ? static_cast<float>(1.0 / last_span) : 999999.0f;
    for (std::int32_t index = 0; index != 128; ++index) {
        const float input = static_cast<float>(static_cast<double>(index) * (1.0f / 127.0f) *
            curve->last_range.maximum);
        evaluate_curve(curve, curve->table, &curve->last_samples[index], input);
    }

    curve->first_samples[128] = curve->first_samples[127];
    curve->sample_tables[0] = curve->first_samples;
    curve->sample_tables[1] = curve->last_samples;
    curve->ranges[1] = &curve->last_range;
    curve->boundary_outputs[0] = curve->first_output;
    curve->last_samples[128].input = static_cast<float>(128.0 * (1.0f / 127.0f) + curve->last_samples[127].input);
    curve->center = center;
    curve->last_samples[128].output = curve->last_output;
    curve->boundary_outputs[1] = curve->last_output;
    curve->first_output = first_output;
    curve->plateau_width = plateau_width;
    curve->first_exponent = first_exponent;
    curve->ranges[0] = &curve->first_range;
    curve->last_exponent = last_exponent;
    curve->last_output = last_output;
    curve->cached = 1;
    if (center_output < 0) {
        curve->center_output = -curve->center_output;
        curve->first_output = -first_output;
        curve->last_output = -last_output;
    }
}

}
