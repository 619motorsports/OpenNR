#include "ogl_named_cache.h"

namespace nr::graphics {
namespace {

void* end_node(void* cache) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
}

void rotate_left(void* node) {
    auto* child = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<void*>(node, 12) = ogl_frame_field<void*>(child, 8);
    auto* link = ogl_frame_field<void*>(child, 8);
    if (link) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 8) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

void rotate_right(void* node) {
    auto* child = ogl_frame_field<void*>(node, 8);
    ogl_frame_field<void*>(node, 8) = ogl_frame_field<void*>(child, 12);
    auto* link = ogl_frame_field<void*>(child, 12);
    if (link) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 12) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

}

// rend_ogl.dll 10031450, 574 bytes. Pointer identity and equal text retain distinct native child choices.
void** __fastcall insert_ogl_named_cache_10031450(void* cache, void*, void** output, const void* key) {
    const auto allocator = reinterpret_cast<std::uintptr_t>(get_ogl_named_cache_allocator_10031750()) + 0x114u;
    auto* node = allocate_ogl_texture_node_100063e0(reinterpret_cast<void*>(allocator), nullptr, 0x114, 1, ogl_node_label_1006a434);
    if (!node) {
        auto** result = *reinterpret_cast<void** volatile*>(&output);
        *reinterpret_cast<void* volatile*>(result) = end_node(cache);
        return result;
    }
    initialize_ogl_texture_node_10006410(node);
    auto* input = *reinterpret_cast<const void* volatile*>(&key);
    copy_ogl_named_cache_key_10031720(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 16u), nullptr, input);
    auto* cursor = ogl_frame_field<void*>(cache, 12);
    auto* parent = end_node(cache);
    bool left = true;
    while (cursor) {
        parent = cursor;
        input = *reinterpret_cast<const void* volatile*>(&key);
        left = static_cast<std::uint8_t>(less_ogl_named_cache_key_10031780(input, nullptr,
            reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cursor) + 16u))) != 0;
        cursor = ogl_frame_field<void*>(cursor, left ? 8u : 12u);
    }
    ogl_frame_field<void*>(node, 4) = parent;
    if (left) ogl_frame_field<void*>(parent, 8) = node;
    else ogl_frame_field<void*>(parent, 12) = node;
    ogl_frame_field<std::uint32_t>(node, 0) = 1;
    auto* current = node;
    parent = ogl_frame_field<void*>(current, 4);
    const auto end = end_node(cache);
    while (parent != end) {
        parent = ogl_frame_field<void*>(current, 4);
        if (ogl_frame_field<std::uint32_t>(parent, 0) != 1) break;
        auto* grand = ogl_frame_field<void*>(parent, 4);
        const auto parent_left = parent == ogl_frame_field<void*>(grand, 8);
        auto* uncle = ogl_frame_field<void*>(grand, parent_left ? 12u : 8u);
        if (uncle && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            current = ogl_frame_field<void*>(parent, 4);
        } else if (parent_left) {
            if (current == ogl_frame_field<void*>(parent, 12)) {
                current = parent;
                rotate_left(current);
            }
            parent = ogl_frame_field<void*>(current, 4);
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            rotate_right(grand);
        } else {
            if (current == ogl_frame_field<void*>(parent, 8)) {
                current = parent;
                rotate_right(current);
            }
            parent = ogl_frame_field<void*>(current, 4);
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            rotate_left(grand);
        }
        parent = ogl_frame_field<void*>(current, 4);
    }
    const auto root = ogl_frame_field<void*>(cache, 12);
    ogl_frame_field<std::uint32_t>(root, 0) = 0;
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count + 1u;
    auto** result = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(result) = node;
    return result;
}

}
