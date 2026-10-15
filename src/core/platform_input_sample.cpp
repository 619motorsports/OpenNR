#include "platform_input.h"
#include "physics/track_coordinates.h"
#include "menus/sound_curves.h"

namespace nr2003::core {
namespace {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr2003::menus::exponential_curve_negative_one_006ea4a8;

// Keep the original unordered comparison and integer divide operand widths.
std::uint8_t small_span(std::int32_t span, std::int32_t center) {
    std::uint8_t result;
    __asm {
        fild dword ptr span
        fidiv dword ptr center
        fcomp dword ptr input_span_threshold_006e9824
        fnstsw ax
        test ah, 5
        setnp result
    }
    return result;
}

std::int32_t magnitude(std::uint32_t value) {
    const auto sign = 0u - (value >> 31);
    return static_cast<std::int32_t>((value ^ sign) - sign);
}
}

// NR2003.exe 005D04D0, 444 bytes. Retain the captured extrema and original coefficient reloads.
void __cdecl input_update_axis_005d04d0(std::int32_t axis) {
    const auto mapped = input_axis_indices_00f5d4a8[axis];
    const auto maximum = input_maximum_00f5d2d0[axis];
    auto sample = input_raw_centers_00f5d460[mapped];
    std::uint32_t minimum;
    bool small;
    if (static_cast<std::int32_t>(maximum) >= 0) {
        minimum = input_minimum_00f5d210[axis];
        if (static_cast<std::int32_t>(minimum) >= 0) {
            const auto center = input_center_00f5d290[axis];
            small = small_span(static_cast<std::int32_t>(maximum - minimum),
                static_cast<std::int32_t>(center ? center : 1)) != 0;
            goto span_ready;
        }
        if (static_cast<std::int32_t>(maximum) > 0) goto crossed_zero;
    }
    minimum = input_minimum_00f5d210[axis];
    if (static_cast<std::int32_t>(minimum) > 0) {
    crossed_zero:
        minimum = input_minimum_00f5d210[axis];
        small = static_cast<std::int32_t>(maximum - minimum) < 32;
    } else {
        const auto center = input_center_00f5d290[axis];
        small = small_span(static_cast<std::int32_t>(minimum - maximum),
            static_cast<std::int32_t>(center ? center : 1)) != 0;
    }
span_ready:
    if (sample == 0xffffffffu || small) {
        input_samples_00f5d418[axis] = 0;
        return;
    }
    const auto low = input_low_limit_00f5d250[axis];
    if (static_cast<std::int32_t>(sample) < static_cast<std::int32_t>(low)) sample = low;
    const auto high = input_high_limit_00f5d310[axis];
    if (static_cast<std::int32_t>(sample) > static_cast<std::int32_t>(high)) sample = high;
    std::uint32_t result;
    std::uint32_t mode;
    __asm {
        mov ecx, axis
        fild dword ptr sample
        fld st(0)
        fmul dword ptr [input_quadratic_00f5d354 + ecx * 4]
        fadd dword ptr [input_linear_00f5d394 + ecx * 4]
        fmul st(0), st(1)
        fadd dword ptr [input_constant_00f5d3d4 + ecx * 4]
        fstp dword ptr result
        mov eax, result
        mov dword ptr [input_samples_00f5d418 + ecx * 4], eax
        mov edx, 1
        shl edx, cl
        mov eax, dword ptr input_curve_mask_00f5d350
        and edx, eax
        mov mode, edx
        fstp st(0)
    }
    if (mode) {
        const auto center = input_center_00f5d290[axis];
        if (magnitude(maximum - center) < magnitude(minimum - center)) {
            __asm {
                mov ecx, axis
                fld dword ptr track_one_006e97d8
                fsub dword ptr result
                fstp dword ptr [input_samples_00f5d418 + ecx * 4]
            }
        }
    }
    std::uint8_t clamp;
    __asm {
        mov ecx, axis
        fld dword ptr [input_samples_00f5d418 + ecx * 4]
        fcomp dword ptr track_one_006e97d8
        fnstsw ax
        and eax, 4100h
        setz clamp
    }
    if (clamp) {
        input_samples_00f5d418[axis] = 0x3f800000;
        return;
    }
    if (mode) {
        __asm {
            mov ecx, axis
            fld dword ptr [input_samples_00f5d418 + ecx * 4]
            fcomp dword ptr track_zero_006ea454
            fnstsw ax
            test ah, 5
            setnp clamp
        }
        if (clamp) input_samples_00f5d418[axis] = 0;
    } else {
        __asm {
            mov ecx, axis
            fld dword ptr [input_samples_00f5d418 + ecx * 4]
            fcomp dword ptr exponential_curve_negative_one_006ea4a8
            fnstsw ax
            test ah, 5
            setnp clamp
        }
        if (clamp) input_samples_00f5d418[axis] = 0xbf800000;
    }
}

}
