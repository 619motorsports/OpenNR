#include "ogl_perspective_view.h"
#include <cmath>
#include <cstdint>

namespace nr::graphics {

// rend_ogl.dll 100043C0..1000442F.
void __fastcall set_ogl_perspective_frustum_100043c0(
    void* out_ptr,
    void*,
    float fov,
    float aspect,
    float near_z,
    float far_z,
    float offset_x,
    float offset_y) {
    auto* out = static_cast<float*>(out_ptr);
    out[0] = near_z;
    out[1] = far_z;

    const double half_w = std::tan(static_cast<double>(fov) * ogl_initial_math_10065560) * static_cast<double>(near_z);
    const double half_h = half_w / static_cast<double>(aspect);

    const double shift_x = (half_w - (-half_w)) * static_cast<double>(offset_x) * static_cast<double>(ogl_region_offset_scale_10065558);
    const float shift_y = static_cast<float>(
        (half_h - (-half_h)) * static_cast<double>(offset_y) * static_cast<double>(ogl_region_offset_scale_10065558));

    out[2] = static_cast<float>(-half_w - shift_x);
    out[3] = static_cast<float>(half_w - shift_x);
    out[4] = static_cast<float>(-half_h - static_cast<double>(shift_y));
    out[5] = static_cast<float>(half_h - static_cast<double>(shift_y));
}

// rend_ogl.dll 100049F0..10004A3E.
void* __fastcall set_ogl_perspective_orientation_100049f0(
    void* view_ptr,
    void*,
    float yaw,
    float pitch,
    float roll) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    *reinterpret_cast<std::uint32_t*>(view + 0x2D) = 1;
    *reinterpret_cast<float*>(view + 0x95) = ogl_perspective_angle_scale_100653f4 * yaw;
    *reinterpret_cast<float*>(view + 0x99) = ogl_perspective_angle_scale_100653f4 * pitch;
    *reinterpret_cast<float*>(view + 0x9D) = ogl_perspective_angle_scale_100653f4 * roll;
    return set_ogl_resource_rotation_10058300(view + 0x31, yaw, pitch, roll);
}

}
