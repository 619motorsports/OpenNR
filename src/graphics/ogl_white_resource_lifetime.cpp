#include "ogl_white_resource.h"

namespace nr::graphics {
// rend_ogl.dll 10036450, 497 bytes.
void __fastcall destroy_ogl_white_10036450(void* object) {
    const auto borrowed = ogl_frame_field<std::uint8_t>(object, 0x89);
    ogl_frame_field<void**>(object, 0) = ogl_white_table_10065e88;
    ogl_frame_field<void**>(object, 8) = ogl_white_table_10065e7c;
    ogl_frame_field<void**>(object, 0x2C) = ogl_white_table_10065e78;
    ogl_frame_field<void**>(object, 0x34) = ogl_white_table_10065e50;
    if (borrowed) {
        const auto index = ogl_frame_field<std::uint32_t>(object, 0x8C);
        if (index != 0xFFFFFFFFu) {
            const auto slot = reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u;
            *reinterpret_cast<volatile std::uint32_t*>(slot) = 0;
        }
        ogl_frame_field<std::uint32_t>(object, 0x8C) = 0xFFFFFFFFu;
        ogl_frame_field<void**>(object, 0x2C) = ogl_pool_table_10065ef4;
        ogl_frame_field<void**>(object, 0) = ogl_pool_table_100658bc;
        return;
    }
    OglTextureKey key;
    initialize_ogl_texture_key_100369d0(&key);
    if (key_ogl_white_100369f0(&key, nullptr, object) == 1) {
        void* node;
        if (!ogl_frame_field<std::uint32_t>(&ogl_texture_cache_1016f9f4, 0))
            end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
        else {
            const auto root = ogl_frame_field<void*>(&ogl_texture_cache_root_1016fa00, 0);
            OglTextureRecord record;
            copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
            record.texture = ogl_frame_field<void*>(root, 0x18);
            void* iterator;
            const auto found = find_ogl_texture_cache_10036d90(&ogl_texture_cache_1016f9f4, nullptr, &iterator, &record);
            node = ogl_frame_field<void*>(found, 0);
            dispose_ogl_texture_key_10036aa0(&record.key);
        }
        if (node != &ogl_texture_cache_sentinel_1016f9f8) {
            void* iterator;
            erase_ogl_white_cache_10037030(&ogl_texture_cache_1016f9f4, nullptr, &iterator, node);
        }
        if (!ogl_frame_field<std::uint32_t>(&ogl_cup_texture_cache_1016fa08, 0)) {
            void* iterator;
            const auto found = end_ogl_texture_cache_10006140(&ogl_cup_texture_cache_1016fa08, nullptr, &iterator);
            node = ogl_frame_field<void*>(found, 0);
        } else {
            const auto root = ogl_frame_field<void*>(&ogl_cup_texture_cache_1016fa08, 0x0C);
            OglTextureRecord record;
            copy_ogl_texture_record_10037100(&record, nullptr, &key,
                reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(root) + 0x18u));
            void* iterator;
            const auto found = find_ogl_texture_cache_10036d90(&ogl_cup_texture_cache_1016fa08, nullptr, &iterator, &record);
            node = ogl_frame_field<void*>(found, 0);
            dispose_ogl_texture_key_10036aa0(&record.key);
        }
        const auto sentinel = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&ogl_cup_texture_cache_1016fa08) + 4u);
        if (node != sentinel) {
            void* iterator;
            erase_ogl_white_cache_10037030(&ogl_cup_texture_cache_1016fa08, nullptr, &iterator, node);
        }
        const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x80);
        const auto total = ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0);
        const auto first = ogl_frame_field<void*>(object, 0x50);
        ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) = total - bytes;
        if (first) ogl_mem_free_10057d08(first);
        const auto second = ogl_frame_field<void*>(object, 0x54);
        if (second) ogl_mem_free_10057d08(second);
        const auto third = ogl_frame_field<void*>(object, 0x58);
        if (third) ogl_mem_free_10057d08(third);
        const auto index = ogl_frame_field<std::uint32_t>(object, 0x8C);
        if (index != 0xFFFFFFFFu) {
            const auto slot = reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u;
            GLuint texture = *reinterpret_cast<volatile GLuint*>(slot);
            glDeleteTextures(1, &texture);
            const auto current_index = ogl_frame_field<std::uint32_t>(object, 0x8C);
            const auto current_slot = reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + current_index * 4u;
            *reinterpret_cast<volatile std::uint32_t*>(current_slot) = 0;
        }
        ogl_frame_field<std::uint32_t>(object, 0x8C) = 0xFFFFFFFFu;
    }
    dispose_ogl_texture_key_10036aa0(&key);
    ogl_frame_field<void**>(object, 0x2C) = ogl_pool_table_10065ef4;
    ogl_frame_field<void**>(object, 0) = ogl_pool_table_100658bc;
}

// rend_ogl.dll 100159B0, 34 bytes. Destruction precedes the native flag and null checks.
void* __fastcall delete_ogl_white_100159b0(void* object, void*, std::uint8_t flags) {
    destroy_ogl_white_10036450(object);
    if ((flags & 1) && object) ogl_mem_free_10057d08(object);
    return object;
}
}
