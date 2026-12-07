#include "../platform/msvc_alias.h"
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

// === src/graphics/ogl_texture_unit_reset.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10012950, 220 bytes. The capability fields stay views of the actual unresolved object.
void __cdecl reset_ogl_texture_bindings_10012950() {
    if (wglGetCurrentContext()) {
        auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        if (units > 1) {
            auto unit = units - 1;
            do {
                if (units > 1) {
                    const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                    if (active) {
                        const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                        ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x0C) = unit;
                        active(base + static_cast<std::uint32_t>(unit));
                        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                    }
                    if (units > 1) {
                        const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
                        if (client) {
                            const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                            client(base + static_cast<std::uint32_t>(unit));
                        }
                    }
                }
                glDisable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, 0);
                glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                --unit;
                if (unit < 0) break;
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
            } while (true);
        } else {
            glDisable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, 0);
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        }
    }
    consume_ogl_error_100143b3(ogl_texture_reset_path_10070d70, 0x2EC, 1);
}

}

// === src/graphics/ogl_texture_upload_probe.cpp ===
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

// === src/graphics/ogl_texture_upload_level.cpp ===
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

// === src/graphics/ogl_texture_upload_accounting.cpp ===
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

// === src/graphics/ogl_texture_evict.cpp ===
namespace nr::graphics {
namespace {
struct MipTransferFrame {
    volatile std::uint32_t internal;
    volatile std::uint32_t external;
    GLuint old_name;
    void* volatile allocation;
    volatile std::uint32_t components;
    std::uint32_t pixels[32];
    GLint widths[32];
    GLint heights[32];
    std::uint32_t bytes[32];
};
NR_ASSERT_LAYOUT_32((sizeof(MipTransferFrame) == 0x214), "");
NR_ASSERT_LAYOUT_32((offsetof(MipTransferFrame, pixels) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(MipTransferFrame, widths) == 0x94), "");
NR_ASSERT_LAYOUT_32((offsetof(MipTransferFrame, heights) == 0x114), "");
NR_ASSERT_LAYOUT_32((offsetof(MipTransferFrame, bytes) == 0x194), "");
}

// rend_ogl.dll 10036130, 792 bytes.
std::uint32_t __fastcall evict_ogl_texture_mip_10036130(void* texture) {
    MipTransferFrame frame;
    auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    auto name = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
    glBindTexture(GL_TEXTURE_2D, name);
    auto pixel_store = &glPixelStorei;
    pixel_store(GL_PACK_ALIGNMENT, 1);
    pixel_store(GL_UNPACK_ALIGNMENT, 1);
    if (choose_ogl_texture_format_10034ef0(texture, nullptr, &frame.internal, &frame.external, &frame.components) != 1) return 0;
    std::int32_t level = 1;
    auto count = ogl_frame_field<std::int32_t>(texture, 0x78);
    if (level < count) {
        do {
            const auto offset = static_cast<std::uint32_t>(level) * 4u;
            auto *width = reinterpret_cast<GLint *>(reinterpret_cast<std::uintptr_t>(&frame) + 0x94u + offset);
            auto *height = reinterpret_cast<GLint *>(reinterpret_cast<std::uintptr_t>(&frame) + 0x114u + offset);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, level, GL_TEXTURE_WIDTH, width);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, level, GL_TEXTURE_HEIGHT, height);
            const auto captured_width = *reinterpret_cast<volatile GLint *>(width);
            if (!captured_width && !*reinterpret_cast<volatile GLint *>(height) && level == 1)
                return 0;
            const auto internal = static_cast<std::int32_t>(frame.internal);
            std::uint32_t bytes;
            if (internal >= 0x83F1 && internal <= 0x83F2) {
                index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
                name = *reinterpret_cast<volatile GLuint *>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
                bytes = static_cast<std::uint32_t>(size_ogl_texture_level_10035cf0(name, level));
            } else {
                bytes = static_cast<std::uint32_t>(*reinterpret_cast<volatile GLint *>(height));
                bytes *= static_cast<std::uint32_t>(captured_width);
                bytes *= frame.components;
            }
            ogl_frame_field<std::uint32_t>(&frame, 0x194u + offset) = bytes;
            const auto allocated = ogl_mem_allocate_10057d0e(const_cast<void **>(&frame.allocation), bytes);
            const auto allocation = frame.allocation;
            auto pixels = allocated != 0 ? allocation : nullptr;
            ogl_frame_field<void *>(&frame, 0x14u + offset) = pixels;
            if (!pixels) {
                level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) - 1u);
                while (level > 0) {
                    pixels = ogl_frame_field<void *>(&frame, 0x14u + static_cast<std::uint32_t>(level) * 4u);
                    if (pixels)
                        ogl_mem_free_10057d08(pixels);
                    level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) - 1u);
                }
                return 0;
            }
            if (internal >= 0x83F1 && internal <= 0x83F2) {
                using ReadCompressed = void(__stdcall *)(GLenum, GLint, void *);
                const auto read = ogl_frame_field<ReadCompressed>(ogl_capabilities_10075d60, 8);
                read(GL_TEXTURE_2D, level, pixels);
            } else
                glGetTexImage(GL_TEXTURE_2D, level, frame.external, GL_UNSIGNED_BYTE, pixels);
            count = ogl_frame_field<std::int32_t>(texture, 0x78);
            level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) + 1u);
        } while (level < count);
        pixel_store = &glPixelStorei;
    }
    index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    frame.old_name = *reinterpret_cast<volatile GLuint *>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
    if (frame.old_name) glDeleteTextures(1, &frame.old_name);
    index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    const auto managed = ogl_frame_field<std::uint8_t>(texture, 0x88);
    ogl_frame_field<std::uint32_t>(texture, 0x8C) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u) = 0;
    create_ogl_texture_name_10034d90(texture, nullptr, managed);
    index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    name = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
    glBindTexture(GL_TEXTURE_2D, name);
    pixel_store(GL_PACK_ALIGNMENT, 1);
    pixel_store(GL_UNPACK_ALIGNMENT, 1);
    count = static_cast<std::int32_t>(ogl_frame_field<std::uint32_t>(texture, 0x78) - 1u);
    level = 0;
    if (count > 0) {
        const auto upload = &glTexImage2D;
        do {
            const auto internal = static_cast<std::int32_t>(frame.internal);
            const auto offset = static_cast<std::uint32_t>(level) * 4u;
            auto pixels = ogl_frame_field<void*>(&frame, 0x18u + offset);
            if (internal >= 0x83F1 && internal <= 0x83F2) {
                const auto bytes = ogl_frame_field<std::uint32_t>(&frame, 0x198u + offset);
                const auto height = ogl_frame_field<GLint>(&frame, 0x118u + offset);
                const auto width = ogl_frame_field<GLint>(&frame, 0x98u + offset);
                using UploadCompressed = void (__stdcall*)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void*);
                const auto compressed = ogl_frame_field<UploadCompressed>(ogl_capabilities_10075d60, 4);
                compressed(GL_TEXTURE_2D, level, internal, width, height, 0, bytes, pixels);
            } else {
                const auto external = frame.external;
                const auto height = ogl_frame_field<GLint>(&frame, 0x118u + offset);
                const auto width = ogl_frame_field<GLint>(&frame, 0x98u + offset);
                upload(GL_TEXTURE_2D, level, internal, width, height, 0, external, GL_UNSIGNED_BYTE, pixels);
            }
            count = static_cast<std::int32_t>(ogl_frame_field<std::uint32_t>(texture, 0x78) - 1u);
            level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) + 1u);
        } while (level < count);
    }
    level = static_cast<std::int32_t>(ogl_frame_field<std::uint32_t>(texture, 0x78) - 1u);
    while (level > 0) {
        auto pixels = ogl_frame_field<void*>(&frame, 0x14u + static_cast<std::uint32_t>(level) * 4u);
        if (pixels) ogl_mem_free_10057d08(pixels);
        level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) - 1u);
    }
    const auto levels = ogl_frame_field<std::uint32_t>(texture, 0x78);
    const auto accounting = ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0);
    const auto total = ogl_frame_field<std::uint32_t>(texture, 0x80);
    index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    ogl_frame_field<std::uint32_t>(texture, 0x78) = levels - 1u;
    const auto base_bytes = ogl_frame_field<std::uint32_t>(texture, 0x7C);
    name = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
    ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) = accounting - base_bytes;
    ogl_frame_field<std::uint32_t>(texture, 0x80) = total - base_bytes;
    const auto new_bytes = size_ogl_texture_level_10035cf0(name, 0);
    ogl_frame_field<std::int32_t>(texture, 0x7C) = new_bytes;
    const auto priority = ogl_frame_field<std::uint32_t>(texture, 0xB8);
    ogl_frame_field<std::uint32_t>(texture, 0xB8) = priority + 1u;
    return consume_ogl_error_100143b3(ogl_texture_eviction_path_10072348, 0x837, 1) ? 0u : 1u;
}
}

