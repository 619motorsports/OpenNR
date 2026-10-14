#include "sound_curves.h"
#include "../core/crt_curve_math.h"
#include "../core/task_clock_math.h"
#include "../physics/track_initialization.h"
#include "../physics/track_fields.h"
#include "../physics/track_links.h"
#include "../physics/track_surface_population.h"

#include <cstring>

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
    reinterpret_cast<Evaluate>(table[1])(curve, point, input, 1);
}

}

bool __fastcall evaluate_bezier_curve_004e9250(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_field_three_006ea62c;
    if (curve->cached) {
        float parameter;
        std::uint8_t at_most_one;
        std::uint32_t negative;
        __asm {
            mov ecx, curve
            fld input
            fsub dword ptr [ecx + 24h]
            fmul dword ptr [ecx + 2Ch]
            fcom dword ptr [track_one_006e97d8]
            fst parameter
            fnstsw ax
            test ah, 41h
            setnp at_most_one
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            and eax, 100h
            mov negative, eax
        }
        const int index = (negative == 0 ? 1 : 0) - at_most_one;
        using Callback = void (__thiscall*)(void*, SoundCurvePoint*, float, std::uint8_t);
        reinterpret_cast<Callback>(curve->callbacks[index + 1])(curve, point, parameter, remap);
        return true;
    }

    std::uint8_t negative;
    std::uint32_t at_most_one;
    __asm {
        fld input
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        setnp negative
    }
    if (negative) input = 0;
    else {
        __asm {
            fld input
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            and eax, 4100h
            mov at_most_one, eax
        }
        if (!at_most_one) input = 1;
    }
    // The original repeats the clamp before it retains the parameter in ST0.
    __asm {
        fld input
        fld input
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 4100h
        mov at_most_one, eax
    }
    if (!at_most_one) {
        __asm {
            fstp st(0)
            fld dword ptr [track_one_006e97d8]
        }
    } else {
        __asm {
            fld input
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            test ah, 5
            setnp negative
        }
        if (negative) {
            __asm {
                fstp st(0)
                fld dword ptr [track_zero_006ea454]
            }
        }
    }
    float output;
    // Six polynomial terms remain in x87 registers until the original stores.
    __asm {
        mov ecx, curve
        mov edx, point
        fld st(0)
        fmul st(0), st(1)
        fld st(0)
        fmul st(0), st(2)
        fld dword ptr [track_one_006e97d8]
        fsub st(0), st(3)
        fld st(0)
        fmul st(0), st(1)
        fld st(0)
        fmul st(0), st(2)
        fld st(2)
        fmul dword ptr [ecx + 18h]
        fmul st(0), st(5)
        fld st(2)
        fmul dword ptr [ecx + 10h]
        fmul st(0), st(7)
        faddp st(1), st(0)
        fmul dword ptr [track_field_three_006ea62c]
        fld st(1)
        fmul dword ptr [ecx + 8]
        faddp st(1), st(0)
        fld st(4)
        fmul dword ptr [ecx + 20h]
        faddp st(1), st(0)
        fmul dword ptr [ecx + 30h]
        fstp output
        fxch st(2)
        fmul dword ptr [ecx + 14h]
        mov eax, dword ptr output
        mov dword ptr [edx + 4], eax
        fmul st(0), st(4)
        fxch st(1)
        fmul dword ptr [ecx + 0Ch]
        fmul st(0), st(5)
        faddp st(1), st(0)
        fmul dword ptr [track_field_three_006ea62c]
        fxch st(1)
        fmul dword ptr [ecx + 4]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [ecx + 1Ch]
        faddp st(1), st(0)
        fld dword ptr [ecx + 28h]
        fsub dword ptr [ecx + 24h]
        fmulp st(1), st(0)
        fadd dword ptr [ecx + 24h]
        fstp dword ptr [edx]
        fstp st(0)
        fstp st(0)
        fld output
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        setnp negative
    }
    if (negative) point->output = 0;
    return true;
}

