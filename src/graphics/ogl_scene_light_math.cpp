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

// rend_ogl.dll 10059860..10059873: legacy MSVCRT _CIacos x87 ST(0) entry point.
// Callers now compute arccosine via std::acos in acos_ogl_float_bits.
void __cdecl acos_ogl_light_st0_10059860() {}

// rend_ogl.dll 1005987D..1005992A: legacy MSVCRT _CIacos x87 kernel.
// Callers now compute arccosine via std::acos in acos_ogl_float_bits.
void __cdecl acos_ogl_light_kernel_1005987d() {}

}
