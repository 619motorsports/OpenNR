#include "ogl_first_context.h"

namespace nr::graphics {
// rend_ogl.dll 1000B1F0, 213 bytes.
void __fastcall load_ogl_multitexture_1000b1f0(void* capabilities, void*, const char* active_name,
    const char* client_name, const char* coordinate_name, GLenum maximum_enum, GLenum first_unit) {
    const auto active = wglGetProcAddress(active_name);
    ogl_frame_field<PROC>(capabilities, 0x2B) = active;
    const auto client = wglGetProcAddress(client_name);
    ogl_frame_field<PROC>(capabilities, 0x2F) = client;
    const auto coordinate = wglGetProcAddress(coordinate_name);
    ogl_frame_field<PROC>(capabilities, 0x33) = coordinate;
    ogl_frame_field<GLenum>(capabilities, 0x27) = first_unit;
    glGetIntegerv(maximum_enum, reinterpret_cast<GLint*>(reinterpret_cast<std::uintptr_t>(capabilities) + 0x19));
    if (!consume_ogl_error_100143b3(ogl_initial_text_1006ebc8, 0x234, 0)) {
        const auto current_active = ogl_frame_field<OglTextureUnit>(capabilities, 0x2B);
        if (current_active) {
            const auto current_client = ogl_frame_field<OglTextureUnit>(capabilities, 0x2F);
            if (current_client) {
                const auto current_coordinate = ogl_frame_field<PROC>(capabilities, 0x33);
                if (current_coordinate) {
                    auto unit = ogl_frame_field<std::int32_t>(capabilities, 0x19);
                    if (unit >= 2) {
                        --unit;
                        do {
                            const auto active_base = ogl_frame_field<GLenum>(capabilities, 0x27);
                            const auto activate = ogl_frame_field<OglTextureUnit>(capabilities, 0x2B);
                            activate(active_base + static_cast<std::uint32_t>(unit));
                            const auto client_base = ogl_frame_field<GLenum>(capabilities, 0x27);
                            const auto activate_client = ogl_frame_field<OglTextureUnit>(capabilities, 0x2F);
                            activate_client(client_base + static_cast<std::uint32_t>(unit));
                            glDisable(GL_TEXTURE_2D);
                            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                            --unit;
                        } while (unit >= 0);
                        if (!consume_ogl_error_100143b3(ogl_initial_text_1006ec10, 0x251, 0)) return;
                    }
                }
            }
        }
    }
    ogl_frame_field<std::int32_t>(capabilities, 0x19) = 1;
}
}