// === src/graphics/ogl_texture_refresh.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10034B90, 400 bytes.
std::uint32_t __fastcall refresh_ogl_texture_10034b90(void* texture) {
    void* volatile allocation;
    const auto allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocation), 0x42);
    if (!allocated) return 0;
    auto image = allocation;
    if (!image) return 0;
    ogl_frame_field<std::uint32_t>(image, 8) = 0;
    ogl_frame_field<std::uint32_t>(image, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(image, 4) = 1;
    ogl_frame_field<std::uint32_t>(image, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x14) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x18) = 0;
    ogl_frame_field<std::uint16_t>(image, 0x24) = 1;
    ogl_frame_field<std::uint16_t>(image, 0x26) = 1;
    ogl_frame_field<std::uint32_t>(image, 0x28) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x30) = 0;
    ogl_frame_field<std::uint8_t>(image, 0x34) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x35) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x3D) = 0;
    ogl_frame_field<std::uint8_t>(image, 0x41) = 0;
    ogl_frame_field<const void*>(image, 0) = ogl_image_table_10065830;
    filePushDir();
    const auto home = fileGetHomeDir();
    if (fileChDir(home)) {
        const auto directory = ogl_frame_field<const char*>(texture, 0x58);
        if (fileChDir(directory)) {
            char path[256];
            const auto source = ogl_frame_field<const char*>(texture, 0x54);
            copy_ogl_image_text(path, source);
            auto separator = find_ogl_image_last_10059e80(path, '|');
            if (separator) *reinterpret_cast<volatile char*>(separator) = 0;
            PapyFile* file;
            if (libfileOpenRead(&file, path) == 1) {
                const auto position = ogl_frame_field<std::int32_t>(texture, 0x5C);
                if (position > 0) fileSeekFromStart(file, position);
                const auto name = ogl_frame_field<const char*>(texture, 0x54);
                if (load_ogl_image_100114e0(image, nullptr, name, file, 1, 0, 1) == 1 &&
                    update_ogl_texture_100347e0(texture, nullptr, image, 0) == 1) {
                    const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
                    ogl_frame_field<std::uint32_t>(image, 4) = remaining;
                    if (static_cast<std::int32_t>(remaining) <= 0) {
                        const auto table = ogl_frame_field<std::uintptr_t>(image, 0);
                        const auto destroy = *reinterpret_cast<void* (__thiscall* volatile*)(void*, std::uint32_t)>(table);
                        destroy(image, 1);
                    }
                    fileClose(file);
                    const auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
                    if (!ogl_frame_field<std::uint8_t>(renderer, 0x4F)) process_ogl_textures_10035f80();
                    filePopDir();
                    return 1;
                }
                fileClose(file);
            }
        }
    }
    filePopDir();
    const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
    ogl_frame_field<std::uint32_t>(image, 4) = remaining;
    if (static_cast<std::int32_t>(remaining) <= 0) {
        const auto table = ogl_frame_field<std::uintptr_t>(image, 0);
        const auto destroy = *reinterpret_cast<void* (__thiscall* volatile*)(void*, std::uint32_t)>(table);
        destroy(image, 1);
    }
    return 0;
}
}

#pragma optimize("", off)
namespace nr::graphics {

// rend_ogl.dll 10042CD0..10042CFD, 46 bytes, RET4.
__declspec(noinline) void* __fastcall begin_ogl_texture_cache_10042cd0(
    void* cache, void*, void*) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* node = ogl_frame_field<void*>(cache, 0xC);
    if (node) {
        auto* left = ogl_frame_field<void*>(node, 8);
        while (left) {
            node = left;
            left = ogl_frame_field<void*>(node, 8);
        }
    } else {
        node = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    }
    auto* output = homes[0];
    *reinterpret_cast<void* volatile*>(output) = node;
    return output;
}

