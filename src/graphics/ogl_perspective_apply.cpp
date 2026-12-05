#include "ogl_perspective_apply.h"
#include "ogl_smaa_postfx.h"
#include <cstdint>
#include <cstring>

namespace nr::graphics {

// rend_ogl.dll 10004430..1000474A.
std::uint32_t __fastcall apply_ogl_perspective_10004430(void* view_ptr) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    if (view[0xBD] == 0) {
        const std::int32_t span_x =
            *reinterpret_cast<const std::int32_t*>(view + 0x14) -
            *reinterpret_cast<const std::int32_t*>(view + 0x0C) + 1;
        const std::int32_t span_y =
            *reinterpret_cast<const std::int32_t*>(view + 0x18) -
            *reinterpret_cast<const std::int32_t*>(view + 0x10) + 1;
        const float aspect = (span_x != 0 && span_y != 0)
            ? (static_cast<float>(span_x) / static_cast<float>(span_y))
            : ogl_upload_one_100653d0;

        set_ogl_perspective_frustum_100043c0(
            view + 0xBE,
            nullptr,
            *reinterpret_cast<const float*>(view + 0xE6),
            aspect * *reinterpret_cast<const float*>(view + 0xEA),
            *reinterpret_cast<const float*>(view + 0xEE),
            *reinterpret_cast<const float*>(view + 0xF2),
            *reinterpret_cast<const float*>(view + 0xD6),
            *reinterpret_cast<const float*>(view + 0xDA));
        view[0xBD] = 1;
    }

    auto* base = view - 4;
    *reinterpret_cast<float*>(view + 0xDE) = static_cast<float>(get_ogl_perspective_zoom_10004da0(base, nullptr, 0));
    *reinterpret_cast<float*>(view + 0xE2) = static_cast<float>(get_ogl_perspective_zoom_10004da0(base, nullptr, 1));

    using GetSurfaceInfoFn = const std::uint8_t*(__thiscall*)(void*);
    auto* renderer = ogl_renderer_interface_10079e64;
    auto* renderer_vtbl = *reinterpret_cast<void***>(renderer);
    const std::uint8_t* surface_info = reinterpret_cast<GetSurfaceInfoFn>(renderer_vtbl[0x210 / 4])(renderer);
    const std::int32_t surface_height = *reinterpret_cast<const std::int32_t*>(surface_info + 0x20);