void __fastcall initialize_bezier_curve_004e93c0(BezierSoundCurve* curve, void*) {
    curve->cached = 0;
    for (std::int32_t index = 0; index != 256; ++index) {
        float input;
        __asm {
            fild index
            fmul dword ptr [bezier_curve_sample_step_006f3820]
            fstp input
        }
        evaluate_curve(curve, curve->table, &curve->samples[index], input);
    }
    __asm {
        mov esi, curve
        fld dword ptr [esi + 3Dh]
        fsub dword ptr [esi + 35h]
        mov ecx, dword ptr [esi + 82Dh]
        mov edx, dword ptr [esi + 831h]
        mov dword ptr [esi + 835h], ecx
        mov dword ptr [esi + 839h], edx
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        mov byte ptr [esi + 34h], 1
        fstp dword ptr [esi + 841h]
        fld dword ptr [esi + 41h]
        fsub dword ptr [esi + 39h]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fstp dword ptr [esi + 83Dh]
        fld dword ptr [esi + 82Dh]
        fsub dword ptr [esi + 825h]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fstp dword ptr [esi + 849h]
        fld dword ptr [esi + 831h]
        fsub dword ptr [esi + 829h]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fstp dword ptr [esi + 845h]
    }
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
    using nr::physics::surface_milli_006ea67c;
    using nr::physics::track_constant_006ea478;
    using nr::physics::track_link_constant_006ed098;
    using nr::physics::track_half_006ea44c;
    float step;
    float position = 0;
    SoundCurvePoint point;
    const void* const* table;
    __asm {
        mov esi, curve
        fld dword ptr [esi + 14h]
        fmul dword ptr [surface_milli_006ea67c]
        mov eax, dword ptr [esi]
        mov table, eax
        fmul dword ptr [track_constant_006ea478]
        fstp step
    }
    evaluate_curve(curve, table, &point, 0);
    std::uint32_t status;
    __asm {
        mov esi, curve
        fld point.output
        fld dword ptr [esi + 10h]
        fadd qword ptr [track_link_constant_006ed098]
        fcompp
        fnstsw ax
        and eax, 4100h
        mov status, eax
    }
    float previous_output = point.output;
    if (!status) return position;

    for (;;) {
        float candidate;
        __asm {
            mov esi, curve
            fld position
            fadd step
            mov eax, dword ptr [esi]
            mov table, eax
            fstp candidate
        }
        evaluate_curve(curve, table, &point, candidate);
        __asm {
            mov esi, curve
            fld point.output
            fld dword ptr [esi + 10h]
            fadd qword ptr [track_link_constant_006ed098]
            fcompp
            fnstsw ax
            and eax, 100h
            mov status, eax
        }
        if (status) {
            position = candidate;
            continue;
        }
        std::uint8_t converged;
        __asm {
            fld previous_output
            fsub point.output
            fabs
            fcomp qword ptr [track_link_constant_006ed098]
            fnstsw ax
            test ah, 5
            setnp converged
        }
        if (converged) return position;

        do {
            __asm {
                mov esi, curve
                fld step
                fmul dword ptr [track_half_006ea44c]
                mov eax, dword ptr [esi]
                mov table, eax
                fstp step
                fld position
                fadd step
                fstp candidate
            }
            evaluate_curve(curve, table, &point, candidate);
            __asm {
                mov esi, curve
                fld point.output
                fld dword ptr [esi + 10h]
                fadd qword ptr [track_link_constant_006ed098]
                fcompp
                fnstsw ax
                and eax, 100h
                mov status, eax
            }
        } while (!status);
        position = candidate;
        previous_output = point.output;
        __asm {
            fld step
            fmul dword ptr [track_half_006ea44c]
            fstp step
        }
    }
}

