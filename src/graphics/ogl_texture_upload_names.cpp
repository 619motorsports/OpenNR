#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 10034D90, 347 bytes.
void __fastcall create_ogl_texture_name_10034d90(void* object, void*, std::uint8_t anisotropic) {
    GLuint texture = 0;
    glGenTextures(1, &texture);
    std::uint32_t index = 0;
    while (index < 0x800 && ogl_texture_names_1016d9d0[index]) ++index;
    if (index == 0x800) index = 0xFFFFFFFFu;
    ogl_frame_field<std::uint32_t>(object, 0x8C) = index;
    const auto slot = reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u;
    *reinterpret_cast<volatile GLuint*>(slot) = texture;
    if (consume_ogl_error_100143b3(ogl_upload_path_10072150, 0x390, 1) || !texture) return;
    glBindTexture(GL_TEXTURE_2D, texture);
    const auto wrap_s = ogl_frame_field<std::uint16_t>(object, 0x6C);
    const auto parameter_i = &glTexParameteri;
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_s ? ogl_frame_field<GLint>(ogl_capabilities_10075d60, 0x15) : GL_REPEAT);
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, ogl_frame_field<std::uint16_t>(object, 0x6E) ? ogl_frame_field<GLint>(ogl_capabilities_10075d60, 0x15) : GL_REPEAT);
    GLint minimum;
    if (ogl_frame_field<std::int32_t>(object, 0x78) > 1) {
        parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ogl_frame_field<GLint>(ogl_texture_filter_state_10079ee0, 0));
        minimum = ogl_frame_field<GLint>(ogl_texture_filter_state_10079ee0, 4);
    } else {
        parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        minimum = GL_LINEAR;
    }
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minimum);
    const auto parameter_f = &glTexParameterf;
    if (anisotropic && ogl_frame_field<std::int32_t>(ogl_texture_filter_state_10079ee0, 0x1A) == 2) {
        std::uint32_t status;
        __asm {
            FLD DWORD PTR [ogl_texture_filter_state_10079ee0 + 8]
            FCOMP DWORD PTR [ogl_upload_one_100653d0]
            FNSTSW AX
            AND EAX, 4100h
            MOV status, EAX
        }
        if (!status) {
            GLfloat value;
            __asm {
                FLD DWORD PTR [ogl_texture_filter_state_10079ee0 + 8]
                FSTP DWORD PTR value
            }
            parameter_f(GL_TEXTURE_2D, 0x84FE, value);
        }
    }
    parameter_f(GL_TEXTURE_2D, 0x8066, 1.0f);
}
}