// rend_ogl.dll 10034D20..10034D89, 106 bytes. The GL callback can change the index.
__declspec(noinline) void __fastcall discard_ogl_texture_storage_10034d20(void* texture) {
    const auto total = ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0);
    const auto bytes = ogl_frame_field<std::uint32_t>(texture, 0x80);
    auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) = total - bytes;
    if (index != 0xFFFFFFFFu) {
        GLuint name = *reinterpret_cast<volatile GLuint*>(
            reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
        glDeleteTextures(1, &name);
        index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
        *reinterpret_cast<volatile GLuint*>(
            reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u) = 0;
    }
    ogl_frame_field<std::uint32_t>(texture, 0x8C) = 0xFFFFFFFFu;
    ogl_frame_field<std::uint32_t>(texture, 0x78) = 0;
    ogl_frame_field<std::uint32_t>(texture, 0x80) = 0;
}

// rend_ogl.dll 10036800..100368DE, 223 bytes.
__declspec(noinline) void __fastcall clear_ogl_resource_texture_marks_10036800(void* resource) {
    using Mark = void (__thiscall*)(void*);
    auto* wrapper = ogl_frame_field<void*>(resource, 0x28);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x2C);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x34);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    auto* node = ogl_frame_field<void*>(resource, 0x2BF6A);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2BF66u);
    while (node != end) {
        auto* receiver = ogl_frame_field<void*>(node, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x44);
        mark(receiver);
        node = ogl_frame_field<void*>(node, 4);
    }
    auto* root = ogl_cup_texture_cache_1016fa08.end.left;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_cup_texture_cache_1016fa08, nullptr, &node);
    end = &ogl_cup_texture_cache_1016fa08.end;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0)
            ogl_frame_field<std::uint8_t>(texture, 0x86) = 0;
        node = next_ogl_named_node_1002ddc0(node);
    }
}

// rend_ogl.dll 100368E0..100369C7, 232 bytes. Read the signed gate after callbacks.
__declspec(noinline) void __fastcall restore_ogl_resource_texture_marks_100368e0(void* resource) {
    using Mark = void (__thiscall*)(void*);
    auto* wrapper = ogl_frame_field<void*>(resource, 0x28);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x2C);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x34);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    auto* node = ogl_frame_field<void*>(resource, 0x2BF6A);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2BF66u);
    while (node != end) {
        auto* receiver = ogl_frame_field<void*>(node, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x48);
        mark(receiver);
        node = ogl_frame_field<void*>(node, 4);
    }
    if (ogl_frame_field<std::int32_t>(ogl_configuration_10079ed0, 0x38) <= 0) return;
    auto* root = ogl_cup_texture_cache_1016fa08.end.left;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_cup_texture_cache_1016fa08, nullptr, &node);
    end = &ogl_cup_texture_cache_1016fa08.end;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0)
            ogl_frame_field<std::uint8_t>(texture, 0x86) = 1;
        node = next_ogl_named_node_1002ddc0(node);
    }
}

// rend_ogl.dll 10036690..100367FA, 363 bytes; table100659F8 slotFC, RET8.
__declspec(noinline) std::uint32_t __fastcall reconcile_ogl_resource_textures_10036690(
    void* renderer, void*, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* resource = homes[0];
    if (!resource) {
        if (ogl_frame_field<std::uint8_t>(renderer, 0x51) == 0)
            ogl_frame_field<std::uint8_t>(renderer, 0x51) = 1;
        return 1;
    }
    const auto force = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if (force == 0 && ogl_frame_field<std::uint8_t>(renderer, 0x51) == 0) return 1;
    auto* first_home = const_cast<void**>(homes);
    auto* second_home = const_cast<void**>(homes + 1);
    auto* output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, first_home);
    auto* node = *reinterpret_cast<void* volatile*>(output);
    output = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    while (node != *reinterpret_cast<void* volatile*>(output)) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        ogl_frame_field<std::uint8_t>(texture, 0x86) = 1;
        node = next_ogl_named_node_1002ddc0(node);
        output = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    }
    clear_ogl_resource_texture_marks_10036800(resource);
    restore_ogl_resource_texture_marks_100368e0(resource);
    output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    node = *reinterpret_cast<void* volatile*>(output);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&ogl_texture_cache_1016f9f4) + 4u);
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0 &&
            ogl_frame_field<std::uint8_t>(texture, 0x86) == 0 &&
            ogl_frame_field<std::int32_t>(texture, 0x78) > 0)
            discard_ogl_texture_storage_10034d20(texture);
        node = next_ogl_named_node_1002ddc0(node);
    }
    output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    node = *reinterpret_cast<void* volatile*>(output);
    std::uint32_t result = 1;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if ((ogl_frame_field<std::uint8_t>(texture, 0x87) != 0 ||
             ogl_frame_field<std::uint8_t>(texture, 0x86) != 0) &&
            ogl_frame_field<std::int32_t>(texture, 0x78) <= 0 &&
            refresh_ogl_texture_10034b90(texture) == 0)
            result = 0;
        node = next_ogl_named_node_1002ddc0(node);
    }
    ogl_frame_field<std::uint8_t>(renderer, 0x51) = 0;
    return result;
}

}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_texture_dimensions.cpp ===
#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
volatile std::uint32_t& word(void* renderer, std::uint32_t offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(renderer) + offset);
}
}

