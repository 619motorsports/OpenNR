#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 100352E0, 816 bytes. Converted surfaces retain the original captured pixel pointer.
std::uint32_t __fastcall upload_ogl_texture_level_100352e0(void*, void*, GLint level, std::int32_t mip, std::uint32_t columns, std::int32_t rows, GLint internal, void* source) {
    const auto images = ogl_frame_field<std::uintptr_t>(source, 0x30);
    auto image = *reinterpret_cast<PixelSurface* volatile*>(images + static_cast<std::uint32_t>(mip) * 4u);
    const auto original_format = ogl_frame_field<std::uint32_t>(image, 0);
    void* pixels = ogl_frame_field<void*>(image, 0x10);
    bool converted = false;
    if (original_format == 10 && (internal == GL_RGBA || internal == GL_RGB)) {
        image = convert_ogl_upload_surface_10001420(image, nullptr, internal == GL_RGBA ? 4u : 3u);
        if (!image) return 0;
        converted = true;
    } else if (original_format == 11 && internal == GL_RGBA) {
        image = convert_ogl_upload_surface_10001420(image, nullptr, 5);
        if (!image) return 0;
        converted = true;
    }
    GLenum external = 0;
    std::uint32_t components = 0;
    GLenum type = GL_UNSIGNED_BYTE;
    bool allocated_pixels = true;
    bool expand = static_cast<std::int32_t>(columns) > 1 || rows > 1;
    if (internal > 0x83F2) {
        if (internal != 0x86DC && internal != 0x86F6 && internal != 0x8779) return 0;
        allocated_pixels = false;
        external = internal;
        type = GL_BYTE;
    } else if (internal >= 0x83F1) {
        components = ogl_frame_field<std::uint32_t>(image, 0x14);
        allocated_pixels = false;
    } else {
        if (internal == GL_RGB || internal == GL_RGBA) {
            components = internal == GL_RGB ? 3u : 4u;
            external = internal;
            if (ogl_frame_field<std::uint32_t>(image, 0) == 7 && !expand && ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x67)) {
                external = 0x80E1;
                allocated_pixels = false;
            }
        } else if (internal == GL_LUMINANCE) {
            components = 1;
            external = GL_LUMINANCE;
            allocated_pixels = expand;
        } else return 0;
        if (allocated_pixels) {
            const auto width = ogl_frame_field<std::uint32_t>(image, 4);
            const auto height = ogl_frame_field<std::uint32_t>(image, 8);
            const auto stride = width * components * columns;
            void* allocation;
            const auto allocated = ogl_mem_allocate_10057d0e(&allocation, height * stride * static_cast<std::uint32_t>(rows));
            pixels = allocated ? allocation : nullptr;
            if (!pixels) return 0;
            if (external == GL_RGB) tile_ogl_upload_rgb_10035900(image, pixels, columns, rows, stride);
            else if (external == GL_RGBA) tile_ogl_upload_rgba_10035610(image, pixels, columns, rows, stride);
            else if (external == GL_LUMINANCE) tile_ogl_upload_alpha_10035bf0(image, pixels, columns, rows, stride);
            else return 0;
        }
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    const auto height = ogl_frame_field<std::uint32_t>(image, 8);
    const auto width = ogl_frame_field<std::uint32_t>(image, 4);
    const auto output_height = static_cast<GLsizei>(height * static_cast<std::uint32_t>(rows));
    const auto output_width = static_cast<GLsizei>(width * columns);
    if (internal >= 0x83F1 && internal <= 0x83F2) {
        using CompressedImage = void (__stdcall*)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void*);
        const auto compressed = ogl_frame_field<CompressedImage>(ogl_capabilities_10075d60, 4);
        compressed(GL_TEXTURE_2D, level, internal, output_width, output_height, 0, components, pixels);
    } else glTexImage2D(GL_TEXTURE_2D, level, internal, output_width, output_height, 0, external, type, pixels);
    if (converted) release_surface(image);
    if (allocated_pixels && pixels) ogl_mem_free_10057d08(pixels);
    return consume_ogl_error_100143b3(ogl_upload_path_10072300, 0x5D5, 1) ? 0u : 1u;
}
}
