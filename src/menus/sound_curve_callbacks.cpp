#include "sound_curves.h"
#include "../core/crt_curve_math.h"
#include "../core/task_clock_math.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

void __fastcall evaluate_bezier_first_004e9130(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    __asm {
        mov ecx, curve
        mov eax, point
        fld input
        fmul dword ptr [ecx + 83Dh]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fadd dword ptr [ecx + 39h]
        fstp dword ptr [eax + 4]
    }
    if (remap) {
        __asm {
            mov ecx, curve
            mov eax, point
            fld input
            fmul dword ptr [ecx + 841h]
            fmul dword ptr [bezier_curve_slope_scale_006f3814]
            fadd dword ptr [ecx + 35h]
            fstp dword ptr [eax]
        }
    } else point->input = input;
}

void __fastcall evaluate_bezier_cached_004e9180(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    using nr2003::core::crt_modf_006c6a24;
    using nr2003::core::ftol_006c5018;
    double integral;
    std::int32_t index;
    // The fraction stays in ST0 across the integer conversion and both stores.
    __asm {
        fld input
        fmul qword ptr [bezier_curve_sample_scale_006f3818]
        lea eax, integral
        push eax
        sub esp, 8
        fstp qword ptr [esp]
        call crt_modf_006c6a24
        add esp, 0Ch
        fld integral
        call ftol_006c5018
        mov index, eax
        mov ecx, curve
        mov edx, point
        fld dword ptr [ecx + eax*8 + 41h]
        fsub dword ptr [ecx + eax*8 + 39h]
        fmul st(0), st(1)
        fadd dword ptr [ecx + eax*8 + 39h]
        fstp dword ptr [edx + 4]
    }
    if (remap) {
        __asm {
            mov eax, index
            mov ecx, curve
            mov edx, point
            fld dword ptr [ecx + eax*8 + 3Dh]
            fsub dword ptr [ecx + eax*8 + 35h]
            fmul st(0), st(1)
            fadd dword ptr [ecx + eax*8 + 35h]
            fstp dword ptr [edx]
            fstp st(0)
        }
    } else {
        point->input = input;
        __asm { fstp st(0) }
    }
}

void __fastcall evaluate_bezier_last_004e9200(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    using nr::physics::track_one_006e97d8;
    __asm {
        mov ecx, curve
        mov eax, point
        fld input
        fsub dword ptr [track_one_006e97d8]
        fld st(0)
        fmul dword ptr [ecx + 845h]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fadd dword ptr [ecx + 831h]
        fstp dword ptr [eax + 4]
    }
    if (remap) {
        __asm {
            mov ecx, curve
            mov eax, point
            fmul dword ptr [ecx + 849h]
            fmul dword ptr [bezier_curve_slope_scale_006f3814]
            fadd dword ptr [ecx + 82Dh]
            fstp dword ptr [eax]
        }
    } else {
        __asm { fstp st(0) }
        point->input = input;
    }
}

void __fastcall evaluate_exponential_boundary_004e9500(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t, float,
    const SoundCurvePoint*, float boundary) {
    point->output = boundary;
}

void __fastcall evaluate_exponential_first_004e9510(
    ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    __asm {
        mov eax, samples
        mov edx, index
        mov ecx, curve
        fld dword ptr [ecx + 0Ch]
        fsub dword ptr [eax + edx*8 + 4]
        fmul fraction
        fsubr dword ptr [eax + edx*8 + 4]
        mov eax, point
        fstp dword ptr [eax + 4]
    }
}

void __fastcall evaluate_exponential_cached_004e9540(
    ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t index,
    float fraction, const SoundCurvePoint* samples, float) {
    __asm {
        mov ecx, samples
        mov edx, index
        fld dword ptr [ecx + edx*8 + 0Ch]
        fsub dword ptr [ecx + edx*8 + 4]
        lea eax, [ecx + edx*8 + 4]
        fmul fraction
        fadd dword ptr [eax]
        mov eax, point
        fstp dword ptr [eax + 4]
    }
}

}