// rend_ogl.dll 100152DC..1001541E. Clamp the original public words before scanning.
std::uint32_t __fastcall set_ogl_texture_dimensions_100152dc(void* renderer, void*, volatile std::uint32_t width, volatile std::uint32_t height) {
    if (width > 0x400u) width = 0x400;
    if (height > 0x400u) height = 0x400;
    if (width < 0x40u) width = 0x40;
    if (height < 0x40u) height = 0x40;

    std::int32_t bit = 31;
    while (bit >= 0 && (width & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    word(renderer, 0x6da) = bit < 0 ? 0x80u : 1u << (static_cast<std::uint32_t>(bit) & 31u);

    bit = 31;
    while (bit >= 0 && (height & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    word(renderer, 0x6de) = bit < 0 ? 0x80u : 1u << (static_cast<std::uint32_t>(bit) & 31u);

    auto selected = word(renderer, 0x6e2);
    auto bound = word(renderer, 0x6da);
    if (selected > bound) word(renderer, 0x6e2) = word(renderer, 0x6da);
    selected = word(renderer, 0x6e2);
    bound = word(renderer, 0x6de);
    if (selected > bound) word(renderer, 0x6e2) = word(renderer, 0x6de);
    return reinterpret_cast<std::uintptr_t>(renderer);
}

// rend_ogl.dll 1001541F..100154B8. Zero takes the native 64 fallback and EAX=1.
std::uint32_t __fastcall set_ogl_texture_quantum_1001541f(void* renderer, void*, volatile std::uint32_t requested) {
    auto current = requested;
    auto bound = word(renderer, 0x6da);
    if (current > bound) requested = word(renderer, 0x6da);
    current = requested;
    bound = word(renderer, 0x6de);
    if (current > bound) requested = word(renderer, 0x6de);

    std::int32_t bit = 31;
    while (bit >= 0 && (requested & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    if (bit < 0) {
        word(renderer, 0x6e2) = 0x40;
        return 1;
    }
    word(renderer, 0x6e2) = 1u << (static_cast<std::uint32_t>(bit) & 31u);
    return reinterpret_cast<std::uintptr_t>(renderer);
}
}
#pragma runtime_checks("", restore)

// === src/graphics/ogl_texture_budget_data.cpp ===
namespace nr::graphics {
const std::uint64_t ogl_budget_zero_10065720 = 0;
const std::uint64_t ogl_budget_one_10065728 = 0x3ff0000000000000;
const std::uint64_t ogl_budget_default_10066160 = 0xbff0000000000000;
alignas(8) volatile std::uint32_t ogl_budget_scale_10071008[2] = {0, 0xbff00000};
}

// === src/graphics/ogl_texture_construct.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10036CD0, 189 bytes.
void* __fastcall initialize_ogl_texture_object_10036cd0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<void**>(object, 8) = ogl_pool_table_1006597c;
    for (std::size_t offset = 0x0C; offset <= 0x24; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 2;
    ogl_frame_field<void**>(object, 0x2C) = ogl_pool_table_10065ef4;
    ogl_frame_field<void**>(object, 0x34) = ogl_white_table_10065ecc;
    for (std::size_t offset = 0x38; offset <= 0x60; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    for (std::size_t offset = 0x78; offset <= 0x80; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x84) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x86) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x87) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x88) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x89) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x8C) = 0xFFFFFFFFu;
    ogl_frame_field<std::uint32_t>(object, 0xB8) = 0;
    ogl_frame_field<std::uint8_t>(object, 0xBC) = 0;
    ogl_frame_field<void**>(object, 0) = ogl_white_table_10065e88;
    ogl_frame_field<void**>(object, 8) = ogl_white_table_10065e7c;
    ogl_frame_field<void**>(object, 0x2C) = ogl_white_table_10065e78;
    ogl_frame_field<void**>(object, 0x34) = ogl_white_table_10065e50;
    return object;
}
}

// === src/graphics/ogl_texture_alpha.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10001650, 418 bytes.
void __fastcall scan_ogl_texture_alpha_10001650(void* image, void*, volatile std::uint8_t* alpha, volatile std::uint8_t* binary) {
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    bool partial = false;
    *alpha = 0;
    *binary = 0;
    if (format == 7 || format == 4 || format == 5) {
        std::int32_t row = 0;
        if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
        const auto width = ogl_frame_field<std::int32_t>(image, 4);
        do {
            if (width > 0) {
                const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
                const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
                auto pixel = pixels + stride * static_cast<std::uint32_t>(row);
                if (format == 7) pixel += 3;
                auto remaining = static_cast<std::uint32_t>(width);
                do {
                    std::uint8_t value;
                    if (format == 7) value = *reinterpret_cast<volatile std::uint8_t*>(pixel);
                    else if (format == 4) value = (*reinterpret_cast<volatile std::uint16_t*>(pixel) & 0x8000u) ? 255 : 0;
                    else {
                        const auto high = *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) & 0xF0u;
                        value = static_cast<std::uint8_t>(high | (high >> 4));
                    }
                    if (value != 255) {
                        *alpha = 1;
                        if (value) partial = true;
                    }
                    pixel += format == 7 ? 4u : 2u;
                } while (--remaining);
            }
            ++row;
        } while (row < ogl_frame_field<std::int32_t>(image, 8));
        if (*alpha && !partial) *binary = 1;
    } else if (format == 11) {
        *binary = 0;
        *alpha = 1;
    } else if (format == 10) {
        *binary = 0;
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        std::uint32_t row = 0;
        *alpha = 0;
        auto pixel = ogl_frame_field<std::uintptr_t>(image, 0x10);
        if (height < 1) return;
        const auto width = ogl_frame_field<std::int32_t>(image, 4);
        do {
            std::uint32_t column = 0;
            if (width > 0) {
                do {
                    const auto first = *reinterpret_cast<volatile std::uint16_t*>(pixel);
                    const auto second = *reinterpret_cast<volatile std::uint16_t*>(pixel + 2u);
                    if (first <= second) {
                        *alpha = 1;
                        *binary = 1;
                        return;
                    }
                    column += 4u;
                    pixel += 8u;
                } while (static_cast<std::int32_t>(column) < width);
            }
            row += 4u;
        } while (static_cast<std::int32_t>(row) < height);
    }
}
}

