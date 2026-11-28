#include "ogl_named_resource_destroy.h"

namespace nr::graphics {

// rend_ogl.dll 10005F60, 7 bytes. The receiver is the secondary reference at object + 4.
void __fastcall destroy_ogl_named_base_10005f60(void* reference) {
    ogl_frame_field<void*>(reference, 0) = ogl_named_resource_table_100656d8;
}

// rend_ogl.dll 1002DDC0, 43 bytes.
void* __fastcall next_ogl_named_node_1002ddc0(void* node) {
    auto* next = ogl_frame_field<void*>(node, 12);
    if (next != nullptr) {
        auto* child = ogl_frame_field<void*>(next, 8);
        if (child != nullptr) {
            do {
                next = child;
                child = ogl_frame_field<void*>(next, 8);
            } while (child != nullptr);
        }
    } else {
        next = ogl_frame_field<void*>(node, 4);
        if (node == ogl_frame_field<void*>(next, 12)) {
            do {
                node = next;
                next = ogl_frame_field<void*>(next, 4);
            } while (node == ogl_frame_field<void*>(next, 12));
        }
    }
    return next;
}

// rend_ogl.dll 1002FC10, 205 bytes. Keep the secondary receiver and the native cache capture order.
void __fastcall destroy_ogl_named_reference_1002fc10(void* reference) {
    const auto count = ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066e30;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066e24;
    if (count != 0) {
        auto* root = ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 12);
        struct Key { char text[256]; void* payload; } key;
        static_assert(sizeof(Key) == 260);
        ogl_strncpy_10059c00(key.text, reinterpret_cast<const char*>(reference) + 8, 256);
        key.payload = ogl_frame_field<void*>(root, 0x110);
        void* output;
        auto* node = *find_ogl_image_cache_100313d0(ogl_named_resource_cache_1016d990, nullptr, &output, key.text);
        if (node != ogl_named_resource_cache_1016d990 + 4 &&
            ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) != 0) {
            next_ogl_named_node_1002ddc0(node);
            const auto live_count = ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0);
            ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = live_count - 1u;
            remove_ogl_node_10057dce(ogl_named_resource_cache_1016d990 + 4, nullptr, node);
            ogl_frame_field<std::uint32_t>(node, 8) = 0;
            ogl_frame_field<std::uint32_t>(node, 12) = 0;
            ogl_frame_field<std::uint32_t>(node, 4) = 0;
            get_ogl_named_cache_allocator_10031750();
            get_ogl_named_cache_allocator_10031750();
            ogl_mem_free_10057d08(node);
        }
    }
    ogl_frame_field<std::uint32_t>(reference, 0x108) = 0;
    destroy_ogl_named_base_10005f60(reinterpret_cast<std::uintptr_t>(reference) != 4u ? reference : nullptr);
}

}
