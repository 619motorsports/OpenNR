#include "ogl_named_resource_destroy.h"

namespace nr::graphics {

// rend_ogl.dll 100302F0, 86 bytes. The texture test precedes the table stores.
void __fastcall destroy_ogl_compact_reference_100302f0(void* reference) {
    const auto texture = ogl_frame_field<std::uint32_t>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066d90;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066d84;
    if (texture != 0) glDeleteTextures(1, reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(reference) + 0x111u));
    auto* memory = ogl_frame_field<void*>(reference, 0x10d);
    ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    if (memory != nullptr) ogl_mem_free_10057d08(memory);
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

// rend_ogl.dll 100306C0, 146 bytes. The loop retains one captured OpenGL import pointer.
void __fastcall destroy_ogl_tiled_reference_100306c0(void* reference) {
    auto* textures = ogl_frame_field<void*>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066e04;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066df8;
    if (textures != nullptr) {
        const auto count = ogl_frame_field<std::int32_t>(reference, 0x108);
        if (count > 0) {
            const auto remove = &glDeleteTextures;
            std::uint32_t index = 0;
            std::int32_t live_count;
            do {
                auto* entry = reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(reference, 0x111)) + index * 4u);
                if (*reinterpret_cast<const volatile GLuint*>(entry) != 0) remove(1, entry);
                live_count = ogl_frame_field<std::int32_t>(reference, 0x108);
                ++index;
            } while (static_cast<std::int32_t>(index) < live_count);
        }
        textures = ogl_frame_field<void*>(reference, 0x111);
        if (textures != nullptr) ogl_mem_free_10057d08(textures);
        ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    }
    auto* memory = ogl_frame_field<void*>(reference, 0x10d);
    if (memory != nullptr) ogl_mem_free_10057d08(memory);
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

// rend_ogl.dll 10031140, 216 bytes. The region array destroys its entries in reverse order.
void __fastcall destroy_ogl_split_reference_10031140(void* reference) {
    const auto count = ogl_frame_field<std::int32_t>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066dd8;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066dcc;
    if (count > 0) {
        const auto remove = &glDeleteTextures;
        std::uint32_t index = 0;
        std::int32_t live_count;
        do {
            auto* entry = reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(reference, 0x115)) + index * 4u);
            remove(1, entry);
            live_count = ogl_frame_field<std::int32_t>(reference, 0x111);
            ++index;
        } while (static_cast<std::int32_t>(index) < live_count);
    }
    auto* textures = ogl_frame_field<void*>(reference, 0x115);
    if (textures != nullptr) ogl_mem_free_10057d08(textures);
    auto* regions = ogl_frame_field<void*>(reference, 0x10d);
    ogl_frame_field<std::uint32_t>(reference, 0x115) = 0;
    if (regions != nullptr) {
        auto remaining = ogl_frame_field<std::uint32_t>(regions, static_cast<std::size_t>(-4));
        const auto allocation = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) - 4u);
        auto cursor = reinterpret_cast<std::uintptr_t>(regions) + remaining * 28u;
        if (static_cast<std::int32_t>(remaining - 1u) >= 0) {
            cursor += 24u;
            do {
                auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), static_cast<std::size_t>(-28));
                cursor -= 28u;
                if (region != nullptr) {
                    auto* next = ogl_frame_field<void*>(region, 0x24);
                    if (next != nullptr) delete_ogl_split_region_100313a0(next, nullptr, 1);
                    ogl_mem_free_10057d08(region);
                }
                --remaining;
            } while (remaining != 0);
        }
        if (allocation != nullptr) ogl_mem_free_10057d08(allocation);
    }
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

}
