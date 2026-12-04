#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
using PbufferTexture = BOOL (__stdcall*)(void*, std::uint32_t);
// Preserve capability reloads across extension callbacks.
inline void select_capture_unit(std::uint32_t index) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = index;
            active(first + index);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + index);
        }
    }
}
inline void* bound_drawable(void* renderer) {
    auto* table = ogl_frame_field<const std::uint8_t*>(renderer, 0);
    const auto method = *reinterpret_cast<void* (__thiscall* const*)(void*)>(table + 0x24);
    return method(renderer);
}
}
// rend_ogl.dll 100124B0, 251 bytes.
bool __fastcall enter_ogl_pbuffer_capture_100124b0(void* object) {
    if (!ogl_frame_field<HDC>(object, 0xC)) return false;
    select_capture_unit(1);
    glDisable(GL_TEXTURE_2D);
    select_capture_unit(0);
    auto volatile bind = &glBindTexture;
    bind(GL_TEXTURE_2D, 0);
    glEnable(GL_TEXTURE_2D);
    bind(GL_TEXTURE_2D, ogl_frame_field<GLuint>(object, 4));
    const auto attach = ogl_frame_field<PbufferTexture>(ogl_capabilities_10075d60, 0x5F);
    const auto pbuffer = ogl_frame_field<void*>(object, 8);
    if (!attach || !attach(pbuffer, 0x2083)) return false;
    const auto context = ogl_frame_field<HGLRC>(object, 0x10);
    const auto dc = ogl_frame_field<HDC>(object, 0xC);
    return wglMakeCurrent(dc, context) != FALSE;
}
// rend_ogl.dll 100125B0, 233 bytes. Resolve the current drawable twice.
bool __fastcall leave_ogl_pbuffer_capture_100125b0(void* object) {
    if (!ogl_frame_field<HDC>(object, 0xC)) return false;
    select_capture_unit(1);
    glDisable(GL_TEXTURE_2D);
    select_capture_unit(0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<GLuint>(object, 4));
    const auto context = ogl_frame_field<HGLRC>(bound_drawable(ogl_renderer_interface_10079e64), 0x10);
    const auto dc = ogl_frame_field<HDC>(bound_drawable(ogl_renderer_interface_10079e64), 0xC);
    if (!wglMakeCurrent(dc, context)) return false;
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    const auto method = *reinterpret_cast<bool (__thiscall* const*)(void*)>(table + 0xC);
    return method(object);
}
// rend_ogl.dll 100126A0, 35 bytes.
bool __fastcall release_ogl_pbuffer_texture_100126a0(void* object) {
    const auto detach = ogl_frame_field<PbufferTexture>(ogl_capabilities_10075d60, 0x63);
    const auto pbuffer = ogl_frame_field<void*>(object, 8);
    return detach && detach(pbuffer, 0x2083) != FALSE;
}
// rend_ogl.dll 100126D0, 4 bytes.
std::uint32_t __fastcall read_ogl_pbuffer_texture_100126d0(void* object) {
    return ogl_frame_field<std::uint32_t>(object, 4);
}
}
