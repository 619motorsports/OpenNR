#include "sound_curves.h"
#include "../core/crt_curve_math.h"
#include "../physics/track_coordinates.h"
#include "../core/filter_startup.h"
#include <cstring>
#include "../core/task_clock_math.h"
#include "../physics/track_initialization.h"
#include "../physics/track_fields.h"
#include "../physics/track_links.h"
#include "../physics/track_surface_population.h"
#include <cmath>
#include "resource_objects.h"

// === src/menus/sound_curve_callbacks.cpp ===
namespace nr2003::menus {

// Main 004E9130.
void __fastcall evaluate_bezier_first_004e9130(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    point->output = static_cast<float>(
        static_cast<double>(input) * static_cast<double>(curve->first_output_slope) *
        static_cast<double>(bezier_curve_slope_scale_006f3814) +
        static_cast<double>(curve->samples[0].output));
    if (remap) {
        point->input = static_cast<float>(
            static_cast<double>(input) * static_cast<double>(curve->first_input_slope) *
            static_cast<double>(bezier_curve_slope_scale_006f3814) +
            static_cast<double>(curve->samples[0].input));
    } else {
        point->input = input;
    }
}

// Main 004E9180.
void __fastcall evaluate_bezier_cached_004e9180(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    double integral = 0.0;
    const double fraction = nr2003::core::crt_modf_006c6a24(
        static_cast<double>(input) * bezier_curve_sample_scale_006f3818, &integral);
    const auto index = static_cast<std::int32_t>(integral);
    const auto& s0 = curve->samples[index];
    const auto& s1 = curve->samples[index + 1];
    point->output = static_cast<float>(
        (static_cast<double>(s1.output) - static_cast<double>(s0.output)) * fraction +
        static_cast<double>(s0.output));
    if (remap) {
        point->input = static_cast<float>(
            (static_cast<double>(s1.input) - static_cast<double>(s0.input)) * fraction +
            static_cast<double>(s0.input));
    } else {
        point->input = input;
    }
}

// Main 004E9200.
void __fastcall evaluate_bezier_last_004e9200(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    const double delta = static_cast<double>(input) - static_cast<double>(nr::physics::track_one_006e97d8);
    point->output = static_cast<float>(
        delta * static_cast<double>(curve->last_output_slope) *
        static_cast<double>(bezier_curve_slope_scale_006f3814) +
        static_cast<double>(curve->samples[255].output));
    if (remap) {
        point->input = static_cast<float>(
            delta * static_cast<double>(curve->last_input_slope) *
            static_cast<double>(bezier_curve_slope_scale_006f3814) +
            static_cast<double>(curve->samples[255].input));
    } else {
        point->input = input;
    }
}

// Main 004E9500.
void __fastcall evaluate_exponential_boundary_004e9500(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t, float,
    const SoundCurvePoint*, float boundary) {
    point->output = boundary;
}

// Main 004E9510.
void __fastcall evaluate_exponential_first_004e9510(
    ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    const double s = static_cast<double>(samples[index].output);
    point->output = static_cast<float>(
        s - (static_cast<double>(curve->first_output) - s) * static_cast<double>(fraction));
}

// Main 004E9540.
void __fastcall evaluate_exponential_cached_004e9540(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    const double s0 = static_cast<double>(samples[index].output);
    const double s1 = static_cast<double>(samples[index + 1].output);
    point->output = static_cast<float>((s1 - s0) * static_cast<double>(fraction) + s0);
}

}

// === src/menus/sound_curve_linear.cpp ===
namespace nr2003::menus {

void __fastcall initialize_linear_curve_004e9c20(LinearSoundCurve* curve, void*) {
    if (curve->first.input == curve->last.input) return;
    const double slope = (static_cast<double>(curve->last.output) - curve->first.output) /
        (static_cast<double>(curve->last.input) - curve->first.input);
    curve->slope = static_cast<float>(slope);
    curve->intercept = static_cast<float>(curve->first.output - slope * curve->first.input);
}

bool __fastcall evaluate_linear_curve_004e9bd0(
    LinearSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t) {
    point->input = input;
    const double output = curve->first.input == curve->last.input ? curve->first.output
        : static_cast<double>(input) * curve->slope + curve->intercept;
    point->output = static_cast<float>(output);
    if (!(output >= 0)) point->output = 0;
    return true;
}

}

