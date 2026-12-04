#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <Windows.h>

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
        parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ogl_frame_field<GLint>(ogl_configuration_10079ed0, 0x10));
        minimum = ogl_frame_field<GLint>(ogl_configuration_10079ed0, 0x14);
    } else {
        parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        minimum = GL_LINEAR;
    }
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minimum);
    const auto parameter_f = &glTexParameterf;
    if (anisotropic && ogl_frame_field<std::int32_t>(ogl_configuration_10079ed0, 0x2A) == 2) {
        const GLfloat value = ogl_frame_field<GLfloat>(ogl_configuration_10079ed0, 0x18);
        if (value > 1.0f) {
            parameter_f(GL_TEXTURE_2D, 0x84FE, value);
        }
    }
    parameter_f(GL_TEXTURE_2D, 0x8066, 1.0f);
}
}

