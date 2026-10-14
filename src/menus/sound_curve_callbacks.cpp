#include "sound_curves.h"
#include "../core/crt_curve_math.h"

namespace nr2003::menus {

void __fastcall evaluate_bezier_first_004e9130(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    point->output = static_cast<float>(
        static_cast<double>(input) * curve->first_output_slope * 256.0 + curve->samples[0].output);
    point->input = remap ? static_cast<float>(
        static_cast<double>(input) * curve->first_input_slope * 256.0 + curve->samples[0].input) : input;
}

void __fastcall evaluate_bezier_cached_004e9180(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    double integral;
    const double fraction = nr2003::core::crt_modf_006c6a24(static_cast<double>(input) * 255.0, &integral);
    const auto index = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(nr2003::core::crt_ftol_double(integral)));
    const auto& first = curve->samples[index];
    const auto& next = curve->samples[index + 1];
    point->output = static_cast<float>((static_cast<double>(next.output) - first.output) * fraction + first.output);
    point->input = remap ? static_cast<float>(
        (static_cast<double>(next.input) - first.input) * fraction + first.input) : input;
}

void __fastcall evaluate_bezier_last_004e9200(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    const double distance = static_cast<double>(input) - 1.0;
    point->output = static_cast<float>(distance * curve->last_output_slope * 256.0 + curve->samples[255].output);
    point->input = remap ? static_cast<float>(
        distance * curve->last_input_slope * 256.0 + curve->samples[255].input) : input;
}

void __fastcall evaluate_exponential_boundary_004e9500(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t, float,
    const SoundCurvePoint*, float boundary) {
    point->output = boundary;
}

void __fastcall evaluate_exponential_first_004e9510(
    ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    point->output = static_cast<float>(static_cast<double>(samples[index].output) -
        (static_cast<double>(curve->first_output) - samples[index].output) * fraction);
}

void __fastcall evaluate_exponential_cached_004e9540(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    point->output = static_cast<float>(
        (static_cast<double>(samples[index + 1].output) - samples[index].output) * fraction + samples[index].output);
}

}
