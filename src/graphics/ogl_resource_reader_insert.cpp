#include "ogl_resource_reader_cache.h"

namespace nr::graphics {
namespace {

void rotate_left(void* node) {
    auto* child = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<void*>(node, 12) = ogl_frame_field<void*>(child, 8);
    auto* link = ogl_frame_field<void*>(child, 8);
    if (link != nullptr) ogl_frame_field<void*>(link, 4) = node;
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
    if (link != nullptr) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 12) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

}

// rend_ogl.dll 100061A0, 564 bytes. Keep the actual pair/output words and native store order.
void** __fastcall insert_ogl_resource_reader_100061a0(void* tree, void*, void**, const void*) {
    const auto allocator = reinterpret_cast<std::uintptr_t>(get_ogl_resource_reader_allocator_100064b0()) + 24u;
    auto* node = allocate_ogl_texture_node_100063e0(reinterpret_cast<void*>(allocator), nullptr, 24, 1, ogl_node_label_1006a434);
    if (node == nullptr) {
        void** output;
        __asm {
            mov eax, dword ptr [ebp + 0x08]
            mov output, eax
        }
        ogl_frame_field<void*>(output, 0) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
        return output;
    }
    initialize_ogl_texture_node_10006410(node);
    void* pair;
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov pair, eax
    }
    auto* parent = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    bool left = true;
    const auto key = ogl_frame_field<std::uint32_t>(pair, 0);
    auto* payload = ogl_frame_field<void*>(pair, 4);
    ogl_frame_field<std::uint32_t>(node, 16) = key;
    auto* cursor = ogl_frame_field<void*>(tree, 12);
    ogl_frame_field<void*>(node, 20) = payload;
    if (cursor != nullptr) {
        const auto compared_key = ogl_frame_field<std::uint32_t>(pair, 0);
        do {
            const auto current_key = ogl_frame_field<std::uint32_t>(cursor, 16);
            parent = cursor;
            left = compared_key < current_key;
            cursor = ogl_frame_field<void*>(cursor, left ? 8u : 12u);
        } while (cursor != nullptr);
    }
    ogl_frame_field<void*>(node, 4) = parent;
    ogl_frame_field<void*>(parent, left ? 8u : 12u) = node;
    ogl_frame_field<std::uint32_t>(node, 0) = 1;
    auto* current = node;
    parent = ogl_frame_field<void*>(current, 4);
    auto* sentinel = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    while (parent != sentinel) {
        parent = ogl_frame_field<void*>(current, 4);
        if (ogl_frame_field<std::uint32_t>(parent, 0) != 1) break;
        auto* grand = ogl_frame_field<void*>(parent, 4);
        if (parent == ogl_frame_field<void*>(grand, 8)) {
            auto* uncle = ogl_frame_field<void*>(grand, 12);
            if (uncle != nullptr && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                current = ogl_frame_field<void*>(parent, 4);
            } else {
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
            }
        } else {
            auto* uncle = ogl_frame_field<void*>(grand, 8);
            if (uncle != nullptr && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                current = ogl_frame_field<void*>(parent, 4);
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
        }
        parent = ogl_frame_field<void*>(current, 4);
    }
    const auto count = ogl_frame_field<std::uint32_t>(tree, 0);
    auto* root = ogl_frame_field<void*>(tree, 12);
    ogl_frame_field<std::uint32_t>(tree, 0) = count + 1u;
    void** output;
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov output, eax
    }
    ogl_frame_field<void*>(output, 0) = node;
    ogl_frame_field<std::uint32_t>(root, 0) = 0;
    return output;
}

}
