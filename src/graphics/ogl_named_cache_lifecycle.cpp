#include "ogl_named_cache_lifecycle.h"

namespace nr::graphics {

std::uint8_t ogl_named_cache_shutdown_guard_1016d978[1]{};

// rend_ogl.dll 1002E8D0, 10 bytes. Initialize the cache before registering cleanup.
void __cdecl initialize_ogl_named_cache_lifecycle_1002e8d0() {
    initialize_ogl_named_resource_cache_1002e8e0();
    register_ogl_named_cache_exit_1002e910();
}

// rend_ogl.dll 1002E910, 12 bytes. Register the real guarded finalizer with the canonical CRT.
std::int32_t __cdecl register_ogl_named_cache_exit_1002e910() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_named_cache_1002e920);
}

// rend_ogl.dll 1002E920, 140 bytes. Capture the root before setting the actual shutdown guard.
void __cdecl destroy_ogl_named_cache_1002e920() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_shutdown_guard_1016d978, 0);
    if ((guard & 1) != 0) return;
    auto* root = ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 12);
    ogl_frame_field<std::uint8_t>(ogl_named_cache_shutdown_guard_1016d978, 0) = guard | 1;
    if (root != nullptr) {
        auto* left = ogl_frame_field<void*>(root, 8);
        if (left != nullptr) clear_ogl_named_subtree_10031690(ogl_named_resource_cache_1016d990, nullptr, left);
        auto* right = ogl_frame_field<void*>(root, 12);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) clear_ogl_named_subtree_10031690(ogl_named_resource_cache_1016d990, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 12) = 0;
        get_ogl_named_cache_allocator_10031750();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
        if ((allocator_guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = 0;
}

// rend_ogl.dll 10031690, 139 bytes. Retain recursive order and the guard reload after registration.
void __fastcall clear_ogl_named_subtree_10031690(void* cache, void*, void* node) {
    auto* current = *reinterpret_cast<void* volatile*>(&node);
    if (current == nullptr) return;
    auto* left = ogl_frame_field<void*>(current, 8);
    if (left != nullptr) clear_ogl_named_subtree_10031690(cache, nullptr, left);
    auto* right = ogl_frame_field<void*>(current, 12);
    ogl_frame_field<std::uint32_t>(current, 8) = 0;
    if (right != nullptr) clear_ogl_named_subtree_10031690(cache, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
    ogl_frame_field<std::uint32_t>(current, 12) = 0;
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
        if ((guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(current);
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
}

}