    const std::int32_t x0 = *reinterpret_cast<const std::int32_t*>(view + 0x0C);
    const std::int32_t y0 = *reinterpret_cast<const std::int32_t*>(view + 0x10);
    const std::int32_t x1 = *reinterpret_cast<const std::int32_t*>(view + 0x14);
    const std::int32_t y1 = *reinterpret_cast<const std::int32_t*>(view + 0x18);
    const std::int32_t vp_x = x0;
    const std::int32_t vp_y = surface_height - y1;
    const std::int32_t vp_w = (x1 - x0) + 1;
    const std::int32_t vp_h = (y1 - y0) + 1;
    glViewport(vp_x, vp_y, vp_w, vp_h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xC6)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xCA)),
        -static_cast<double>(*reinterpret_cast<const float*>(view + 0xD2)),
        -static_cast<double>(*reinterpret_cast<const float*>(view + 0xCE)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xBE)),
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xC2)));
    glDepthRange(0.0, 1.0);

    float projection[16];
    glGetFloatv(GL_PROJECTION_MATRIX, projection);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    if (view[0x1C] != 0) {
        glScalef(-1.0f, 1.0f, 1.0f);
        glFrontFace(GL_CW);
    } else {
        glFrontFace(GL_CCW);
    }

    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(270.0f, 1.0f, 0.0f, 0.0f);

    const std::uint32_t rotation_mode = *reinterpret_cast<const std::uint32_t*>(view + 0x29);
    if (rotation_mode == 0) {
        glRotatef(
            -*reinterpret_cast<const float*>(view + 0x9D),
            *reinterpret_cast<const float*>(view + 0xA1),
            *reinterpret_cast<const float*>(view + 0xA5),
            *reinterpret_cast<const float*>(view + 0xA9));
    } else if (rotation_mode == 1) {
        glRotatef(-*reinterpret_cast<const float*>(view + 0x99), 1.0f, 0.0f, 0.0f);
        glRotatef(-*reinterpret_cast<const float*>(view + 0x95), 0.0f, 1.0f, 0.0f);
        glRotatef(-*reinterpret_cast<const float*>(view + 0x91), 0.0f, 0.0f, 1.0f);
    }

    glTranslatef(
        -*reinterpret_cast<const float*>(view + 0x1D),
        -*reinterpret_cast<const float*>(view + 0x21),
        -*reinterpret_cast<const float*>(view + 0x25));

    float modelview[16];
    float combined[16];
    float copied[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, modelview);
    multiply_ogl_perspective_matrices_100591c7(combined, modelview, projection);
    transfer_ogl_float_matrix_10058b60(copied, nullptr, combined);
    transfer_ogl_word_matrix_10058d50(view + 0x51, nullptr, reinterpret_cast<const std::uint32_t*>(copied));
    transpose_ogl_float_matrix_10058dc0(view + 0x51);

    ogl_smaa::record_primary_camera(vp_x, vp_y, vp_w, vp_h, projection, modelview);

    if (view[0xF6] != 0) {
        using SetClipFn = void(__thiscall*)(void*, std::uint32_t, std::uint32_t);
        auto* view_vtbl = *reinterpret_cast<void***>(view);
        reinterpret_cast<SetClipFn>(view_vtbl[0x44 / 4])(
            view,
            *reinterpret_cast<const std::uint32_t*>(view + 0xF7),
            *reinterpret_cast<const std::uint32_t*>(view + 0xFB));
    } else {
        glMatrixMode(GL_PROJECTION);
        ogl_smaa::apply_active_jitter_to_current_projection();
        glMatrixMode(GL_MODELVIEW);
    }

    return consume_ogl_error_100143b3(ogl_perspective_apply_path_1006a360, 0xE4, 1) == 0 ? 1u : 0u;
}

// rend_ogl.dll 10004800..100048A3.
std::uint32_t __fastcall set_ogl_perspective_clip_10004800(
    void* view_ptr,
    void*,
    std::uint32_t near_bits,
    std::uint32_t far_bits) {
    auto* view = static_cast<std::uint8_t*>(view_ptr);
    float new_near = 0.0f;
    float new_far = 0.0f;
    std::memcpy(&new_near, &near_bits, sizeof(float));
    std::memcpy(&new_far, &far_bits, sizeof(float));

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const double inv_near =
        static_cast<double>(ogl_upload_one_100653d0) /
        static_cast<double>(*reinterpret_cast<const float*>(view + 0xBE));
    const double near_d = static_cast<double>(new_near);
    glFrustum(
        inv_near * static_cast<double>(*reinterpret_cast<const float*>(view + 0xC6)) * near_d,
        inv_near * static_cast<double>(*reinterpret_cast<const float*>(view + 0xCA)) * near_d,
        -(inv_near * static_cast<double>(*reinterpret_cast<const float*>(view + 0xD2)) * near_d),
        -(inv_near * static_cast<double>(*reinterpret_cast<const float*>(view + 0xCE)) * near_d),
        near_d,
        static_cast<double>(new_far));
    ogl_smaa::apply_active_jitter_to_current_projection();
    glMatrixMode(GL_MODELVIEW);

    view[0xF6] = 1;
    *reinterpret_cast<std::uint32_t*>(view + 0xF7) = near_bits;
    *reinterpret_cast<std::uint32_t*>(view + 0xFB) = far_bits;
    return 0;
}

}