// === src/graphics/ogl_texture_populate.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10034610, 428 bytes.
std::uint32_t __fastcall populate_ogl_texture_10034610(void* object, void*, void* source, std::uint32_t flags) {
    const auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
    const auto table = ogl_frame_field<void*>(renderer, 0);
    using Ready = std::uint8_t (__thiscall*)(void*);
    const auto ready = ogl_frame_field<Ready>(table, 0x104);
    if (!ready(renderer)) flags = (flags & 0xFFFFFF00u) | 1u;
    void* allocation = source;
    for (std::uint32_t index = 0; index != 3; ++index) {
        const std::uint32_t input_offset = index ? 0x0Cu + index * 4u : 8u;
        auto input = ogl_frame_field<std::uintptr_t>(source, input_offset);
        if (index && !input) continue;
        std::uint32_t remaining = 0xFFFFFFFFu;
        while (remaining) {
            const auto byte = *reinterpret_cast<volatile std::uint8_t*>(input++);
            --remaining;
            if (!byte) break;
        }
        const auto allocated = ogl_mem_allocate_10057d0e(&allocation, ~remaining);
        const auto output = allocated ? reinterpret_cast<std::uintptr_t>(allocation) : 0u;
        ogl_frame_field<std::uintptr_t>(object, 0x50u + index * 4u) = output;
        if (!output) return 0;
        input = ogl_frame_field<std::uintptr_t>(source, input_offset);
        const auto displacement = output - input;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(displacement + input) = byte;
            ++input;
        } while (byte);
    }
    const auto metadata = ogl_frame_field<std::uint32_t>(source, 0x0C);
    const auto link = ogl_frame_field<void*>(source, 0x30);
    ogl_frame_field<std::uint32_t>(object, 0x5C) = metadata;
    const auto image = ogl_frame_field<void*>(link, 0);
    auto alpha = reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(object) + 0x84u);
    auto binary = alpha + 1;
    *alpha = 0;
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    *binary = 0;
    ogl_frame_field<std::uint32_t>(object, 0x70) = format;
    switch (format) {
    case 3: case 6: case 8: case 12: case 13: case 14: case 15: case 16: case 17:
        *alpha = 0;
        *binary = 0;
        break;
    case 4:
        *alpha = 1;
        *binary = 1;
        break;
    case 5: case 11:
        *alpha = 1;
        *binary = 0;
        break;
    default:
        scan_ogl_texture_alpha_10001650(image, nullptr, alpha, binary);
    }
    const auto binary_source = ogl_frame_field<std::uint32_t>(source, 0x2C);
    const auto previous_dirty = ogl_frame_field<std::uint8_t>(object, 0x86);
    const auto requested = static_cast<std::uint8_t>(flags);
    *binary = binary_source != 0;
    const auto pinned = ogl_frame_field<std::uint8_t>(object, 0x87) | requested;
    ogl_frame_field<std::uint8_t>(object, 0x86) = previous_dirty | requested;
    ogl_frame_field<std::uint8_t>(object, 0x87) = pinned;
    if (!pinned) {
        const auto current_renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
        ogl_frame_field<std::uint8_t>(current_renderer, 0x51) = 1;
    }
    ogl_frame_field<std::uint32_t>(object, 0x78) = 0;
    if (requested && ogl_frame_field<std::int32_t>(source, 0x28) > 0)
        return update_ogl_texture_100347e0(object, nullptr, source, flags);
    return 1;
}
}

// === src/graphics/ogl_texture_upload_format.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10034EF0, 367 bytes.
std::uint32_t __fastcall choose_ogl_texture_format_10034ef0(void* object, void*, volatile std::uint32_t* internal, volatile std::uint32_t* external, volatile std::uint32_t* components) {
    *internal = 0;
    *external = 0;
    const bool large = ogl_frame_field<std::int32_t>(object, 0x64) >= 4 && ogl_frame_field<std::int32_t>(object, 0x68) >= 4;
    switch (ogl_frame_field<std::uint32_t>(object, 0x70)) {
    case 3: case 6:
        *external = GL_RGB;
        goto alpha_format;
    case 10:
        if (ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x69) && large) {
            *internal = 0x83F1;
            *external = GL_RGBA;
        } else if (ogl_frame_field<std::uint8_t>(object, 0x84)) {
            ogl_frame_field<std::uint32_t>(object, 0x70) = 4;
            *internal = GL_RGBA;
            *external = GL_RGBA;
        } else {
            ogl_frame_field<std::uint32_t>(object, 0x70) = 3;
            *external = GL_RGB;
            *internal = GL_RGB;
        }
        break;
    case 11:
        if (ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x6A) && large) {
            *internal = 0x83F2;
            *external = GL_RGBA;
            break;
        }
        ogl_frame_field<std::uint32_t>(object, 0x70) = 5;
        [[fallthrough]];
    case 4: case 5: case 7:
        *external = GL_RGBA;
    alpha_format:
        *internal = GL_RGB + (ogl_frame_field<std::uint8_t>(object, 0x84) != 0);
        break;
    case 8:
        *internal = GL_LUMINANCE;
        *external = GL_LUMINANCE;
        if (components) *components = 1;
        return 1;
    case 15:
        *external = 0x86F6;
        *internal = 0x86F6;
        break;
    case 16:
        *external = 0x86DC;
        *internal = 0x86DC;
        break;
    case 17:
        *internal = 0x8779;
        *external = 0x8779;
        if (components) *components = 2;
        return 1;
    default:
        if (components) *components = 0;
        return 0;
    }
    if (components) *components = 4;
    return 1;
}
}

// === src/graphics/ogl_texture_convert_tiles.cpp ===
namespace nr::graphics {
namespace {
inline void read_tile_color(PixelSurface* image, std::uint32_t format, std::uint8_t* color, std::uint32_t x, std::uint32_t y, std::uint32_t rgb_offset) {
    if (format == 5) {
        read_ogl_upload_argb4444_10003b00(image, nullptr, color, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
        return;
    }
    std::uint8_t blue = 0, green = 0, red = 0, alpha = 255;
    if (format >= 3 && format <= 9) {
        const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
        const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
        const auto row = pixels + stride * y;
        if (format == 3 || format == 4) {
            const auto pixel = *reinterpret_cast<volatile std::uint16_t*>(row + x * 2u);
            const auto b = static_cast<std::uint8_t>(pixel << 3);
            blue = b | (b >> 5);
            if (format == 3) {
                const auto g = static_cast<std::uint8_t>((pixel >> 3) & 0xFCu);
                const auto r = static_cast<std::uint8_t>((pixel >> 8) & 0xF8u);
                green = g | (g >> 6);
                red = r | (r >> 5);
            } else {
                const auto g = static_cast<std::uint8_t>((pixel >> 2) & 0xF8u);
                const auto r = static_cast<std::uint8_t>((pixel >> 7) & 0xF8u);
                green = g | (g >> 5);
                red = r | (r >> 5);
                alpha = (pixel & 0x8000u) ? 255 : 0;
            }
        } else if (format == 6) {
            red = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset);
            green = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset + 1u);
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset + 2u);
            auto output = static_cast<volatile std::uint8_t*>(color);
            output[0] = blue;
            output[1] = green;
            output[2] = red;
            output[3] = 255;
            return;
        } else if (format == 7) {
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u);
            green = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 1u);
            red = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 2u);
            alpha = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 3u);
        } else if (format == 8) {
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + x);
            green = red = blue;
        } else {
            alpha = *reinterpret_cast<volatile std::uint8_t*>(row + x);
            blue = green = red = 255;
        }
    }
    construct_ogl_upload_color_100039d0(color, nullptr, red, green, blue, alpha);
}
}

