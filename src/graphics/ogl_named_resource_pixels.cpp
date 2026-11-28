#include "ogl_named_resource_pixels.h"

namespace nr::graphics {

char ogl_named_resource_upload_path_10072068[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";


// rend_ogl.dll 1002F1D0, 418 bytes. The allocation output reuses the incoming width word.
std::uint32_t __fastcall upload_ogl_named_pixels_1002f1d0(void*, void*, void* description,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::uint32_t rows, GLenum, GLint internal, std::uint32_t border) {
    const auto format = *reinterpret_cast<volatile GLint*>(&internal);
    std::uint32_t components;
    GLenum external;
    if (format == GL_ALPHA) { components = 1; external = GL_ALPHA; }
    else if (format == GL_RGB) { components = 3; external = GL_RGB; }
    else if (format == GL_RGBA) { components = 4; external = GL_RGBA; }
    else return 0;
    const auto saved_columns = *reinterpret_cast<volatile std::uint32_t*>(&columns);
    const auto saved_rows = *reinterpret_cast<volatile std::uint32_t*>(&rows);
    const auto bytes = components * saved_columns * saved_rows;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&columns), bytes);
    if (allocated == 0) return 0;
    auto* pixels = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&columns));
    rows = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pixels));
    if (pixels == nullptr) return 0;
    auto* source = static_cast<PixelSurface*>(*reinterpret_cast<void* volatile*>(&description));
    if (source != nullptr) {
        const auto padded = *reinterpret_cast<volatile std::uint32_t*>(&border);
        const auto crop_height = *reinterpret_cast<volatile std::int32_t*>(&height);
        const auto crop_width = *reinterpret_cast<volatile std::int32_t*>(&width);
        const auto source_y = *reinterpret_cast<volatile std::int32_t*>(&y);
        const auto source_x = *reinterpret_cast<volatile std::int32_t*>(&x);
        if (external == GL_ALPHA) convert_ogl_named_alpha_1002fae0(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else if (external == GL_RGB) convert_ogl_named_rgb_1002f720(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else if (external == GL_RGBA) convert_ogl_named_rgba_1002f380(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else return 0;
    } else fill_ogl_named_pixels(reinterpret_cast<std::uintptr_t>(pixels), bytes, 0x7f7f7f7fu);
    const auto store = &glPixelStorei;
    store(GL_UNPACK_ALIGNMENT, 1);
    store(GL_PACK_ALIGNMENT, 1);
    auto* uploaded = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&rows));
    const auto upload_internal = *reinterpret_cast<volatile GLint*>(&internal);
    glTexImage2D(GL_TEXTURE_2D, 0, upload_internal, static_cast<GLsizei>(saved_columns), static_cast<GLsizei>(saved_rows), 0, external, GL_UNSIGNED_BYTE, uploaded);
    ogl_mem_free_10057d08(uploaded);
    return consume_ogl_error_100143b3(ogl_named_resource_upload_path_10072068, 0x311, 1) ? 0u : 1u;
}

}
