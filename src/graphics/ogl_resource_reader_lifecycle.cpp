#include "ogl_resource_reader_cache.h"

namespace nr::graphics {

// rend_ogl.dll 10005E60, 33 bytes. These stores do not establish a complete owner.
std::uint32_t __cdecl initialize_ogl_resource_reader_cache_10005e60() {
    ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 8) = ogl_resource_reader_cache_10075c44 + 4;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 16) = 0;
    return 0;
}

// rend_ogl.dll 10005E90, 12 bytes.
std::int32_t __cdecl register_ogl_resource_reader_cleanup_10005e90() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_resource_reader_cache_10005ea0);
}

// rend_ogl.dll 100064B0, 41 bytes.
void* __cdecl get_ogl_resource_reader_allocator_100064b0() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_resource_reader_allocator_10194120;
}

// rend_ogl.dll 10006420, 139 bytes. The typed callers do not consume residual EAX.
void __fastcall clear_ogl_resource_reader_subtree_10006420(void* tree, void*, void* node) {
    if (node == nullptr) return;
    auto* left = ogl_frame_field<void*>(node, 8);
    if (left != nullptr) clear_ogl_resource_reader_subtree_10006420(tree, nullptr, left);
    auto* right = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (right != nullptr) clear_ogl_resource_reader_subtree_10006420(tree, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
    ogl_frame_field<std::uint32_t>(node, 12) = 0;
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
        if ((guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(node);
    const auto count = ogl_frame_field<std::uint32_t>(tree, 0);
    ogl_frame_field<std::uint32_t>(tree, 0) = count - 1u;
}

// rend_ogl.dll 10005EA0, 140 bytes. Retain the exit callback's native guard and late reads.
void __cdecl destroy_ogl_resource_reader_cache_10005ea0() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_cleanup_guard_10075c58, 0);
    if ((guard & 1) != 0) return;
    auto* root = ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 12);
    ogl_frame_field<std::uint8_t>(ogl_resource_reader_cleanup_guard_10075c58, 0) = guard | 1;
    if (root != nullptr) {
        auto* left = ogl_frame_field<void*>(root, 8);
        if (left != nullptr) clear_ogl_resource_reader_subtree_10006420(ogl_resource_reader_cache_10075c44, nullptr, left);
        auto* right = ogl_frame_field<void*>(root, 12);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) clear_ogl_resource_reader_subtree_10006420(ogl_resource_reader_cache_10075c44, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 12) = 0;
        get_ogl_resource_reader_allocator_100064b0();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
        if ((allocator_guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) = 0;
}

}
