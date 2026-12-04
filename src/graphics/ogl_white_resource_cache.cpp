#include "ogl_white_resource.h"

namespace nr::graphics {
// The dummy EDX argument keeps the receiver in ECX and the node on the stack.
extern "C" __declspec(dllimport) void __fastcall ogl_rts_remove_node(void*, void*, void*);
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_remove_node@12=__imp_?Remove@RBNodeBase@@QAEXPAV1@@Z")

// rend_ogl.dll 100369F0, 16 bytes.
std::uint32_t __fastcall key_ogl_white_100369f0(void* key, void*, const void* texture) {
    const auto name = ogl_frame_field<const char*>(const_cast<void*>(texture), 0x50);
    return set_ogl_texture_key_10036a00(key, nullptr, name);
}

// rend_ogl.dll 10011CC0, 19 bytes.
void* __fastcall leftmost_ogl_node_10011cc0(void* node) {
    auto next = ogl_frame_field<void*>(node, 8);
    while (next) {
        node = next;
        next = ogl_frame_field<void*>(node, 8);
    }
    return node;
}

// Stock 10057DCE jumps through the RTS Remove IAT slot at 1006532C.
void __fastcall remove_ogl_node_10057dce(void* sentinel, void*, void* node) {
    ogl_rts_remove_node(sentinel, nullptr, node);
}

// rend_ogl.dll 10037030, 201 bytes.
void* __fastcall erase_ogl_white_cache_10037030(void* cache, void*, void** result, void* node) {
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    if (!count) {
        *result = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
        return result;
    }
    void* successor;
    const auto right = ogl_frame_field<void*>(node, 0x0C);
    if (right) successor = leftmost_ogl_node_10011cc0(right);
    else {
        auto parent = ogl_frame_field<void*>(node, 4);
        auto current = node;
        while (current == ogl_frame_field<void*>(parent, 0x0C)) {
            current = parent;
            parent = ogl_frame_field<void*>(parent, 4);
        }
        successor = parent;
    }
    ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
    remove_ogl_node_10057dce(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u), nullptr, node);
    auto& guard = ogl_cache_allocator_1018ee40.exit_registered;
    const auto first_guard = guard;
    ogl_frame_field<void*>(node, 8) = nullptr;
    ogl_frame_field<void*>(node, 0x0C) = nullptr;
    ogl_frame_field<void*>(node, 4) = nullptr;
    if (!(first_guard & 1)) {
        guard = static_cast<std::uint8_t>(first_guard | 1u);
        register_ogl_exit_callback_100595d3(&ogl_shared_exit_callback_10057a30);
    }
    dispose_ogl_texture_key_10036aa0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 0x10u));
    const auto second_guard = guard;
    if (!(second_guard & 1)) {
        guard = static_cast<std::uint8_t>(second_guard | 1u);
        register_ogl_exit_callback_100595d3(&ogl_shared_exit_callback_10057a30);
    }
    ogl_mem_free_10057d08(node);
    *result = successor;
    return result;
}
}
