#pragma once

#include "../core/x87_trig.h"
#include <cmath>

namespace nr::graphics {

__attribute__((always_inline)) inline void* set_renderer_euler_matrix(void* output, float yaw, float pitch, float roll) {
    using nr2003::core::binding_sincos;
    float cy, sy, cp, sp, cr, sr;
    binding_sincos(yaw, cy, sy);
    binding_sincos(pitch, cp, sp);
    binding_sincos(roll, cr, sr);

    auto store = [output](unsigned index, long double value) __attribute__((always_inline)) {
        // Do not reload a rounded subnormal into the x87 stack.
        nr2003::core::binding_store_float(static_cast<unsigned char*>(output) + index * sizeof(float), value);
    };
    store(0, static_cast<long double>(cp) * cy);
    const auto pitch_roll_sin = static_cast<long double>(sr) * sp;
    store(1, static_cast<long double>(cy) * pitch_roll_sin - static_cast<long double>(cr) * sy);
    const auto pitch_roll_cos = static_cast<long double>(cr) * sp;
    store(2, static_cast<long double>(cy) * pitch_roll_cos + static_cast<long double>(sr) * sy);
    store(3, static_cast<long double>(cp) * sy);
    store(4, pitch_roll_sin * sy + static_cast<long double>(cr) * cy);
    store(5, pitch_roll_cos * sy - static_cast<long double>(sr) * cy);
    store(6, -static_cast<long double>(sp));
    store(7, static_cast<long double>(sr) * cp);
    store(8, static_cast<long double>(cr) * cp);
    return output;
}

__attribute__((always_inline)) inline void set_renderer_quaternion_matrix(
    volatile float* matrix, const volatile float* quaternion) {
    const long double w = quaternion[3];
    const long double twice_w = w + w;
    const long double wx = twice_w * quaternion[0];
    const long double wy = twice_w * quaternion[1];
    const long double wz = twice_w * quaternion[2];
    const volatile float ww = static_cast<float>(twice_w * quaternion[3]);
    const long double x = quaternion[0];
    const long double twice_x = x + x;
    const volatile float xy = static_cast<float>(twice_x * quaternion[1]);
    const volatile float xz = static_cast<float>(twice_x * quaternion[2]);
    const long double y = quaternion[1];
    const long double twice_y = y + y;
    const volatile float yz = static_cast<float>(twice_y * quaternion[2]);
    const volatile float yy = static_cast<float>(twice_y * quaternion[1]);
    const long double z = quaternion[2];
    const long double z_squared = z * z;
    const volatile float zz = static_cast<float>(z_squared + z_squared);
    const long double xx = twice_x * quaternion[0];

    matrix[0] = static_cast<float>((xx + ww) - 1.0L);
    matrix[1] = static_cast<float>(xy - wz);
    matrix[2] = static_cast<float>(xz + wy);
    matrix[3] = static_cast<float>(xy + wz);
    matrix[4] = static_cast<float>((static_cast<long double>(yy) + ww) - 1.0L);
    matrix[5] = static_cast<float>(yz - wx);
    matrix[6] = static_cast<float>(xz - wy);
    matrix[7] = static_cast<float>(yz + wx);
    matrix[8] = static_cast<float>((static_cast<long double>(zz) + ww) - 1.0L);
}

__attribute__((always_inline)) inline void get_renderer_matrix_angles(
    volatile float* yaw, volatile float* pitch, volatile float* roll, const volatile float* matrix) {
    using nr2003::core::binding_atan;
    const long double yaw_y = matrix[3];
    const long double yaw_x = matrix[0];
    *yaw = static_cast<float>(binding_atan(yaw_y, yaw_x));

    const long double cosine_y = matrix[3];
    const long double cosine_x = matrix[0];
#if defined(__clang__)
    const auto cosine = __builtin_elementwise_sqrt(cosine_x * cosine_x + cosine_y * cosine_y);
#else
    const auto cosine = std::sqrt(cosine_x * cosine_x + cosine_y * cosine_y);
#endif
    *pitch = static_cast<float>(binding_atan(-static_cast<long double>(matrix[6]), cosine));
    if (cosine < static_cast<long double>(0.01)) {
        const long double roll_y = matrix[5];
        const long double roll_x = matrix[2];
        const auto angle = static_cast<long double>(*yaw) - binding_atan(roll_y, roll_x);
        *roll = static_cast<float>(angle);
        if (matrix[6] > 0.0f) *roll = static_cast<float>(0x1.921fb6p+1L - angle);
    } else {
        const auto inverse = 1.0L / cosine;
        const auto y = -(inverse * matrix[3]);
        const auto x = inverse * matrix[0];
        const auto yz = x * matrix[5];
        const auto xz = y * matrix[2];
        const auto yy = x * matrix[4];
        const auto xy = y * matrix[1];
        *roll = static_cast<float>(binding_atan(-(yz + xz), yy + xy));
    }
}

} // namespace nr::graphics
