#include "ogl_framebuffer.h"
#include <GL/gl.h>

namespace nr::graphics {

// rend_ogl.dll 100143B3, 29 bytes. Actual callers pass three cdecl arguments, which this body ignores.
bool __cdecl consume_ogl_error_100143b3(const char*, std::uint32_t, std::uint32_t) {
    return glGetError() != GL_NO_ERROR;
}

// rend_ogl.dll 10006910, 176 bytes. Only the accessed fields, not a complete drawable layout, are proved.
std::int32_t __fastcall activate_ogl_drawable_10006910(void* drawable) {
    auto old_dc = ogl_frame_field<HDC>(drawable, 0x0C);
    const auto acquired = GetDC(ogl_frame_field<HWND>(drawable, 8));
    ogl_frame_field<HDC>(drawable, 0x0C) = acquired;
    if (!acquired) {
        ogl_frame_field<HDC>(drawable, 0x0C) = old_dc;
        old_dc = nullptr;
    }
    GetPixelFormat(ogl_frame_field<HDC>(drawable, 0x0C));
    const auto context = ogl_frame_field<HGLRC>(drawable, 0x10);
    const auto current = wglMakeCurrent(ogl_frame_field<HDC>(drawable, 0x0C), context);
    if (old_dc) ReleaseDC(ogl_frame_field<HWND>(drawable, 8), old_dc);
    if (!current) {
        GetLastError();
        consume_ogl_error_100143b3(ogl_context_failure_path_1006a440, 0x18B, 1);
        return 0;
    }
    consume_ogl_error_100143b3(ogl_context_success_path_1006a488, 0x190, 1);
    GetClientRect(ogl_frame_field<HWND>(drawable, 8),
        reinterpret_cast<RECT*>(reinterpret_cast<std::uintptr_t>(drawable) + 0x14));
    const auto left = ogl_frame_field<std::int32_t>(drawable, 0x14);
    if (left == ogl_frame_field<std::int32_t>(drawable, 0x1C))
        ogl_frame_field<std::int32_t>(drawable, 0x1C) = static_cast<std::int32_t>(static_cast<std::uint32_t>(left) + 1u);
    const auto top = ogl_frame_field<std::int32_t>(drawable, 0x18);
    if (top == ogl_frame_field<std::int32_t>(drawable, 0x20))
        ogl_frame_field<std::int32_t>(drawable, 0x20) = static_cast<std::int32_t>(static_cast<std::uint32_t>(top) + 1u);
    return 1;
}

}