void __fastcall initialize_exponential_curve_004e98f0(ExponentialSoundCurve* curve, void*) {
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_one_006e97d8;
    float first_output, last_output, center, first_exponent, last_exponent, center_output, plateau_width;
    std::uint8_t negative, small_span;
    // The first output remains in ST0 until the temporary last-output store.
    __asm {
        mov esi, curve
        fld dword ptr [esi + 0Ch]
        mov eax, dword ptr [esi + 4]
        mov center, eax
        mov ecx, dword ptr [esi + 8]
        mov first_exponent, ecx
        fst first_output
        fld dword ptr [esi + 18h]
        fcomp dword ptr [track_zero_006ea454]
        mov edx, dword ptr [esi + 14h]
        mov last_exponent, edx
        mov eax, dword ptr [esi + 10h]
        mov last_output, eax
        mov ecx, dword ptr [esi + 18h]
        mov center_output, ecx
        fnstsw ax
        mov edx, dword ptr [esi + 1Ch]
        mov plateau_width, edx
        test ah, 5
        setnp negative
        mov byte ptr [esi + 20h], 0
        mov dword ptr [esi + 4], 0
        mov dword ptr [esi + 1Ch], 0
    }
    if (negative) {
        __asm {
            mov esi, curve
            fld dword ptr [esi + 18h]
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 18h]
            fld dword ptr [esi + 0Ch]
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 0Ch]
            fld dword ptr [esi + 10h]
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 10h]
        }
    }
    __asm {
        mov esi, curve
        mov eax, dword ptr [esi + 8]
        fstp dword ptr [esi + 10h]
        mov dword ptr [esi + 14h], eax
        mov ecx, esi
        call exponential_curve_extent_004e9770
        mov esi, curve
        mov dword ptr [esi + 42Dh], 0
        fchs
        fst dword ptr [esi + 429h]
        fchs
        fcom qword ptr [exponential_curve_span_limit_006efdf0]
        fnstsw ax
        test ah, 5
        setnp small_span
    }
    if (small_span) {
        __asm {
            mov esi, curve
            mov dword ptr [esi + 431h], 497423F0h
        }
    }
    else {
        __asm {
            fld dword ptr [track_one_006e97d8]
            fdiv st(0), st(1)
            mov esi, curve
            fstp dword ptr [esi + 431h]
        }
    }
    __asm { fstp st(0) }
    for (std::int32_t index = 0; index != 128; ++index) {
        float input;
        const void* const* table;
        __asm {
            fild index
            mov esi, curve
            mov edx, dword ptr [esi]
            mov table, edx
            fmul dword ptr [exponential_curve_sample_step_006f3834]
            fld dword ptr [esi + 429h]
            fchs
            fmulp st(1), st(0)
            fadd dword ptr [esi + 429h]
            fstp input
        }
        evaluate_curve(curve, table, &curve->first_samples[index], input);
    }

    __asm {
        mov esi, curve
        mov ecx, dword ptr last_output
        mov eax, dword ptr last_exponent
        mov dword ptr [esi + 10h], ecx
        mov dword ptr [esi + 14h], eax
        mov dword ptr [esi + 83Dh], 0
        mov ecx, esi
        call exponential_curve_extent_004e9770
        mov esi, curve
        fst dword ptr [esi + 841h]
        fsub dword ptr [esi + 83Dh]
        fcom qword ptr [exponential_curve_span_limit_006efdf0]
        fnstsw ax
        test ah, 5
        setnp small_span
    }
    if (small_span) {
        __asm {
            mov esi, curve
            mov dword ptr [esi + 845h], 497423F0h
        }
    }
    else {
        __asm {
            fld dword ptr [track_one_006e97d8]
            fdiv st(0), st(1)
            mov esi, curve
            fstp dword ptr [esi + 845h]
        }
    }
    __asm { fstp st(0) }
    for (std::int32_t index = 0; index != 128; ++index) {
        float input;
        const void* const* table;
        __asm {
            fild index
            mov esi, curve
            mov edx, dword ptr [esi]
            mov table, edx
            fmul dword ptr [exponential_curve_sample_step_006f3834]
            fmul dword ptr [esi + 841h]
            fstp input
        }
        evaluate_curve(curve, table, &curve->last_samples[index], input);
    }

    const std::int32_t extra_index = 128;
    __asm {
        fild extra_index
        mov esi, curve
        mov eax, dword ptr [esi + 419h]
        mov ecx, dword ptr [esi + 41Dh]
        mov dword ptr [esi + 421h], eax
        lea eax, [esi + 21h]
        fmul dword ptr [exponential_curve_sample_step_006f3834]
        mov dword ptr [esi + 849h], eax
        lea eax, [esi + 435h]
        mov edx, dword ptr [esi + 10h]
        mov dword ptr [esi + 84Dh], eax
        fadd dword ptr [esi + 82Dh]
        lea eax, [esi + 83Dh]
        mov dword ptr [esi + 425h], ecx
        mov dword ptr [esi + 855h], eax
        mov eax, dword ptr [esi + 0Ch]
        mov dword ptr [esi + 859h], eax
        mov eax, dword ptr center
        fstp dword ptr [esi + 835h]
        fld center_output
        fcomp dword ptr [track_zero_006ea454]
        mov dword ptr [esi + 4], eax
        mov eax, dword ptr first_output
        mov dword ptr [esi + 839h], edx
        mov dword ptr [esi + 85Dh], edx
        mov dword ptr [esi + 0Ch], eax
        fnstsw ax
        mov edx, dword ptr plateau_width
        mov dword ptr [esi + 1Ch], edx
        mov ecx, dword ptr first_exponent
        mov dword ptr [esi + 8], ecx
        lea ebx, [esi + 429h]
        mov dword ptr [esi + 851h], ebx
        test ah, 5
        setnp negative
        mov edx, dword ptr last_exponent
        mov dword ptr [esi + 14h], edx
        mov ecx, dword ptr last_output
        mov dword ptr [esi + 10h], ecx
        mov byte ptr [esi + 20h], 1
    }
    if (negative) {
        __asm {
            mov esi, curve
            fld dword ptr [esi + 18h]
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 18h]
            fld first_output
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 0Ch]
            fld last_output
            fmul dword ptr [exponential_curve_negative_one_006ea4a8]
            fstp dword ptr [esi + 10h]
        }
    }
}

}
