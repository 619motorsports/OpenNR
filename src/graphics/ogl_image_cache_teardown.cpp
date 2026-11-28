#include "ogl_image_cache_lifecycle.h"

namespace nr::graphics {
// rend_ogl.dll 10010480, 140 bytes.
void __cdecl destroy_ogl_image_cache_10010480() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_image_cache_10079e40, 0x14);
    if (guard & 1) return;
    const auto root = ogl_frame_field<void*>(ogl_image_cache_10079e40, 0xC);
    ogl_frame_field<std::uint8_t>(ogl_image_cache_10079e40, 0x14) = guard | 1;
    if (root) {
        const auto left = ogl_frame_field<void*>(root, 8);
        if (left) clear_ogl_image_subtree_10011ce0(ogl_image_cache_10079e40, nullptr, left);
        const auto right = ogl_frame_field<void*>(root, 0xC);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right) clear_ogl_image_subtree_10011ce0(ogl_image_cache_10079e40, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 0xC) = 0;
        get_ogl_image_allocator_10011d70();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        if (!(allocator_guard & 1)) {
            ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0) = 0;
}

// rend_ogl.dll 10011CE0, 139 bytes.
void __fastcall clear_ogl_image_subtree_10011ce0(void* cache, void*, void* node) {
    if (!node) return;
    const auto left = ogl_frame_field<void*>(node, 8);
    if (left) clear_ogl_image_subtree_10011ce0(cache, nullptr, left);
    const auto right = ogl_frame_field<void*>(node, 0xC);
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (right) clear_ogl_image_subtree_10011ce0(cache, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
    ogl_frame_field<std::uint32_t>(node, 0xC) = 0;
    if (!(guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        if (!(guard & 1)) {
            ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(node);
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
}
}
