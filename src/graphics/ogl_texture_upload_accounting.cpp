#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 10035CF0, 655 bytes.
std::int32_t __cdecl size_ogl_texture_level_10035cf0(GLuint texture, GLint level) {
    GLint compressed_size = 0;
    glBindTexture(GL_TEXTURE_2D, texture);
    const auto query = &glGetTexLevelParameteriv;
    GLint format;
    query(GL_TEXTURE_2D, level, GL_TEXTURE_INTERNAL_FORMAT, &format);
    const auto actual_format = format;
    GLint width, height;
    if (actual_format == 0x83F1 || actual_format == 0x83F2) {
        query(GL_TEXTURE_2D, level, 0x86A0, &compressed_size);
        return compressed_size;
    }
    query(GL_TEXTURE_2D, level, GL_TEXTURE_WIDTH, &width);
    query(GL_TEXTURE_2D, level, GL_TEXTURE_HEIGHT, &height);
    std::uint32_t bits;
    if (actual_format == 0x8779) bits = 2;
    else if (actual_format == 0x86DC || actual_format == 0x86F6) {
        GLint first, second, third;
        query(GL_TEXTURE_2D, level, 0x871D, &first);
        query(GL_TEXTURE_2D, level, 0x871E, &second);
        query(GL_TEXTURE_2D, level, 0x871F, &third);
        if (actual_format == 0x86DC) {
            GLint fourth;
            query(GL_TEXTURE_2D, level, 0x8061, &fourth);
            bits = static_cast<std::uint32_t>(fourth) + static_cast<std::uint32_t>(third) + static_cast<std::uint32_t>(second) + static_cast<std::uint32_t>(first);
        } else bits = static_cast<std::uint32_t>(third) + static_cast<std::uint32_t>(second) + static_cast<std::uint32_t>(first);
    } else {
        GLint red, green, blue, alpha, luminance;
        query(GL_TEXTURE_2D, level, GL_TEXTURE_RED_SIZE, &red);
        query(GL_TEXTURE_2D, level, GL_TEXTURE_GREEN_SIZE, &green);
        query(GL_TEXTURE_2D, level, GL_TEXTURE_BLUE_SIZE, &blue);
        query(GL_TEXTURE_2D, level, GL_TEXTURE_ALPHA_SIZE, &alpha);
        query(GL_TEXTURE_2D, level, GL_TEXTURE_LUMINANCE_SIZE, &luminance);
        bits = static_cast<std::uint32_t>(luminance) + static_cast<std::uint32_t>(alpha) + static_cast<std::uint32_t>(blue) + static_cast<std::uint32_t>(green) + static_cast<std::uint32_t>(red);
    }
    return static_cast<std::int32_t>(bits * static_cast<std::uint32_t>(height) * static_cast<std::uint32_t>(width)) >> 3;
}
}