// === src/menus/sound_curve_parameters.cpp ===
namespace nr2003::menus {
namespace {

void copy_words(void* destination, const void* source, std::size_t count) {
    auto* output = static_cast<std::uint8_t*>(destination);
    const auto* input = static_cast<const std::uint8_t*>(source);
    for (std::size_t index = 0; index != count; ++index) {
        std::uint32_t word;
        std::memcpy(&word, input + index * 4, 4);
        std::memcpy(output + index * 4, &word, 4);
    }
}

void initialize_curve(void* curve, const void* const* table) {
    using Initialize = void (__thiscall*)(void*);
    reinterpret_cast<Initialize>(const_cast<void*>(table[0]))(curve);
}

void update_bezier_range(BezierSoundCurve* curve) {
    curve->range.reciprocal = curve->range.maximum != curve->range.minimum
        ? static_cast<float>(1.0 / (static_cast<double>(curve->range.maximum) - curve->range.minimum)) : 1.0f;
    initialize_curve(curve, curve->table);
}

}

void __fastcall read_linear_curve_004e9c50(LinearSoundCurve* curve, void*, ::PapyFile* file, std::int32_t) {
    nr2003::core::file_read_exact_005cfdb6(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->first, 0x14);
    initialize_curve(curve, curve->table);
}
void __fastcall write_linear_curve_004e9c70(LinearSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->first, 0x14);
}
void __fastcall copy_parameters_linear_curve_004ea630(LinearSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, &curve->first, 5);
    const std::uint32_t kind = 0;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_linear_curve_004ea650(LinearSoundCurve* curve, void*, void* record) {
    const auto* table = curve->table;
    copy_words(&curve->first, static_cast<std::uint8_t*>(record) + 4, 5);
    initialize_curve(curve, table);
}
void __fastcall bounds_linear_curve_004ea670(LinearSoundCurve* curve, void*, float* bounds) {
    if (curve->first.input < curve->last.input) {
        bounds[0] = curve->first.input;
        bounds[1] = curve->last.input;
    } else {
        bounds[0] = curve->last.input;
        bounds[1] = curve->first.input;
    }
}
float __fastcall scale_linear_curve_004ea6a0(LinearSoundCurve* curve, void*) { return curve->scale; }

