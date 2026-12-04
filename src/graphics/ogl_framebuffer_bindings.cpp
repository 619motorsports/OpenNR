#include "ogl_framebuffer.h"
#include "ogl_gamma_control.h"
#include <GL/gl.h>

namespace nr::graphics {

// rend_ogl.dll 10012C80..10012CEA, renderer slot 0C. Keep reads between the native stores.
std::uint32_t __fastcall set_ogl_viewport_10012c80(OglRendererStorage* renderer, void*,
    volatile std::uint32_t x_home, volatile std::uint32_t y_home,
    volatile std::uint32_t width_home, volatile std::uint32_t height_home) {
    const auto width = width_home;
    const auto x = x_home;
    const auto previous_x = ogl_frame_field<std::uint32_t>(renderer, 0x7E);
    const auto y = y_home;
    const auto height = height_home;
    if (x == previous_x && y == ogl_frame_field<std::uint32_t>(renderer, 0x82) &&
        width == ogl_frame_field<std::uint32_t>(renderer, 0x86) &&
        height == ogl_frame_field<std::uint32_t>(renderer, 0x8A)) return height;
    ogl_frame_field<std::uint32_t>(renderer, 0x86) = width;
    auto* drawable = ogl_frame_field<void*>(renderer, 0xAA);
    ogl_frame_field<std::uint32_t>(renderer, 0x7E) = x;
    ogl_frame_field<std::uint32_t>(renderer, 0x82) = y;
    const auto bottom = ogl_frame_field<std::uint32_t>(drawable, 0x20);
    ogl_frame_field<std::uint32_t>(renderer, 0x8A) = height;
    glViewport(static_cast<GLint>(x), static_cast<GLint>(bottom - y - height),
        static_cast<GLsizei>(width), static_cast<GLsizei>(height));
    return apply_ogl_gamma_1001497b(renderer);
}

// rend_ogl.dll 10012D60, 107 bytes.
std::int32_t __fastcall bind_ogl_drawable_10012d60(OglRendererStorage* renderer, void*, void* drawable) {
    if (ogl_frame_field<void*>(renderer, 0xAA)) {
        using Reset = void (__thiscall*)(OglRendererStorage*);
        auto* table = ogl_frame_field<void**>(renderer, 0);
        reinterpret_cast<Reset>(table[0x180 / 4])(renderer);
    }
    if (drawable) {
        if (activate_ogl_drawable_10006910(drawable) != 1) {
            ogl_frame_field<void*>(renderer, 0xAA) = nullptr;
            return 0;
        }
        const auto context = ogl_frame_field<HGLRC>(drawable, 0x10);
        if (wglGetCurrentContext() != context) {
            ogl_frame_field<void*>(renderer, 0xAA) = nullptr;
            return 0;
        }
    }
    ogl_frame_field<void*>(renderer, 0xAA) = drawable;
    return 1;
}

// rend_ogl.dll 10012DD0, 22 bytes.
bool __fastcall is_ogl_bound_drawable_10012dd0(OglRendererStorage* renderer, void*, void* drawable) {
    return drawable == ogl_frame_field<void*>(renderer, 0xAA);
}

// rend_ogl.dll 10012DF0, 7 bytes.
void* __fastcall get_ogl_bound_drawable_10012df0(OglRendererStorage* renderer) {
    return ogl_frame_field<void*>(renderer, 0xAA);
}

// rend_ogl.dll 10015760, 7 bytes. This is a distinct actual native interface entry.
void* __fastcall get_ogl_scissor_drawable_10015760(OglRendererStorage* renderer) {
    return ogl_frame_field<void*>(renderer, 0xAA);
}

// rend_ogl.dll 10012E00, 27 bytes.
bool __fastcall has_ogl_drawable_window_10012e00(void*, void*, void* drawable, HWND window) {
    return drawable && window == ogl_frame_field<HWND>(drawable, 8);
}

// rend_ogl.dll 10012E20, 16 bytes. Slot zero retains the native receiver and DWORD argument.
void __fastcall dispatch_ogl_drawable_10012e20(void*, void*, void* drawable, std::uint32_t argument) {
    using Dispatch = void (__thiscall*)(void*, std::uint32_t);
    auto* table = ogl_frame_field<void**>(drawable, 0);
    reinterpret_cast<Dispatch>(table[0])(drawable, argument);
}

// rend_ogl.dll 10012CF0, 48 bytes. Interleaved reads and output writes preserve aliased output behavior.
void __fastcall get_ogl_viewport_10012cf0(OglRendererStorage* renderer, void*, std::int32_t* x,
    std::int32_t* y, std::int32_t* width, std::int32_t* height) {
    *x = ogl_frame_field<std::int32_t>(renderer, 0x7E);
    *y = ogl_frame_field<std::int32_t>(renderer, 0x82);
    *width = ogl_frame_field<std::int32_t>(renderer, 0x86);
    *height = ogl_frame_field<std::int32_t>(renderer, 0x8A);
}

// rend_ogl.dll 10012D20, 23 bytes.
void __fastcall set_ogl_scissor_origin_10012d20(OglRendererStorage* renderer, void*, std::int32_t x, std::int32_t y) {
    ogl_frame_field<std::int32_t>(renderer, 0x8E) = x;
    ogl_frame_field<std::int32_t>(renderer, 0x92) = y;
}

// rend_ogl.dll 10012D40, 20 bytes.
void __fastcall get_ogl_zero_origin_10012d40(void*, void*, std::int32_t* origin) {
    origin[0] = 0;
    origin[1] = 0;
}

// rend_ogl.dll 10012E90, 134 bytes. All coordinate arithmetic retains native DWORD wrapping.
void __fastcall set_ogl_scissor_10012e90(OglRendererStorage* renderer, void*, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height) {
    ogl_frame_field<std::int32_t>(renderer, 0x9A) = y;
    auto* current = static_cast<OglRendererStorage*>(reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64));
    ogl_frame_field<std::int32_t>(renderer, 0x96) = x;
    ogl_frame_field<std::int32_t>(renderer, 0x9E) = width;
    auto* table = ogl_frame_field<void**>(current, 0);
    ogl_frame_field<std::int32_t>(renderer, 0xA2) = height;
    using GetDrawable = void* (__thiscall*)(OglRendererStorage*);
    auto* drawable = reinterpret_cast<GetDrawable>(table[0x210 / 4])(current);
    const auto clip_height = ogl_frame_field<std::uint32_t>(renderer, 0xA2);
    const auto clip_width = ogl_frame_field<std::uint32_t>(renderer, 0x9E);
    const auto bottom = ogl_frame_field<std::uint32_t>(drawable, 0x20);
    const auto clip_y = ogl_frame_field<std::uint32_t>(renderer, 0x9A);
    const auto offset_y = ogl_frame_field<std::uint32_t>(renderer, 0x92);
    const auto offset_x = ogl_frame_field<std::uint32_t>(renderer, 0x8E);
    const auto clip_x = ogl_frame_field<std::uint32_t>(renderer, 0x96);
    glScissor(static_cast<std::int32_t>(offset_x + clip_x),
        static_cast<std::int32_t>(offset_y + bottom - clip_y - clip_height),
        static_cast<GLsizei>(clip_width), static_cast<GLsizei>(clip_height));
    glEnable(GL_SCISSOR_TEST);
}

// rend_ogl.dll 10012F20, 51 bytes.
void __fastcall get_ogl_scissor_10012f20(OglRendererStorage* renderer, void*, std::int32_t* x,
    std::int32_t* y, std::int32_t* width, std::int32_t* height) {
    *x = ogl_frame_field<std::int32_t>(renderer, 0x96);
    *y = ogl_frame_field<std::int32_t>(renderer, 0x9A);
    *width = ogl_frame_field<std::int32_t>(renderer, 0x9E);
    *height = ogl_frame_field<std::int32_t>(renderer, 0xA2);
}

}
