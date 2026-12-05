#include "ogl_perspective_region.h"
#include "ogl_smaa_postfx.h"
#include <cstdint>
#include <intrin.h>

namespace nr::graphics {

// rend_ogl.dll 10004750..100047F1. The five matrix views share one scratch block.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void* __fastcall capture_ogl_perspective_matrix_10004750(void*, void*, void*) {
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    volatile std::uint32_t scratch[80];
    const auto capture = glGetFloatv;
    capture(GL_PROJECTION_MATRIX, reinterpret_cast<float*>(const_cast<std::uint32_t*>(scratch)));
    for (std::uint32_t i = 0; i != 16; ++i) scratch[48 + i] = scratch[i];
    capture(GL_MODELVIEW_MATRIX, reinterpret_cast<float*>(const_cast<std::uint32_t*>(scratch)));
    for (std::uint32_t i = 0; i != 16; ++i) scratch[16 + i] = scratch[i];
    multiply_ogl_perspective_matrices_100591c7(const_cast<std::uint32_t*>(scratch + 32),
        const_cast<std::uint32_t*>(scratch + 16), const_cast<std::uint32_t*>(scratch + 48));
    transfer_ogl_float_matrix_10058b60(const_cast<std::uint32_t*>(scratch + 64), nullptr,
        const_cast<std::uint32_t*>(scratch + 32));
    auto* const output = reinterpret_cast<void*>(homes[0]);
    transfer_ogl_word_matrix_10058d50(output, nullptr, scratch + 64);
    return transpose_ogl_float_matrix_10058dc0(output);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// rend_ogl.dll 100048B0..1000491F.
std::uint32_t __fastcall reset_ogl_perspective_clip_100048b0(void* view_ptr) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    view[0xF6] = 0;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xC6)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xCA)),
        -static_cast<double>(*reinterpret_cast<const float*>(view + 0xD2)),
        -static_cast<double>(*reinterpret_cast<const float*>(view + 0xCE)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xBE)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xC2)));
    ogl_smaa::apply_active_jitter_to_current_projection();
    glMatrixMode(GL_MODELVIEW);
    return 0;
}

// rend_ogl.dll 10004B00..10004D7B.
std::uint32_t __fastcall intersect_ogl_perspective_rectangle_10004b00(
    void* view_ptr,
    void*,
    std::uint32_t x_u,
    std::uint32_t y_u,
    std::uint32_t w_u,
    std::uint32_t h_u,
    std::uint32_t clip_left_u,
    std::uint32_t clip_top_u,
    std::uint32_t clip_right_u,
    std::uint32_t clip_bottom_u) {
    const auto x = static_cast<std::int32_t>(x_u);
    const auto y = static_cast<std::int32_t>(y_u);
    const auto w = static_cast<std::int32_t>(w_u);
    const auto h = static_cast<std::int32_t>(h_u);
    const auto clip_left = static_cast<std::int32_t>(clip_left_u);
    const auto clip_top = static_cast<std::int32_t>(clip_top_u);
    const auto clip_right = static_cast<std::int32_t>(clip_right_u);
    const auto clip_bottom = static_cast<std::int32_t>(clip_bottom_u);

    if (x >= clip_right || y >= clip_bottom) {
        return 0;
    }
    const std::int32_t x2 = x + w;
    if (x2 <= clip_left) {
        return 0;
    }
    const std::int32_t y2 = y + h;
    if (y2 <= clip_top || w < 1 || h < 1) {
        return 0;
    }

    auto* view = static_cast<std::uint8_t*>(view_ptr);
    auto* base = view - 4;
    using SetRectFn = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    auto* vtable = *reinterpret_cast<void***>(base);
    reinterpret_cast<SetRectFn>(vtable[6])(base, x, y, w, h);

    if (x >= clip_left && y >= clip_top && x2 < clip_right && y2 < clip_bottom) {
        return 1;
    }

    const std::int32_t span_x =
        *reinterpret_cast<const std::int32_t*>(base + 0x18) -
        *reinterpret_cast<const std::int32_t*>(base + 0x10) + 1;
    const std::int32_t span_y =
        *reinterpret_cast<const std::int32_t*>(base + 0x1C) -
        *reinterpret_cast<const std::int32_t*>(base + 0x14) + 1;
    const float aspect = (span_x != 0 && span_y != 0)
        ? (static_cast<float>(span_x) / static_cast<float>(span_y))
        : ogl_upload_one_100653d0;

    set_ogl_perspective_frustum_100043c0(
        base + 0xC2,
        nullptr,
        *reinterpret_cast<const float*>(base + 0xEA),
        aspect * *reinterpret_cast<const float*>(base + 0xEE),
        *reinterpret_cast<const float*>(base + 0xF2),
        *reinterpret_cast<const float*>(base + 0xF6),
        *reinterpret_cast<const float*>(base + 0xDA),
        *reinterpret_cast<const float*>(base + 0xDE));
    base[0xC1] = 1;

    const float f_left = *reinterpret_cast<const float*>(view + 0xC6);
    const float f_right = *reinterpret_cast<const float*>(view + 0xCA);
    const float f_bottom = *reinterpret_cast<const float*>(view + 0xCE);
    const float f_top = *reinterpret_cast<const float*>(view + 0xD2);

    std::int32_t out_x = x;
    std::int32_t out_y = y;
    std::int32_t out_w = w;
    std::int32_t out_h = h;
    float new_left = f_left;
    float new_right = f_right;
    float new_bottom = f_bottom;
    float new_top = f_top;

    if (x < clip_left) {
        out_x = clip_left;
        new_left = (static_cast<float>(clip_left - x) / static_cast<float>(w)) * (f_right - f_left) + f_left;
    }
    if (x2 > clip_right) {
        out_w = clip_right - x;
        new_right = (static_cast<float>(out_w) / static_cast<float>(w)) * (f_right - f_left) + f_left;
    }
    if (y < clip_top) {
        out_y = clip_top;
        new_bottom = (static_cast<float>(clip_top - y) / static_cast<float>(h)) * (f_top - f_bottom) + f_bottom;
    }
    if (y2 > clip_bottom) {
        out_h = clip_bottom - y;
        new_top = (static_cast<float>(out_h) / static_cast<float>(h)) * (f_top - f_bottom) + f_bottom;
    }

    *reinterpret_cast<float*>(view + 0xC6) = new_left;
    *reinterpret_cast<float*>(view + 0xCA) = new_right;
    *reinterpret_cast<float*>(view + 0xCE) = new_bottom;
    *reinterpret_cast<float*>(view + 0xD2) = new_top;

    vtable = *reinterpret_cast<void***>(base);
    reinterpret_cast<SetRectFn>(vtable[6])(base, out_x, out_y, out_w, out_h);
    return 1;
}

}
