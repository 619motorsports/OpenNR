#include "sound_curves.h"
#include "../core/crt_curve_math.h"
#include "../core/task_clock_math.h"
#include "../physics/track_initialization.h"

#include <cmath>
#include <cstring>

namespace nr2003::menus {

const double exponential_curve_base_006f3828 = 2.7182818286;
const float exponential_curve_sample_scale_006f3830 = 127.0f;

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
    using nr::physics::track_half_006ea44c;
    using nr::physics::track_constant_006ea4b0;
    using nr2003::core::crt_modf_006c6a24;
    using nr2003::core::ftol_006c5018;
    using nr2003::core::crt_x87_pow_006c5c40;
    float half_width, shifted;
    std::uint32_t below_plateau;
    std::uint8_t in_plateau = 0, shift_left;
    // The first comparison retains the unrounded half-width in ST0.
    __asm {
        mov esi, curve
        mov ecx, point
        fld input
        fsub dword ptr [esi + 4]
        fld input
        fstp dword ptr [ecx]
        fld dword ptr [esi + 1Ch]
        fmul dword ptr [track_half_006ea44c]
        fst half_width
        fchs
        fld st(1)
        fcomp
        fnstsw ax
        and eax, 100h
        mov below_plateau, eax
    }
    if (!below_plateau) {
        __asm {
            fld st(1)
            fcomp half_width
            fnstsw ax
            test ah, 41h
            setnp in_plateau
        }
    }
    if (in_plateau) {
        __asm {
            fstp st(0)
            fstp st(0)
        }
        point->output = curve->center_output;
        return true;
    }
    __asm {
        fld st(1)
        fcompp
        fnstsw ax
        test ah, 5
        setnp shift_left
    }
    if (shift_left) {
        __asm {
            fld half_width
            fadd st(0), st(1)
            fstp shifted
            fstp st(0)
        }
    } else {
        __asm {
            fsub half_width
            fstp shifted
        }
    }

    if (curve->cached) {
        std::uint32_t bits;
        std::memcpy(&bits, &shifted, 4);
        const auto side = 1U - (bits >> 31);
        const auto* samples = curve->sample_tables[side];
        const auto* range = curve->ranges[side];
        double integral;
        std::int32_t index;
        // The modf fraction stays in ST0 while ftol consumes the integral value.
        __asm {
            mov eax, range
            fld shifted
            fsub dword ptr [eax]
            fmul dword ptr [eax + 8]
            fmul dword ptr [exponential_curve_sample_scale_006f3830]
            lea edx, integral
            push edx
            sub esp, 8
            fstp qword ptr [esp]
            call crt_modf_006c6a24
            add esp, 0Ch
            fld integral
            call ftol_006c5018
            mov index, eax
        }
        const int outside = index < 0 || index >= 128 ? 1 : 0;
        std::uint8_t before_first = 0;
        std::uint32_t negative = 1;
        if (index == 0) {
            __asm {
                fcom qword ptr [track_constant_006ea4b0]
                fnstsw ax
                test ah, 5
                setnp before_first
            }
        }
        if (!outside || before_first) {
            __asm {
                fcom qword ptr [track_constant_006ea4b0]
                fnstsw ax
                and eax, 100h
                mov negative, eax
            }
        }
        const int nonnegative = negative == 0 ? 1 : 0;
        const int callback_index = outside + 3 * nonnegative + 2 * before_first;
        std::uintptr_t callback;
        const auto* callback_address = reinterpret_cast<const std::uint8_t*>(&curve->boundary_outputs[1]) +
            callback_index * sizeof(callback);
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, std::int32_t, float,
            const SoundCurvePoint*, float);
        float fraction;
        __asm {
            mov eax, callback_address
            mov eax, dword ptr [eax]
            mov callback, eax
            fstp fraction
        }
        reinterpret_cast<Callback>(callback)(curve, point, index, fraction,
            samples, curve->boundary_outputs[index > 0 ? 1 : 0]);
        return true;
    }

    std::uint32_t first_side;
    __asm {
        mov esi, curve
        fld dword ptr [esi + 4]
        fsub half_width
        fcomp input
        fnstsw ax
        and eax, 4100h
        mov first_side, eax
    }
    const bool first = first_side == 0;
    if (!first) {
        std::uint8_t last_side;
        __asm {
            mov esi, curve
            fld half_width
            fadd dword ptr [esi + 4]
            fcomp input
            fnstsw ax
            test ah, 5
            setnp last_side
        }
        if (!last_side) {
            point->output = curve->center_output;
            return true;
        }
    }
    const float* exponent = first ? &curve->first_exponent : &curve->last_exponent;
    const float* endpoint = first ? &curve->first_output : &curve->last_output;
    // Keep the exponent and result in x87 registers across the intrinsic call.
    __asm {
        mov eax, exponent
        fld qword ptr [exponential_curve_base_006f3828]
        fld shifted
        fmul shifted
        fld dword ptr [eax]
        fmul dword ptr [eax]
        fdivp st(1), st(0)
        fchs
        call crt_x87_pow_006c5c40
        mov esi, curve
        mov eax, endpoint
        fld dword ptr [esi + 18h]
        fsub dword ptr [eax]
        fmulp st(1), st(0)
        fadd dword ptr [eax]
        mov ecx, point
        fstp dword ptr [ecx + 4]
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