// rend_ogl.dll 10035610, 706 bytes. The format reload occurs for every pixel.
void __stdcall tile_ogl_upload_rgba_10035610(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        std::uint32_t x = 0, rgb_offset = 0;
        auto width = ogl_frame_field<std::int32_t>(image, 4);
        if (width > 0) {
            do {
                std::uint8_t color[4];
                const auto format = ogl_frame_field<std::uint32_t>(image, 0);
                read_tile_color(image, format, color, x, y, rgb_offset);
                if (columns) {
                    const auto alpha = static_cast<volatile std::uint8_t*>(color)[3];
                    auto count = columns;
                    do {
                        const auto red = static_cast<volatile std::uint8_t*>(color)[2];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = red;
                        const auto green = static_cast<volatile std::uint8_t*>(color)[1];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = green;
                        const auto blue = static_cast<volatile std::uint8_t*>(color)[0];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = blue;
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = alpha;
                    } while (--count);
                }
                width = ogl_frame_field<std::int32_t>(image, 4);
                ++x;
                rgb_offset += 3u;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        ++y;
        if (static_cast<std::int32_t>(y) >= height) return;
    } while (true);
}

// rend_ogl.dll 10035900, 702 bytes. The format remains captured for one row.
void __stdcall tile_ogl_upload_rgb_10035900(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        std::uint32_t x = 0, rgb_offset = 0;
        auto width = ogl_frame_field<std::int32_t>(image, 4);
        if (width > 0) {
            const auto format = ogl_frame_field<std::uint32_t>(image, 0);
            do {
                std::uint8_t color[4];
                read_tile_color(image, format, color, x, y, rgb_offset);
                if (columns) {
                    const auto green = static_cast<volatile std::uint8_t*>(color)[1];
                    auto count = columns;
                    do {
                        const auto red = static_cast<volatile std::uint8_t*>(color)[2];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = red;
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = green;
                        const auto blue = static_cast<volatile std::uint8_t*>(color)[0];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = blue;
                    } while (--count);
                }
                width = ogl_frame_field<std::int32_t>(image, 4);
                ++x;
                rgb_offset += 3u;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        ++y;
        if (static_cast<std::int32_t>(y) >= height) return;
    } while (true);
}

// rend_ogl.dll 10035BF0, 243 bytes. Width and height remain captured throughout this call.
void __stdcall tile_ogl_upload_alpha_10035bf0(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    const auto height = ogl_frame_field<std::int32_t>(image, 8);
    if (height < 1) return;
    const auto width = ogl_frame_field<std::int32_t>(image, 4);
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        if (width > 0) {
            const auto row_stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
            const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
            const auto source = pixels + row_stride * y;
            std::uint32_t x = 0;
            do {
                const auto value = *reinterpret_cast<volatile std::uint8_t*>(source + x);
                if (columns) {
                    std::memset(reinterpret_cast<void*>(output), value, columns);
                    output += columns;
                }
                ++x;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        ++y;
    } while (static_cast<std::int32_t>(y) < height);
}
}

// === src/graphics/ogl_texture_refresh_data.cpp ===
namespace nr::graphics {
char ogl_image_slash_10070d3c[2] = "\\";
char ogl_image_slash_10070d3e[2] = "\\";
}

// === src/graphics/ogl_texture_bind.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

static const char ogl_cup_texture_tag_100720fc[] = ".cup.car";

namespace {
template<class T>
volatile T& textureField(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}

void* textureFromLink(void* link) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(link) - 0x34u);
}
}

// 10036C50 forwards to 10034540.
void* __cdecl create_ogl_texture_descriptor_10036c50(void* descriptor, std::uint32_t flags, std::uint32_t) {
    auto* renderer = ogl_renderer_interface_10079e64;
    auto table = textureField<void**>(renderer, 0);
    using WindowFlag = std::uint8_t (__thiscall*)(const void*);
    if (!reinterpret_cast<WindowFlag>(table[0x104 / 4])(renderer)) {
        flags = (flags & ~0xffu) | 1u;
    }
    auto* image = textureField<void*>(descriptor, 0xc);
    auto* link = textureField<void*>(image, 0x18);
    auto* texture = link ? textureFromLink(link) : nullptr;
    if (!texture) {
        renderer = ogl_renderer_interface_10079e64;
        table = textureField<void**>(renderer, 0);
        auto* result = reinterpret_cast<void*>(static_cast<std::uintptr_t>(flags));
        using Bind = std::uint32_t (__thiscall*)(void*, void**, void*, std::uint32_t);
        if (reinterpret_cast<Bind>(table[0xf4 / 4])(renderer, &result, image, flags) != 1) {
            return nullptr;
        }
        return result ? textureFromLink(result) : nullptr;
    }

    auto* reference = static_cast<std::uint8_t*>(texture) + 8;
    auto references = textureField<void**>(reference, 0);
    using Retain = void (__thiscall*)(void*);
    reinterpret_cast<Retain>(references[0])(reference);
    if (static_cast<std::uint8_t>(flags) && !textureField<std::uint8_t>(texture, 0x87)) {
        const auto variant = textureField<std::uint8_t>(descriptor, 0x15);
        textureField<std::uint8_t>(texture, 0x87) = 1;
        textureField<std::uint8_t>(texture, 0x88) = variant;
        const auto count = textureField<std::int32_t>(texture, 0x78);
        textureField<std::uint8_t>(texture, 0x86) = 1;
        if (count <= 0 && update_ogl_texture_100347e0(texture, nullptr, image, 1) == 1) {
            renderer = ogl_renderer_interface_10079e64;
            if (!textureField<std::uint8_t>(renderer, 0x4f)) {
                process_ogl_textures_10035f80();
            }
        }
    }
    return texture;
}

