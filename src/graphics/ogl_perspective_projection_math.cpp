#include "ogl_perspective_projection.h"
#include <cmath>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

const float ogl_projection_radians_100653f0 = 0x1.1df472p-6f;
const float ogl_projection_reference_angle_10065570 = 90.0f;

// rend_ogl.dll 10004DA0..10004DFC.
double __fastcall get_ogl_perspective_zoom_10004da0(void* view_ptr, void*, std::uint32_t unscaled) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    const double fov_tan = std::tan(
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xEA)) *
        static_cast<double>(ogl_region_offset_scale_10065558));
    const double ref_tan = std::tan(
        static_cast<double>(ogl_projection_radians_100653f0) *
        static_cast<double>(ogl_projection_reference_angle_10065570) *
        static_cast<double>(ogl_region_offset_scale_10065558));

    const std::int32_t span =
        *reinterpret_cast<const std::int32_t*>(view + 0x18) -
        *reinterpret_cast<const std::int32_t*>(view + 0x10);
    double zoom = (fov_tan / ref_tan) *
        (static_cast<double>(ogl_projection_pixels_1006556c) / static_cast<double>(span));
    *reinterpret_cast<float*>(view + 0x0C) = static_cast<float>(zoom);

    if (static_cast<std::uint8_t>(unscaled) == 0) {
        const auto* renderer = static_cast<const std::uint8_t*>(ogl_renderer_interface_10079e64);
        zoom *= static_cast<double>(*reinterpret_cast<const float*>(renderer + 0x6B));
    }
    return zoom;
}

// rend_ogl.dll 10004E70..10004EE2.
std::uint32_t __fastcall set_ogl_explicit_frustum_10004e70(
    void* view_ptr,
    void*,
    std::uint32_t near_bits,
    std::uint32_t far_bits,
    std::uint32_t left_bits,
    std::uint32_t right_bits,
    std::uint32_t bottom_bits,
    std::uint32_t top_bits) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    *reinterpret_cast<std::uint32_t*>(view + 0xC2) = near_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xC6) = far_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xCA) = left_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xCE) = right_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xD2) = bottom_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xD6) = top_bits;
    view[0xC1] = 1;

    float near_val = 0.0f;
    float left_val = 0.0f;
    float right_val = 0.0f;
    std::memcpy(&near_val, &near_bits, sizeof(float));
    std::memcpy(&left_val, &left_bits, sizeof(float));
    std::memcpy(&right_val, &right_bits, sizeof(float));

    const float span = std::fabs(left_val - right_val);
    const double angle = std::atan2(static_cast<double>(span) / static_cast<double>(near_val), 1.0) * 2.0;
    *reinterpret_cast<float*>(view + 0xEA) = static_cast<float>(angle);

    std::uint32_t span_bits = 0;
    std::memcpy(&span_bits, &span, sizeof(span_bits));
    return span_bits;
}

}
