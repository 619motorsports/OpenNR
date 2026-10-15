#include "ogl_texture_pressure.h"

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
static_assert(sizeof(MipTransferFrame) == 0x214);
static_assert(offsetof(MipTransferFrame, pixels) == 0x14);
static_assert(offsetof(MipTransferFrame, widths) == 0x94);
static_assert(offsetof(MipTransferFrame, heights) == 0x114);
static_assert(offsetof(MipTransferFrame, bytes) == 0x194);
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
