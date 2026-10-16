#include "ogl_resource_hierarchy.h"

namespace nr::graphics {

// rend_ogl.dll 10055F00..10055F42, including the untouched allocation gaps.
void* __fastcall construct_ogl_resource_hierarchy_10055f00(void* node) {
    hierarchy_detail::initialize_node(node);
    return node;
}

// rend_ogl.dll 10056E30..10056E8D; callbacks can change the actual incoming flag.
void* __fastcall delete_ogl_resource_hierarchy_10056e30(void* node, void*, std::uint32_t) {
    using namespace hierarchy_detail;
    const auto left_leaf = field<std::uint8_t>(node, 60);
    field<void**>(node, 0) = ogl_resource_hierarchy_table_100673b0;
    if (left_leaf == 0) {
        auto* left = field<void*>(node, 64);
        if (left != nullptr) delete_child(left);
    }
    const auto right_leaf = field<std::uint8_t>(node, 61);
    field<std::uint8_t>(node, 60) = 1;
    field<void*>(node, 64) = nullptr;
    if (right_leaf == 0) {
        auto* right = field<void*>(node, 68);
        if (right != nullptr) delete_child(right);
    }
    std::uint32_t flag;
    __asm {
        movzx eax, byte ptr [ebp + 8]
        mov flag, eax
    }
    field<std::uint8_t>(node, 61) = 1;
    field<void*>(node, 68) = nullptr;
    if ((flag & 1) != 0) ogl_mem_free_10057d08(node);
    return node;
}

// rend_ogl.dll 10055F50..10056175. The second allocation overwrites the incoming count word.
std::uint32_t __fastcall build_ogl_resource_hierarchy_10055f50(void* node, void*, std::int32_t, void*, void*) {
    using namespace hierarchy_detail;
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto split = static_cast<std::int32_t>(incoming[0]) >> 1;
    field<std::uint8_t>(node, 28) = 0;
    field<std::uint8_t>(node, 56) = 0;
    if (split > 1) {
        void* output;
        auto** output_address = &output;
        success status;
        __asm {
            mov eax, output_address
            push 48h
            push eax
            mov ecx, node
            mov byte ptr [ecx + 3ch], 0
            call ogl_mem_allocate_10057d0e
            add esp, 8
            mov status, eax
        }
        void* child = nullptr;
        if (status != 0) {
            __asm {
                mov eax, output
                mov child, eax
            }
            if (child != nullptr) initialize_node(child);
        }
        field<void*>(node, 64) = child;
        if (child == nullptr) return 0;
        auto* bounds = reinterpret_cast<void*>(incoming[2]);
        auto* payload = reinterpret_cast<void*>(incoming[1]);
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, split, payload, bounds) != 1) return 0;
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 32));
    } else {
        auto* bounds = reinterpret_cast<void*>(incoming[2]);
        auto* payload = reinterpret_cast<void*>(incoming[1]);
        auto* source = field<void*>(bounds, 0);
        field<std::uint8_t>(node, 60) = 1;
        copy_leaf(at(node, 4), source);
        field<void*>(node, 64) = field<void*>(payload, 0);
    }
    const auto count = static_cast<std::int32_t>(incoming[0]);
    if (count <= 1) {
        field<void*>(node, 68) = nullptr;
        field<std::uint8_t>(node, 61) = 1;
        return 1;
    }
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - static_cast<std::uint32_t>(split));
    if (remaining > 1) {
        success status;
        __asm {
            mov edx, incoming
            push 48h
            push edx
            mov ecx, node
            mov byte ptr [ecx + 3dh], 0
            call ogl_mem_allocate_10057d0e
            add esp, 8
            mov status, eax
        }
        void* child = nullptr;
        if (status != 0) {
            child = reinterpret_cast<void*>(incoming[0]);
            if (child != nullptr) initialize_node(child);
        }
        field<void*>(node, 68) = child;
        if (child == nullptr) return 0;
        auto* bounds = at(reinterpret_cast<void*>(incoming[2]), static_cast<std::uint32_t>(split) * 4);
        auto* payload = at(reinterpret_cast<void*>(incoming[1]), static_cast<std::uint32_t>(split) * 4);
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, remaining, payload, bounds) != 1) return 0;
        merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 4));
        merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 32));
        return 1;
    }
    auto* bounds = reinterpret_cast<void*>(incoming[2]);
    auto* payload = reinterpret_cast<void*>(incoming[1]);
    auto* source = field<void*>(bounds, static_cast<std::uint32_t>(split) * 4);
    field<std::uint8_t>(node, 61) = 1;
    copy_leaf(at(node, 32), source);
    field<void*>(node, 68) = field<void*>(payload, static_cast<std::uint32_t>(split) * 4);
    return 1;
}
}