void __fastcall read_bezier_curve_004e9480(BezierSoundCurve* curve, void*, ::PapyFile* file, std::int32_t) {
    auto* native_file = reinterpret_cast<nr2003::core::PapyFile*>(file);
    nr2003::core::file_read_exact_005cfdb6(native_file, curve->controls, 0x30);
    nr2003::core::file_read_exact_005cfdb6(native_file, curve->controls, 0x30);
    update_bezier_range(curve);
}
void __fastcall write_bezier_curve_004e94e0(BezierSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), curve->controls, 0x30);
}
void __fastcall copy_parameters_bezier_curve_004ea4b0(BezierSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, curve->controls, 12);
    const std::uint32_t kind = 2;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_bezier_curve_004ea4d0(BezierSoundCurve* curve, void*, void* record) {
    copy_words(curve->controls, static_cast<std::uint8_t*>(record) + 4, 12);
    update_bezier_range(curve);
}
void __fastcall bounds_bezier_curve_004ea520(BezierSoundCurve* curve, void*, float* bounds) {
    copy_words(bounds, &curve->range, 3);
}
float __fastcall scale_bezier_curve_004ea540(BezierSoundCurve* curve, void*) { return curve->scale; }
bool __fastcall flag_bezier_curve_004ea550(BezierSoundCurve*, void*) { return false; }
bool __fastcall set_flag_bezier_curve_004ea560(BezierSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_bezier_curve_004ea570(BezierSoundCurve*, void*, void*, std::uint32_t) {}

void __fastcall read_exponential_curve_004e9b60(
    ExponentialSoundCurve* curve, void*, ::PapyFile* file, std::int32_t version) {
    if (version < 3) {
        nr2003::core::file_read_exact_005cfdb6(
            reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x18);
        curve->plateau_width = 0;
    } else {
        nr2003::core::file_read_exact_005cfdb6(
            reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x1C);
    }
    initialize_curve(curve, curve->table);
}
void __fastcall write_exponential_curve_004e9bb0(ExponentialSoundCurve* curve, void*, ::PapyFile* file) {
    nr2003::core::file_write_005cfd2c(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &curve->center, 0x1C);
}
void __fastcall copy_parameters_exponential_curve_004ea580(ExponentialSoundCurve* curve, void*, void* record) {
    copy_words(static_cast<std::uint8_t*>(record) + 4, &curve->center, 7);
    const std::uint32_t kind = 1;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_exponential_curve_004ea5a0(ExponentialSoundCurve* curve, void*, void* record) {
    const auto* table = curve->table;
    copy_words(&curve->center, static_cast<std::uint8_t*>(record) + 4, 7);
    initialize_curve(curve, table);
}
void __fastcall bounds_exponential_curve_004ea5c0(ExponentialSoundCurve* curve, void*, float* bounds) {
    const double half_width = static_cast<double>(curve->plateau_width) * 0.5;
    bounds[0] = static_cast<float>(curve->first_range.minimum + static_cast<double>(curve->center) - half_width);
    bounds[1] = static_cast<float>(curve->last_range.maximum + static_cast<double>(curve->center) + half_width);
}
float __fastcall scale_exponential_curve_004ea5f0(ExponentialSoundCurve* curve, void*) { return curve->center_output; }
bool __fastcall flag_exponential_curve_004ea600(ExponentialSoundCurve*, void*) { return false; }
bool __fastcall set_flag_exponential_curve_004ea610(ExponentialSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_exponential_curve_004ea620(ExponentialSoundCurve*, void*, void*, std::uint32_t) {}

void __fastcall initialize_neutral_curve_004ea6b0(void*, void*) {}
bool __fastcall evaluate_neutral_curve_004ea6c0(void*, void*, SoundCurvePoint* point, float, std::uint8_t) {
    point->output = 1;
    return false;
}
void __fastcall read_neutral_curve_004ea6d0(void*, void*, ::PapyFile*, std::int32_t) {}
void __fastcall write_neutral_curve_004ea6e0(void*, void*, ::PapyFile*) {}
void __fastcall copy_parameters_neutral_curve_004ea6f0(void*, void*, void* record) {
    const std::uint32_t kind = 3;
    std::memcpy(record, &kind, 4);
}
void __fastcall set_parameters_neutral_curve_004ea700(void*, void*, void*) {}
void __fastcall bounds_neutral_curve_004ea710(void*, void*, float* bounds) {
    bounds[0] = 0;
    bounds[1] = 0;
}
float __fastcall scale_neutral_curve_004ea730(void*, void*) { return 1; }
bool __fastcall flag_neutral_curve_004ea740(void*, void*) { return false; }
bool __fastcall set_flag_neutral_curve_004ea750(void*, void*, std::uint32_t) { return false; }
void __fastcall extra_neutral_curve_004ea760(void*, void*, void*, std::uint32_t) {}

}

// === src/menus/sound_curve_evaluate.cpp ===
namespace nr2003::menus {

const double exponential_curve_base_006f3828 = 2.7182818286;
const float exponential_curve_sample_scale_006f3830 = 127.0f;
const float bezier_curve_slope_scale_006f3814 = 256.0f;
const double bezier_curve_sample_scale_006f3818 = 255.0;
const float bezier_curve_sample_step_006f3820 = 1.0f / 255.0f;
const float exponential_curve_negative_one_006ea4a8 = -1.0f;
const double exponential_curve_span_limit_006efdf0 = 0.00001;
const float exponential_curve_sample_step_006f3834 = 1.0f / 127.0f;

namespace {

void evaluate_curve(void* curve, const void* const* table, SoundCurvePoint* point, float input) {
    using Evaluate = bool (__thiscall*)(void*, SoundCurvePoint*, float, std::uint8_t);
    reinterpret_cast<Evaluate>(const_cast<void*>(table[1]))(curve, point, input, 1);
}

float float_from_words(const void* raw) {
    float value = 0.0f;
    std::memcpy(&value, raw, sizeof(value));
    return value;
}

double double_from_words(const void* raw) {
    double value = 0.0;
    std::memcpy(&value, raw, sizeof(value));
    return value;
}

}

// Main 004E9250.
bool __fastcall evaluate_bezier_curve_004e9250(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_field_three_006ea62c;
    if (curve->cached) {
        const double scaled = (static_cast<double>(input) - static_cast<double>(curve->range.minimum)) *
            static_cast<double>(curve->range.reciprocal);
        const float parameter = static_cast<float>(scaled);
        const int at_most_one = (scaled <= static_cast<double>(track_one_006e97d8)) ? 1 : 0;
        const int negative = (scaled < static_cast<double>(track_zero_006ea454) || !(scaled == scaled)) ? 1 : 0;
        const int index = (negative == 0 ? 1 : 0) - at_most_one;
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, float, std::uint8_t);
        reinterpret_cast<Callback>(const_cast<void*>(curve->callbacks[index + 1]))(curve, point, parameter, remap);
        return true;
    }

    if (input < track_zero_006ea454) input = 0.0f;
    else if (input > track_one_006e97d8) input = 1.0f;

    const double t = static_cast<double>(input);
    const double t2 = t * t;
    const double t3 = t2 * t;
    const double u = static_cast<double>(track_one_006e97d8) - t;
    const double u2 = u * u;
    const double u3 = u2 * u;

    float three = 0.0f;
    std::memcpy(&three, &track_field_three_006ea62c, sizeof(three));
    const double y =
        (((u * static_cast<double>(curve->controls[2].output) * t2 +
           u2 * static_cast<double>(curve->controls[1].output) * t) *
          static_cast<double>(three)) +
         u3 * static_cast<double>(curve->controls[0].output) +
         t3 * static_cast<double>(curve->controls[3].output)) *
        static_cast<double>(curve->scale);
    const float output = static_cast<float>(y);
    point->output = output;

    const double x_norm =
        (((u * static_cast<double>(curve->controls[2].input) * t2 +
           u2 * static_cast<double>(curve->controls[1].input) * t) *
          static_cast<double>(three)) +
         u3 * static_cast<double>(curve->controls[0].input) +
         t3 * static_cast<double>(curve->controls[3].input));
    point->input = static_cast<float>(
        x_norm * (static_cast<double>(curve->range.maximum) - static_cast<double>(curve->range.minimum)) +
        static_cast<double>(curve->range.minimum));

    if (output < track_zero_006ea454) point->output = 0.0f;
    return true;
}

// Main 004E93C0.
void __fastcall initialize_bezier_curve_004e93c0(BezierSoundCurve* curve, void*) {
    curve->cached = 0;
    for (std::int32_t index = 0; index != 256; ++index) {
        const float input = static_cast<float>(
            static_cast<double>(index) * static_cast<double>(bezier_curve_sample_step_006f3820));
        evaluate_curve(curve, curve->table, &curve->samples[index], input);
    }
    curve->samples[256] = curve->samples[255];
    curve->cached = 1;
    curve->first_input_slope = static_cast<float>(
        (static_cast<double>(curve->samples[1].input) - static_cast<double>(curve->samples[0].input)) *
        static_cast<double>(bezier_curve_slope_scale_006f3814));
    curve->first_output_slope = static_cast<float>(
        (static_cast<double>(curve->samples[1].output) - static_cast<double>(curve->samples[0].output)) *
        static_cast<double>(bezier_curve_slope_scale_006f3814));
    curve->last_input_slope = static_cast<float>(
        (static_cast<double>(curve->samples[255].input) - static_cast<double>(curve->samples[254].input)) *
        static_cast<double>(bezier_curve_slope_scale_006f3814));
    curve->last_output_slope = static_cast<float>(
        (static_cast<double>(curve->samples[255].output) - static_cast<double>(curve->samples[254].output)) *
        static_cast<double>(bezier_curve_slope_scale_006f3814));
}

// Main 004E9570.
bool __fastcall evaluate_exponential_curve_004e9570(
    ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t) {
    using nr::physics::track_half_006ea44c;
    using nr::physics::track_constant_006ea4b0;
    using nr2003::core::crt_modf_006c6a24;

    const double delta = static_cast<double>(input) - static_cast<double>(curve->center);
    point->input = input;
    const double raw_half_width = static_cast<double>(curve->plateau_width) * static_cast<double>(track_half_006ea44c);
    const float half_width = static_cast<float>(raw_half_width);
    const bool below_plateau = (delta < -raw_half_width) || !(delta == delta) || !(raw_half_width == raw_half_width);
    if (!below_plateau && delta <= static_cast<double>(half_width)) {
        point->output = curve->center_output;
        return true;
    }
    const float shifted = (delta < -raw_half_width)
        ? static_cast<float>(static_cast<double>(half_width) + delta)
        : static_cast<float>(delta - static_cast<double>(half_width));

    if (curve->cached) {
        std::uint32_t bits;
        std::memcpy(&bits, &shifted, 4);
        const auto side = 1U - (bits >> 31);
        const auto* samples = curve->sample_tables[side];
        const auto* range = curve->ranges[side];
        double integral = 0.0;
        const double scaled =
            (static_cast<double>(shifted) - static_cast<double>(range->minimum)) *
            static_cast<double>(range->reciprocal) *
            static_cast<double>(exponential_curve_sample_scale_006f3830);
        const double raw_fraction = crt_modf_006c6a24(scaled, &integral);
        const auto index = static_cast<std::int32_t>(integral);
        const double zero_limit = double_from_words(track_constant_006ea4b0);
        const int outside = index < 0 || index >= 128 ? 1 : 0;
        const int before_first = (index == 0 && raw_fraction < zero_limit) ? 1 : 0;
        int negative = 1;
        if (!outside || before_first) {
            negative = (raw_fraction < zero_limit || !(raw_fraction == raw_fraction)) ? 1 : 0;
        }
        const int nonnegative = negative == 0 ? 1 : 0;
        const int callback_index = outside + 3 * nonnegative + 2 * before_first;
        std::uintptr_t callback;
        const auto* callback_address = reinterpret_cast<const std::uint8_t*>(&curve->boundary_outputs[1]) +
            callback_index * sizeof(callback);
        std::memcpy(&callback, callback_address, sizeof(callback));
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, std::int32_t, float,
            const SoundCurvePoint*, float);
        reinterpret_cast<Callback>(callback)(curve, point, index, static_cast<float>(raw_fraction),
            samples, curve->boundary_outputs[index > 0 ? 1 : 0]);
        return true;
    }

    const bool first = (static_cast<double>(curve->center) - static_cast<double>(half_width)) > static_cast<double>(input);
    if (!first) {
        const bool last = (static_cast<double>(half_width) + static_cast<double>(curve->center)) < static_cast<double>(input);
        if (!last) {
            point->output = curve->center_output;
            return true;
        }
    }
    const float exponent = first ? curve->first_exponent : curve->last_exponent;
    const float endpoint = first ? curve->first_output : curve->last_output;
    const double power = -(static_cast<double>(shifted) * static_cast<double>(shifted)) /
        (static_cast<double>(exponent) * static_cast<double>(exponent));
    point->output = static_cast<float>(
        std::pow(exponential_curve_base_006f3828, power) *
        (static_cast<double>(curve->center_output) - static_cast<double>(endpoint)) +
        static_cast<double>(endpoint));
    return true;
}

// Main 004E9770.
float __fastcall exponential_curve_extent_004e9770(ExponentialSoundCurve* curve, void*) {
    using nr::physics::surface_milli_006ea67c;
    using nr::physics::track_constant_006ea478;
    using nr::physics::track_link_constant_006ed098;
    using nr::physics::track_half_006ea44c;

    const double link_epsilon = double_from_words(track_link_constant_006ed098);
    float milli = 0.0f;
    std::memcpy(&milli, &surface_milli_006ea67c, sizeof(milli));
    float step = static_cast<float>(
        static_cast<double>(curve->last_exponent) *
        static_cast<double>(milli) *
        static_cast<double>(float_from_words(track_constant_006ea478)));
    float position = 0.0f;
    SoundCurvePoint point;
    evaluate_curve(curve, curve->table, &point, 0.0f);
    float previous_output = point.output;
    const auto threshold = [&]() -> double {
        return static_cast<double>(curve->last_output) + link_epsilon;
    };
    if (threshold() > static_cast<double>(point.output)) return position;

    for (;;) {
        float candidate = static_cast<float>(static_cast<double>(position) + static_cast<double>(step));
        evaluate_curve(curve, curve->table, &point, candidate);
        if (threshold() < static_cast<double>(point.output) || !(point.output == point.output)) {
            position = candidate;
            continue;
        }
        if (std::fabs(static_cast<double>(previous_output) - static_cast<double>(point.output)) <
            link_epsilon) {
            return position;
        }
        do {
            step = static_cast<float>(static_cast<double>(step) * static_cast<double>(track_half_006ea44c));
            candidate = static_cast<float>(static_cast<double>(position) + static_cast<double>(step));
            evaluate_curve(curve, curve->table, &point, candidate);
        } while (!(threshold() < static_cast<double>(point.output) || !(point.output == point.output)));
        position = candidate;
        previous_output = point.output;
        step = static_cast<float>(static_cast<double>(step) * static_cast<double>(track_half_006ea44c));
    }
}

// Main 004E98F0.
void __fastcall initialize_exponential_curve_004e98f0(ExponentialSoundCurve* curve, void*) {
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_one_006e97d8;

    const float center = curve->center;
    const float first_exponent = curve->first_exponent;
    const float first_output = curve->first_output;
    const float last_exponent = curve->last_exponent;
    const float last_output = curve->last_output;
    const float center_output = curve->center_output;
    const float plateau_width = curve->plateau_width;
    const bool negative = center_output < track_zero_006ea454;
    curve->cached = 0;
    curve->center = 0.0f;
    curve->plateau_width = 0.0f;
    if (negative) {
        curve->center_output *= exponential_curve_negative_one_006ea4a8;
        curve->first_output *= exponential_curve_negative_one_006ea4a8;
        curve->last_output *= exponential_curve_negative_one_006ea4a8;
    }
    curve->last_output = first_output;
    curve->last_exponent = curve->first_exponent;
    const float first_extent = exponential_curve_extent_004e9770(curve, nullptr);
    curve->first_range.maximum = 0.0f;
    curve->first_range.minimum = -first_extent;
    if (static_cast<double>(first_extent) < exponential_curve_span_limit_006efdf0) {
        const std::uint32_t max_recip = 0x497423F0u;
        std::memcpy(&curve->first_range.reciprocal, &max_recip, sizeof(max_recip));
    } else {
        curve->first_range.reciprocal = static_cast<float>(
            static_cast<double>(track_one_006e97d8) / static_cast<double>(first_extent));
    }
    for (std::int32_t index = 0; index != 128; ++index) {
        const float input = static_cast<float>(
            static_cast<double>(index) * static_cast<double>(exponential_curve_sample_step_006f3834) *
            static_cast<double>(-curve->first_range.minimum) +
            static_cast<double>(curve->first_range.minimum));
        evaluate_curve(curve, curve->table, &curve->first_samples[index], input);
    }

    curve->last_output = last_output;
    curve->last_exponent = last_exponent;
    curve->last_range.minimum = 0.0f;
    const float last_extent = exponential_curve_extent_004e9770(curve, nullptr);
    curve->last_range.maximum = last_extent;
    const double last_span = static_cast<double>(last_extent) - static_cast<double>(curve->last_range.minimum);
    if (last_span < exponential_curve_span_limit_006efdf0) {
        const std::uint32_t max_recip = 0x497423F0u;
        std::memcpy(&curve->last_range.reciprocal, &max_recip, sizeof(max_recip));
    } else {
        curve->last_range.reciprocal = static_cast<float>(
            static_cast<double>(track_one_006e97d8) / last_span);
    }
    for (std::int32_t index = 0; index != 128; ++index) {
        const float input = static_cast<float>(
            static_cast<double>(index) * static_cast<double>(exponential_curve_sample_step_006f3834) *
            static_cast<double>(curve->last_range.maximum));
        evaluate_curve(curve, curve->table, &curve->last_samples[index], input);
    }

    curve->first_samples[128] = curve->first_samples[127];
    curve->last_samples[128].input = static_cast<float>(
        128.0 * static_cast<double>(exponential_curve_sample_step_006f3834) +
        static_cast<double>(curve->last_samples[127].input));
    curve->last_samples[128].output = curve->last_output;
    curve->sample_tables[0] = curve->first_samples;
    curve->sample_tables[1] = curve->last_samples;
    curve->ranges[0] = &curve->first_range;
    curve->ranges[1] = &curve->last_range;
    curve->boundary_outputs[0] = curve->first_output;
    curve->boundary_outputs[1] = curve->last_output;
    curve->center = center;
    curve->first_output = first_output;
    curve->plateau_width = plateau_width;
    curve->first_exponent = first_exponent;
    curve->last_exponent = last_exponent;
    curve->last_output = last_output;
    curve->cached = 1;
    if (center_output < track_zero_006ea454) {
        curve->center_output *= exponential_curve_negative_one_006ea4a8;
        curve->first_output = first_output * exponential_curve_negative_one_006ea4a8;
        curve->last_output = last_output * exponential_curve_negative_one_006ea4a8;
    }
}

}

