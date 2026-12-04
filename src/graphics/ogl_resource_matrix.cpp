#include "ogl_resource_constructor.h"
#include "ogl_renderer_module.h"
#include "ogl_scene_lighting.h"
#include "renderer_euler.h"

// This unit requires the selected i686 Clang x87 object, not MSVC binary64 long double.
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");
#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
// rend_ogl.dll 10058300. The trigonometric intermediates round to binary32.
void* __cdecl set_ogl_resource_rotation_10058300(void* output, float yaw, float pitch, float roll) {
    return set_renderer_euler_matrix(output, yaw, pitch, roll);
}

// rend_ogl.dll 10058220, 209 bytes. Six binary32 scratch stores precede the outputs.
// The original reused pointer home does not escape and its five native callers do not read it.
void* __cdecl set_ogl_resource_quaternion_matrix_10058220(void* output, const void* quaternion) {
    const auto* source = static_cast<const volatile float*>(quaternion);
    auto* destination = static_cast<volatile float*>(output);
    const long double w = source[3];
    const long double twice_w = w + w;
    const long double wx = twice_w * source[0];
    const long double wy = twice_w * source[1];
    const long double wz = twice_w * source[2];
    volatile float ww = static_cast<float>(twice_w * source[3]);
    const long double x = source[0];
    const long double twice_x = x + x;
    volatile float xy = static_cast<float>(twice_x * source[1]);
    volatile float xz = static_cast<float>(twice_x * source[2]);
    const long double y = source[1];
    const long double twice_y = y + y;
    volatile float yz = static_cast<float>(twice_y * source[2]);
    volatile float yy = static_cast<float>(twice_y * source[1]);
    const long double z = source[2];
    const long double z_squared = z * z;
    volatile float zz = static_cast<float>(z_squared + z_squared);
    const long double xx = twice_x * source[0];
    const auto* one = reinterpret_cast<const volatile float*>(&ogl_upload_one_100653d0);
    destination[0] = static_cast<float>((xx + ww) - *one);
    destination[1] = static_cast<float>(xy - wz);
    destination[2] = static_cast<float>(xz + wy);
    destination[3] = static_cast<float>(xy + wz);
    destination[4] = static_cast<float>((static_cast<long double>(yy) + ww) - *one);
    destination[5] = static_cast<float>(yz - wx);
    destination[6] = static_cast<float>(xz - wy);
    destination[7] = static_cast<float>(yz + wx);
    destination[8] = static_cast<float>((static_cast<long double>(zz) + ww) - *one);
    return output;
}

// rend_ogl.dll 100585E0. Round the half angles and the sine/cosine pairs to float.
void __cdecl make_ogl_light_quaternion_100585e0(void* output, float yaw, float pitch, float roll) {
    const auto half = [](float angle) {
        return static_cast<float>(static_cast<long double>(angle) * ogl_region_offset_scale_10065558);
    };

    float cosine, sine;
    nr2003::core::binding_sincos(half(yaw), cosine, sine);
    auto* result = static_cast<std::uint8_t*>(output);
    nr2003::core::binding_store_float(result + 8, sine);
    ogl_module_store(result, 12, cosine);

    float around_y[4];
    nr2003::core::binding_sincos(half(pitch), around_y[3], around_y[1]);
    float around_x[4];
    nr2003::core::binding_sincos(half(roll), around_x[3], around_x[0]);
    around_x[1] = 0;
    around_x[2] = 0;
    around_y[0] = 0;
    around_y[2] = 0;
    ogl_module_store(result, 0, 0u);
    ogl_module_store(result, 4, 0u);
    multiply_ogl_light_quaternions_10058430(around_y, around_y, around_x);
    multiply_ogl_light_quaternions_10058430(result, result, around_y);
}

namespace {
using Word = std::uint32_t;
constexpr float transform_angle_scale_100661c8 = 0x1.ca5dc2p+5f;

void set_transform_axis(std::uint8_t* view, Word scalar, Word x, Word y, Word z) {
    const auto angle = acos_ogl_float_bits(scalar);
    const auto twice_angle = angle + angle;
    ogl_module_store(view, 0x2c, y);
    const auto degrees = twice_angle * transform_angle_scale_100661c8;
    ogl_module_store(view, 0x28, x);
    ogl_module_store(view, 0x30, z);
    nr2003::core::binding_store_float(view + 0x24, degrees);
    normalize_ogl_vector_10057e50(reinterpret_cast<float*>(view + 0x28));
}
}

// rend_ogl.dll 1001FEA0. The original Euler angles feed the matrix.
void* __fastcall set_ogl_transform_euler_1001fea0(void* reference, void*, float yaw, float pitch, float roll) {
    Word quaternion[4];
    make_ogl_light_quaternion_100585e0(quaternion, yaw, pitch, roll);
    auto* view = static_cast<std::uint8_t*>(reference);
    set_transform_axis(view, quaternion[3], quaternion[0], quaternion[1], quaternion[2]);
    return set_ogl_resource_rotation_10058300(view + 0x34, yaw, pitch, roll);
}

// rend_ogl.dll 1001FF30. The raw quaternion feeds the matrix, not the normalized axis.
void* __fastcall set_ogl_transform_quaternion_1001ff30(void* reference, void*, Word scalar, Word x, Word y, Word z) {
    Word quaternion[4]{x, y, z, scalar};
    auto* view = static_cast<std::uint8_t*>(reference);
    set_transform_axis(view, scalar, x, y, z);
    return set_ogl_resource_quaternion_matrix_10058220(view + 0x34, quaternion);
}
}
