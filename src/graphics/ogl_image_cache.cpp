#include "ogl_texture_refresh.h"

namespace nr::graphics {
// rend_ogl.dll 100313D0, 118 bytes.
void** __fastcall find_ogl_image_cache_100313d0(void* cache, void*, void** output, const char* key) {
    void* candidate = nullptr;
    auto node = ogl_frame_field<void*>(cache, 0xC);
    if (node) {
        do {
            const auto text = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(node) + 0x10u);
            if (text == key || compare_ogl_image_bytes_10059db0(text, key, 0x100) < 0) node = ogl_frame_field<void*>(node, 0xC);
            else {
                candidate = node;
                node = ogl_frame_field<void*>(node, 8);
            }
        } while (node);
        if (candidate) {
            const auto text = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(candidate) + 0x10u);
            if (key != text && compare_ogl_image_bytes_10059db0(key, text, 0x100) >= 0) {
                *reinterpret_cast<void* volatile*>(output) = candidate;
                return output;
            }
        }
    }
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    return output;
}

// rend_ogl.dll 10011C00, 179 bytes.
void** __fastcall erase_ogl_image_cache_10011c00(void* cache, void*, void** output, void* node) {
    if (ogl_frame_field<std::uint32_t>(cache, 0)) {
        void* next;
        const auto right = ogl_frame_field<void*>(node, 0xC);
        if (right) next = leftmost_ogl_node_10011cc0(right);
        else {
            next = ogl_frame_field<void*>(node, 4);
            if (node == ogl_frame_field<void*>(next, 0xC)) {
                void* previous;
                do {
                    previous = next;
                    next = ogl_frame_field<void*>(next, 4);
                } while (previous == ogl_frame_field<void*>(next, 0xC));
            }
        }
        const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
        ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
        remove_ogl_node_10057dce(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u), nullptr, node);
        auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        ogl_frame_field<std::uint32_t>(node, 8) = 0;
        ogl_frame_field<std::uint32_t>(node, 0xC) = 0;
        ogl_frame_field<std::uint32_t>(node, 4) = 0;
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
        *reinterpret_cast<void* volatile*>(output) = next;
        return output;
    }
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    return output;
}
}
