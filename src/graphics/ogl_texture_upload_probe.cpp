#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 100350A0, 214 bytes.
std::uint32_t __stdcall probe_ogl_texture_shape_100350a0(GLint internal, GLenum external, std::int32_t width, std::int32_t height, volatile std::uint32_t* rows, volatile std::uint32_t* columns) {
    GLint format = 0;
    *rows = 1;
    *columns = 1;
    for (;;) {
        glTexImage2D(0x8064, 0, internal, width, height, 0, external, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
        if (!consume_ogl_error_100143b3(ogl_upload_path_10072198, 0x492, 0) && format) return 1;
        if (consume_ogl_error_100143b3(ogl_upload_path_100721e0, 0x496, 1) || width == height) return 0;
        if (width < height) {
            width = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) * 2u);
            *columns = *columns * 2u;
        } else {
            height = static_cast<std::int32_t>(static_cast<std::uint32_t>(height) * 2u);
            *rows = *rows * 2u;
        }
    }
}

// rend_ogl.dll 10035180, 348 bytes.
std::int32_t __fastcall probe_ogl_texture_mip_10035180(void* object, void*, GLint internal, GLenum external) {
    auto width = ogl_frame_field<std::int32_t>(object, 0x64);
    std::int32_t level = 0;
    GLint format = 0;
    auto height = ogl_frame_field<std::int32_t>(object, 0x68);
    auto square = width < height ? height : width;
    const auto image = &glTexImage2D;
    for (;;) {
        image(0x8064, 0, internal, width, height, 0, external, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
        if (!consume_ogl_error_100143b3(ogl_upload_path_10072228, 0x4C8, 0) && format) return level;
        image(0x8064, 0, internal, square, square, 0, external, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
        if (!consume_ogl_error_100143b3(ogl_upload_path_10072270, 0x4D4, 0) && format) return level;
        level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) + 1u);
        if (width > 1) width >>= 1;
        if (height > 1) height >>= 1;
        square >>= 1;
        if (consume_ogl_error_100143b3(ogl_upload_path_100722b8, 0x4E1, 1) || level >= ogl_frame_field<std::int32_t>(object, 0x78)) return -1;
    }
}
}