// rend_ogl.dll 100341E0..10034426, 583 bytes. Keep each public result home.
__declspec(noinline) std::uint32_t __fastcall bind_ogl_texture_100341e0(
    void* renderer, void*, void** volatile output_home, void* volatile image_home,
    std::uint32_t volatile flags_home) {
    OglTextureKey key;
    initialize_ogl_texture_key_100369d0(&key);
    auto* image = image_home;
    if (set_ogl_texture_image_key_100369e0(&key, nullptr, image) != 1) {
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    OglTextureNode* volatile found;
    OglTextureRecord record;
    if (ogl_texture_cache_1016f9f4.count != 0) {
        auto* root = static_cast<volatile OglTextureNode*>(ogl_texture_cache_1016f9f4.end.left);
        auto* payload = const_cast<void**>(&root->record.texture);
        auto* search_record = copy_ogl_texture_record_10037100(&record, nullptr, &key, payload);
        auto* cell = find_ogl_texture_cache_10036d90(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<void**>(&image_home), search_record);
        found = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<OglTextureNode**>(&found));
    }
    auto* end_cell = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
        const_cast<void**>(&image_home));
    auto* end = *static_cast<OglTextureNode* volatile*>(end_cell);
    if (found != end) {
        auto* texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        void* object = texture ? static_cast<std::uint8_t*>(texture) + 0x34 : nullptr;
        auto* output = output_home;
        auto* table = *reinterpret_cast<void** volatile*>(object);
        *reinterpret_cast<void* volatile*>(output) = object;
        auto callback = *reinterpret_cast<void (__fastcall* volatile*)(void*, void*)>(table);
        callback(object, output);
        const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
        if (flags != 0) {
            texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
            const auto pinned = *(static_cast<volatile std::uint8_t*>(texture) + 0x87);
            if (pinned == 0) {
                *(static_cast<volatile std::uint8_t*>(texture) + 0x87) = 1;
                texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
                *(static_cast<volatile std::uint8_t*>(texture) + 0x86) = 1;
                texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
                const auto count = *reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(texture) + 0x78);
                if (count <= 0 && update_ogl_texture_100347e0(texture, nullptr, image, 1) == 1) {
                    auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
                    if (*(static_cast<volatile std::uint8_t*>(current) + 0x4F) == 0) process_ogl_textures_10035f80();
                }
            }
        }
    } else {
        if (ogl_mem_allocate_10057d0e(const_cast<void**>(&image_home), 0xBD) == 0) goto failure;
        auto* allocation = image_home;
        if (!allocation) goto failure;
        auto* texture = initialize_ogl_texture_object_10036cd0(allocation);
        if (!texture) goto failure;
        if (populate_ogl_texture_10034610(texture, nullptr, image, flags_home) != 1) goto failure;
        copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
        record.texture = texture;
        auto* cell = insert_ogl_texture_cache_10036df0(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<std::uint32_t*>(&flags_home), &record);
        auto* inserted = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
        if (static_cast<void*>(inserted) == &ogl_texture_cache_1016f9f4.end) {
            release_ogl_object_100060a0(texture);
            goto failure;
        }
        const auto name = *reinterpret_cast<const char* const volatile*>(static_cast<std::uint8_t*>(image) + 8);
        if (find_ogl_substring_10059d00(name, ogl_cup_texture_tag_100720fc)) {
            copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
            record.texture = texture;
            insert_ogl_texture_cache_10036df0(&ogl_cup_texture_cache_1016fa08, nullptr,
                const_cast<std::uint32_t*>(&flags_home), &record);
            dispose_ogl_texture_key_10036aa0(&record.key);
        }
        auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
        auto* output = output_home;
        auto* object = static_cast<std::uint8_t*>(texture) + 0x34;
        const auto deferred = *(static_cast<volatile std::uint8_t*>(current) + 0x4F);
        *reinterpret_cast<void* volatile*>(output) = object;
        if (deferred == 0) process_ogl_textures_10035f80();
    }
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer));
    dispose_ogl_texture_key_10036aa0(&key);
    return 1;

failure:
    *reinterpret_cast<void* volatile*>(output_home) = nullptr;
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer));
    dispose_ogl_texture_key_10036aa0(&key);
    return 0;
}

}

// === src/graphics/ogl_texture_lookup.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

// rend_ogl.dll 10034430..1003453A, 267 bytes. Keep the public name home as the search output cell.
__declspec(noinline) std::uint32_t __stdcall lookup_ogl_texture_10034430(
    void** volatile output_home, const char* volatile name_home, std::uint32_t volatile flags_home) {
    OglTextureKey key;
    initialize_ogl_texture_key_100369d0(&key);
    if (set_ogl_texture_key_10036a00(&key, nullptr, name_home) != 1) {
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    OglTextureNode* volatile found;
    if (ogl_texture_cache_1016f9f4.count != 0) {
        auto* root = ogl_texture_cache_1016f9f4.end.left;
        OglTextureRecord record;
        copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
        record.texture = static_cast<volatile OglTextureNode*>(root)->record.texture;
        auto* cell = find_ogl_texture_cache_10036d90(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<const char**>(&name_home), &record);
        found = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<OglTextureNode**>(&found));
    }

    if (static_cast<void*>(found) == &ogl_texture_cache_1016f9f4.end) {
        *reinterpret_cast<void* volatile*>(output_home) = nullptr;
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    auto* texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
    void* object = texture ? static_cast<std::uint8_t*>(texture) + 0x34 : nullptr;
    auto* output = output_home;
    auto* table = *reinterpret_cast<void** volatile*>(object);
    *reinterpret_cast<void* volatile*>(output) = object;
    auto callback = *reinterpret_cast<void (__fastcall* volatile*)(void*, void*)>(table);
    callback(object, output);

    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    std::uint32_t result = 1;
    if (flags != 0) {
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        *(static_cast<volatile std::uint8_t*>(texture) + 0x87) = 1;
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        *(static_cast<volatile std::uint8_t*>(texture) + 0x86) = 1;
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        if (*reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(texture) + 0x78) <= 0) {
            result = refresh_ogl_texture_10034b90(texture);
        }
    }
    dispose_ogl_texture_key_10036aa0(&key);
    return result;
}

}

// === src/graphics/ogl_texture_cache_search.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10036C70..10036C94, 37 bytes. Capture source text before destination stores.
void* __fastcall copy_ogl_texture_key_10036c70(void* destination, void*, const void* source) {
    const auto text = static_cast<const volatile OglTextureKey*>(source)->text;
    auto* key = static_cast<volatile OglTextureKey*>(destination);
    key->text = nullptr;
    key->table = ogl_texture_key_table_10066ee4;
    set_ogl_texture_key_10036a00(destination, nullptr, text);
    return destination;
}

