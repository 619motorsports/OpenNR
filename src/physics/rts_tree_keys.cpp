#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100024A0, 19 bytes. ECX supplies the initial node; EAX returns the result.
void* __fastcall rts_profile_leftmost_node_100024a0(void* node) {
    auto* child = field<void*>(node, 8);
    while (child != nullptr) {
        node = child;
        child = field<void*>(node, 8);
    }
    return node;
}

// rts.dll 10010190, 209 bytes. Values are freed directly before their tree nodes.
void __thiscall RtsProfileOpaque::destroy_section_key_10010190() {
    auto* tree = field<void*>(this, 8);
    field<std::uintptr_t>(this, 0) = reinterpret_cast<std::uintptr_t>(rts_profile_section_table_1002541c);
    if (tree == nullptr)
        return;
    auto* root = field<void*>(tree, 12);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
    auto* node = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end;
    while (node != end) {
        auto* value = field<void*>(node, 16);
        if (value != nullptr)
            rts_memory_free_1000c5b0(value);
        auto* right = field<void*>(node, 12);
        if (right != nullptr) {
            auto* left = field<void*>(right, 8);
            while (left != nullptr) {
                right = left;
                left = field<void*>(right, 8);
            }
            node = right;
        } else {
            auto* parent = field<void*>(node, 4);
            while (node == field<void*>(parent, 12)) {
                node = parent;
                parent = field<void*>(parent, 4);
            }
            node = parent;
        }
    }
    root = field<void*>(tree, 12);
    if (root != nullptr) {
        auto* left = field<void*>(root, 8);
        if (left != nullptr)
            reinterpret_cast<RtsProfileOpaque*>(tree)->erase_section_nodes_100124d0(left);
        auto* right = field<void*>(root, 12);
        field<void*>(root, 8) = nullptr;
        if (right != nullptr)
            reinterpret_cast<RtsProfileOpaque*>(tree)->erase_section_nodes_100124d0(right);
        field<void*>(root, 12) = nullptr;
        rts_profile_section_pool_100126a0();
        rts_profile_section_pool_100126a0();
        rts_memory_free_1000c5b0(root);
        const auto count = field<std::uint32_t>(tree, 0);
        field<std::uint32_t>(tree, 0) = count - 1;
    }
    field<void*>(tree, 12) = nullptr;
    field<void*>(tree, 12) = nullptr;
    field<std::uint32_t>(tree, 0) = 0;
    rts_memory_free_1000c5b0(tree);
}

// rts.dll 10010270, 206 bytes. Values use virtual slot zero with the native DWORD flag one.
void __thiscall RtsProfileOpaque::destroy_file_key_10010270() {
    auto* tree = field<void*>(this, 8);
    field<std::uintptr_t>(this, 0) = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    if (tree == nullptr)
        return;
    auto* root = field<void*>(tree, 12);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
    auto* node = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end;
    while (node != end) {
        auto* value = field<void*>(node, 16);
        if (value != nullptr) {
            auto* table = field<void*>(value, 0);
            using Delete = void* (__thiscall*)(void*, std::uint32_t);
            reinterpret_cast<Delete>(field<void*>(table, 0))(value, 1);
        }
        auto* right = field<void*>(node, 12);
        if (right != nullptr) {
            auto* left = field<void*>(right, 8);
            while (left != nullptr) {
                right = left;
                left = field<void*>(right, 8);
            }
            node = right;
        } else {
            auto* parent = field<void*>(node, 4);
            while (node == field<void*>(parent, 12)) {
                node = parent;
                parent = field<void*>(parent, 4);
            }
            node = parent;
        }
    }
    root = field<void*>(tree, 12);
    if (root != nullptr) {
        auto* left = field<void*>(root, 8);
        if (left != nullptr)
            reinterpret_cast<RtsProfileOpaque*>(tree)->erase_file_nodes_10012560(left);
        auto* right = field<void*>(root, 12);
        field<void*>(root, 8) = nullptr;
        if (right != nullptr)
            reinterpret_cast<RtsProfileOpaque*>(tree)->erase_file_nodes_10012560(right);
        field<void*>(root, 12) = nullptr;
        rts_profile_file_pool_100126d0();
        rts_profile_file_pool_100126d0();
        rts_memory_free_1000c5b0(root);
        const auto count = field<std::uint32_t>(tree, 0);
        field<std::uint32_t>(tree, 0) = count - 1;
    }
    field<void*>(tree, 12) = nullptr;
    field<void*>(tree, 12) = nullptr;
    field<std::uint32_t>(tree, 0) = 0;
    rts_memory_free_1000c5b0(tree);
}

// rts.dll 10011EC0 and 10011EF0, 34 bytes each, with four-byte stack cleanup.
RtsProfileOpaque* __thiscall RtsProfileOpaque::delete_section_10011ec0(std::uint8_t flags) {
    destroy_section_key_10010190();
    if ((flags & 1) != 0 && this != nullptr)
        rts_memory_free_1000c5b0(this);
    return this;
}

RtsProfileOpaque* __thiscall RtsProfileOpaque::delete_file_10011ef0(std::uint8_t flags) {
    destroy_file_key_10010270();
    if ((flags & 1) != 0 && this != nullptr)
        rts_memory_free_1000c5b0(this);
    return this;
}

// rts.dll 10011FA0, 25 bytes. The native return is the original ECX pointer.
void* __thiscall RtsProfileOpaque::construct_section_10011fa0(const char* name) {
    field<const char*>(this, 4) = name;
    field<void*>(this, 8) = nullptr;
    field<std::uintptr_t>(this, 0) = reinterpret_cast<std::uintptr_t>(rts_profile_section_table_1002541c);
    return this;
}

// rts.dll 10011FC0, 24 bytes. All five words are initialized before the end-node link.
void* __thiscall RtsProfileOpaque::construct_section_tree_10011fc0() {
    field<std::uint32_t>(this, 0) = 0;
    field<std::uint32_t>(this, 4) = 0;
    field<std::uint32_t>(this, 8) = 0;
    field<std::uint32_t>(this, 12) = 0;
    field<std::uint32_t>(this, 16) = 0;
    field<void*>(this, 8) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 4);
    return this;
}

}
