#include "sound_curves.h"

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
