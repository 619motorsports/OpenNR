#include "ogl_scene_lighting.h"
#include <cmath>

namespace nr::graphics {

const float ogl_scene_light_view_100673bc = 0x1.79ca1p-67f;
const float ogl_scene_light_view_100673c0 = 0x1.921fb6p+1f;
const double ogl_scene_light_view_100673c8 = 0x1.47ae147ae147bp-7;
char ogl_scene_light_view_100724d0[5] = "acos";

// rend_ogl.dll 10058430..1005852B.
void __cdecl multiply_ogl_light_quaternions_10058430(void* out_ptr, void* lhs_ptr, void* rhs_ptr) {
    auto* out = static_cast<float*>(out_ptr);
    const auto* a = static_cast<const float*>(lhs_ptr);
    const auto* b = static_cast<const float*>(rhs_ptr);

    const float w = b[3] * a[3] - ((a[2] * b[2] + b[1] * a[1]) + a[0] * b[0]);

    const float s0x = b[3] * a[0];
    const float s0y = b[3] * a[1];
    const float s0z = b[3] * a[2];

    const float cx = a[1] * b[2] - a[2] * b[1];
    const float cy = a[2] * b[0] - a[0] * b[2];
    const float cz = b[1] * a[0] - a[1] * b[0];

    const float s1x = a[3] * b[0];
    const float s1y = a[3] * b[1];
    const float s1z = a[3] * b[2];

    out[0] = (s1x + s0x) + cx;
    out[1] = (s1y + s0y) + cy;
    out[2] = (s1z + s0z) + cz;
    out[3] = w;
}

// rend_ogl.dll 100588A0..1005894A.
void __cdecl extract_ogl_light_angles_100588a0(void* yaw_ptr, void* pitch_ptr, void* roll_ptr, void* mat_ptr) {
    auto* yaw = static_cast<float*>(yaw_ptr);
    auto* pitch = static_cast<float*>(pitch_ptr);
    auto* roll = static_cast<float*>(roll_ptr);
    const auto* m = static_cast<const float*>(mat_ptr);

    *yaw = static_cast<float>(std::atan2(static_cast<double>(m[3]), static_cast<double>(m[0])));

    const double m0 = static_cast<double>(m[0]);
    const double m3 = static_cast<double>(m[3]);
    const double horiz = std::sqrt(m0 * m0 + m3 * m3);

    *pitch = static_cast<float>(std::atan2(-static_cast<double>(m[6]), horiz));

    if (horiz < ogl_scene_light_view_100673c8) {
        const double r = static_cast<double>(*yaw) -
            std::atan2(static_cast<double>(m[5]), static_cast<double>(m[2]));
        *roll = static_cast<float>(r);
        if (m[6] > ogl_image_zero_10065820) {
            *roll = static_cast<float>(static_cast<double>(ogl_scene_light_view_100673c0) - r);
        }
        return;
    }

    const double inv_h = static_cast<double>(ogl_upload_one_100653d0) / horiz;
    const double s = -(inv_h * m3);
    const double c = inv_h * m0;
    const double y_arg = -(c * static_cast<double>(m[5]) + s * static_cast<double>(m[2]));
    const double x_arg = c * static_cast<double>(m[4]) + s * static_cast<double>(m[1]);
    *roll = static_cast<float>(std::atan2(y_arg, x_arg));
}

// rend_ogl.dll 10059860..10059873 (20 bytes).
// Irreproducible custom x87 ST(0)->ST(0) ABI: MSVCRT _CIacos entry point.
__declspec(naked) void __cdecl acos_ogl_light_st0_10059860() {
    __asm {
        sub esp, 08h
        fst qword ptr [esp]
        call classify_ogl_light_double_1005b4b8
        call acos_ogl_light_kernel_1005987d
        add esp, 08h
        ret
    }
}

// rend_ogl.dll 1005987D..1005992A (174 bytes).
// Irreproducible custom x87/register/EFLAGS ABI: MSVCRT _CIacos kernel called
// directly after classify_ogl_light_double_1005b4b8 with input in ST(0),
// high word in EAX, ZF flag set on Inf/NaN, and saved double on caller stack.
__declspec(naked) void __cdecl acos_ogl_light_kernel_1005987d() {
    __asm {
        push edx
        wait
        fnstcw word ptr [esp]
        je handle_inf_or_nan
        cmp word ptr [esp], 027fh
        je cw_ready
        call ogl_pow_set_precision_1005b445
    cw_ready:
        cmp eax, 03ff00000h
        jae check_boundary
        fld1
        fadd st(0), st(1)
        fld1
        fsub st(0), st(2)
        fmulp st(1), st(0)
        fsqrt
        fxch st(1)
        fpatan
    finish_valid:
        cmp dword ptr [ogl_pow_fast_mode_1017a978], 00h
        jne ogl_pow_control_exit_1005b4ce
        mov edx, 0dh
        lea ecx, [ogl_scene_light_view_100724d0]
        jmp exit_ogl_light_math_1005b4db
    check_boundary:
        ja domain_error
        mov eax, dword ptr [esp + 0ch]
        mov ecx, eax
        and eax, 0fffffh
        or eax, dword ptr [esp + 08h]
        jne domain_error
        and ecx, 080000000h
        fstp st(0)
        je result_zero
        fldpi
        jmp finish_valid
    result_zero:
        fldz
        jmp finish_valid
    handle_nan:
        call classify_ogl_light_nan_1005b45c
        jmp report_error
    handle_inf_or_nan:
        test eax, 0fffffh
        jne handle_nan
        cmp dword ptr [esp + 08h], 00h
        jne handle_nan
    domain_error:
        fstp st(0)
        fld tbyte ptr [ogl_pow_nan_10072870]
        mov eax, 01h
    report_error:
        cmp dword ptr [ogl_pow_fast_mode_1017a978], 00h
        jne ogl_pow_control_exit_1005b4ce
        mov edx, 0dh
        lea ecx, [ogl_scene_light_view_100724d0]
        call ogl_pow_unary_error_frame_1005b3e7
        pop edx
        ret
    }
}

}