// rend_ogl.dll 10036A80..10036A9B, 28 bytes. Retain the comparison bytes above AL.
__declspec(noinline) std::uint32_t __fastcall less_ogl_texture_key_10036a80(void* left, void*, const void* right) {
    const auto right_text = static_cast<const volatile OglTextureKey*>(right)->text;
    const auto left_text = static_cast<volatile OglTextureKey*>(left)->text;
    const auto compared = compare_ogl_name_100641f0(left_text, right_text);
    return (static_cast<std::uint32_t>(compared) & 0xFFFFFF00u) |
        static_cast<std::uint32_t>(compared < 0);
}

// rend_ogl.dll 10036D90..10036DEC, 93 bytes. Reload public words after comparisons.
void* __fastcall find_ogl_texture_cache_10036d90(void* tree, void*,
    void* volatile output_home, const void* volatile key_home) {
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* node = *reinterpret_cast<OglTextureNode* volatile*>(base + 0xC);
    OglTextureNode* candidate = nullptr;
    while (node) {
        if (static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(&node->record.key, nullptr, key_home))) {
            node = static_cast<volatile OglTextureNode*>(node)->right;
        } else {
            candidate = node;
            node = static_cast<volatile OglTextureNode*>(node)->left;
        }
    }
    void* selected = base + 4;
    if (candidate && !static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(
            const_cast<void*>(key_home), nullptr, &candidate->record.key))) selected = candidate;
    auto* output = output_home;
    *reinterpret_cast<void* volatile*>(output) = selected;
    return output;
}

// rend_ogl.dll 10006140..1000614B, 12 bytes. Return the captured output address after its store.
void* __fastcall end_ogl_texture_cache_10006140(void* tree, void*, void* output) {
    auto* captured = output;
    *reinterpret_cast<void* volatile*>(captured) = static_cast<std::uint8_t*>(tree) + 4;
    return captured;
}

}

// === src/graphics/ogl_texture_cache_insert.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

char ogl_node_label_1006a434[5] = "Node";

// rend_ogl.dll 10036DF0..10037027, 568 bytes. Keep each parent and child reload in native order.
__declspec(noinline) void* __fastcall insert_ogl_texture_cache_10036df0(
    void* tree, void*, void* volatile output_home, const void* volatile record_home) {
    using Node = volatile OglTextureNode;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_ogl_cache_allocator_10037200());
    auto* inserted = static_cast<Node*>(allocate_ogl_texture_node_100063e0(
        allocator + 0x1C, nullptr, 0x1C, 1, ogl_node_label_1006a434));
    auto* sentinel = reinterpret_cast<OglTextureNode*>(base + 4);
    if (!inserted) {
        auto* output = output_home;
        *reinterpret_cast<OglTextureNode* volatile*>(output) = sentinel;
        return output;
    }
    initialize_ogl_texture_node_10006410(const_cast<OglTextureNode*>(inserted));
    copy_ogl_texture_node_record_100371d0(
        const_cast<OglTextureRecord*>(&inserted->record), nullptr, record_home);

    auto* root_field = reinterpret_cast<OglTextureNode* volatile*>(base + 0xC);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        left = static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(
            const_cast<void*>(record_home), nullptr, const_cast<OglTextureKey*>(&cursor->record.key))) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
    inserted->parent = const_cast<OglTextureNode*>(parent);
    if (left) parent->left = const_cast<OglTextureNode*>(inserted);
    else parent->right = const_cast<OglTextureNode*>(inserted);
    inserted->color = 1;

    auto* parent_link = &inserted->parent;
    Node* active = inserted;
    parent = *parent_link;
    if (parent != sentinel) {
        for (;;) {
            parent = *parent_link;
            if (parent->color != 1) break;
            Node* grandparent = parent->parent;
            const bool parent_is_left = parent == grandparent->left;
            Node* uncle = parent_is_left ? grandparent->right : grandparent->left;
            if (uncle && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                active = parent->parent;
            } else if (parent_is_left) {
                if (active == parent->right) {
                    active = parent;
                    Node* child = active->right;
                    Node* next = child->left;
                    active->right = const_cast<OglTextureNode*>(next);
                    next = child->left;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->left = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->left;
                Node* next = child->right;
                rotated->left = const_cast<OglTextureNode*>(next);
                next = child->right;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->right = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
            } else {
                if (active == parent->left) {
                    active = parent;
                    Node* child = active->left;
                    Node* next = child->right;
                    active->left = const_cast<OglTextureNode*>(next);
                    next = child->right;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->right = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->right;
                Node* next = child->left;
                rotated->right = const_cast<OglTextureNode*>(next);
                next = child->left;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->left = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
            }
            parent = active->parent;
            parent_link = &active->parent;
            if (parent == sentinel) break;
        }
    }
    Node* root = *root_field;
    root->color = 0;
    auto* count = reinterpret_cast<volatile std::uint32_t*>(base);
    const auto next_count = *count + 1u;
    *count = next_count;
    auto* output = output_home;
    *reinterpret_cast<OglTextureNode* volatile*>(output) = const_cast<OglTextureNode*>(inserted);
    return output;
}

// rend_ogl.dll 100371D0..100371FA, 43 bytes. Retain the source pointer for the late payload read.
__declspec(noinline) void* __fastcall copy_ogl_texture_node_record_100371d0(void* destination, void*, const void* source) {
    auto* input = static_cast<const volatile OglTextureRecord*>(source);
    const auto text = input->key.text;
    auto* record = static_cast<volatile OglTextureRecord*>(destination);
    record->key.text = nullptr;
    record->key.table = ogl_texture_key_table_10066ee4;
    set_ogl_texture_key_10036a00(destination, nullptr, text);
    record->texture = input->texture;
    return destination;
}

// rend_ogl.dll 100063E0..1000640A, 43 bytes. Metadata does not reach the allocator.
__declspec(noinline) void* __fastcall allocate_ogl_texture_node_100063e0(
    void*, void*, std::uint32_t size, std::uint32_t, const char*) {
    void* volatile allocated = nullptr;
    const auto status = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocated), size);
    return status != 0 ? allocated : nullptr;
}

// rend_ogl.dll 10006410..1000641F, 16 bytes. The record payload remains untouched.
__declspec(noinline) void* __fastcall initialize_ogl_texture_node_10006410(void* object) {
    auto* node = static_cast<volatile OglTextureNode*>(object);
    node->color = 0;
    node->parent = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    return object;
}

}