// === src/menus/sound_curve_tables.cpp ===
namespace nr2003::menus {

const void* const sound_decoder_type_4_table_006f3838[] = {
    reinterpret_cast<const void*>(initialize_neutral_curve_004ea6b0),
    reinterpret_cast<const void*>(evaluate_neutral_curve_004ea6c0),
    reinterpret_cast<const void*>(read_neutral_curve_004ea6d0),
    reinterpret_cast<const void*>(write_neutral_curve_004ea6e0),
    reinterpret_cast<const void*>(copy_parameters_neutral_curve_004ea6f0),
    reinterpret_cast<const void*>(set_parameters_neutral_curve_004ea700),
    reinterpret_cast<const void*>(bounds_neutral_curve_004ea710),
    reinterpret_cast<const void*>(scale_neutral_curve_004ea730),
    reinterpret_cast<const void*>(flag_neutral_curve_004ea740),
    reinterpret_cast<const void*>(set_flag_neutral_curve_004ea750),
    reinterpret_cast<const void*>(extra_neutral_curve_004ea760)
};

const void* const sound_decoder_type_0_table_006f3864[] = {
    reinterpret_cast<const void*>(initialize_linear_curve_004e9c20),
    reinterpret_cast<const void*>(evaluate_linear_curve_004e9bd0),
    reinterpret_cast<const void*>(read_linear_curve_004e9c50),
    reinterpret_cast<const void*>(write_linear_curve_004e9c70),
    reinterpret_cast<const void*>(copy_parameters_linear_curve_004ea630),
    reinterpret_cast<const void*>(set_parameters_linear_curve_004ea650),
    reinterpret_cast<const void*>(bounds_linear_curve_004ea670),
    reinterpret_cast<const void*>(scale_linear_curve_004ea6a0)
};

const void* const sound_decoder_type_1_table_006f3884[] = {
    reinterpret_cast<const void*>(initialize_exponential_curve_004e98f0),
    reinterpret_cast<const void*>(evaluate_exponential_curve_004e9570),
    reinterpret_cast<const void*>(read_exponential_curve_004e9b60),
    reinterpret_cast<const void*>(write_exponential_curve_004e9bb0),
    reinterpret_cast<const void*>(copy_parameters_exponential_curve_004ea580),
    reinterpret_cast<const void*>(set_parameters_exponential_curve_004ea5a0),
    reinterpret_cast<const void*>(bounds_exponential_curve_004ea5c0),
    reinterpret_cast<const void*>(scale_exponential_curve_004ea5f0),
    reinterpret_cast<const void*>(flag_exponential_curve_004ea600),
    reinterpret_cast<const void*>(set_flag_exponential_curve_004ea610),
    reinterpret_cast<const void*>(extra_exponential_curve_004ea620)
};

const void* const sound_decoder_type_2_table_006f38b0[] = {
    reinterpret_cast<const void*>(initialize_bezier_curve_004e93c0),
    reinterpret_cast<const void*>(evaluate_bezier_curve_004e9250),
    reinterpret_cast<const void*>(read_bezier_curve_004e9480),
    reinterpret_cast<const void*>(write_bezier_curve_004e94e0),
    reinterpret_cast<const void*>(copy_parameters_bezier_curve_004ea4b0),
    reinterpret_cast<const void*>(set_parameters_bezier_curve_004ea4d0),
    reinterpret_cast<const void*>(bounds_bezier_curve_004ea520),
    reinterpret_cast<const void*>(scale_bezier_curve_004ea540),
    reinterpret_cast<const void*>(flag_bezier_curve_004ea550),
    reinterpret_cast<const void*>(set_flag_bezier_curve_004ea560),
    reinterpret_cast<const void*>(extra_bezier_curve_004ea570)
};

const void* const sound_decoder_base_table_006f38dc[] = {
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0),
    reinterpret_cast<const void*>(pure_call_006c4ac0)
};

}
