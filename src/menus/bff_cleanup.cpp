#include "bff_tree.h"
#include "runtime/rts.h"
#include "core/crt_startup.h"

namespace nr2003::menus {

using nr2003::core::register_exit_006c4f40;
extern std::uint8_t bff_allocator_state_00fae8e0[0x2E];

// The original cleanup body contains only RET.
void __cdecl cleanup_bff_allocator_005face0() {}

void* __cdecl bff_allocator_005facb0() {
    auto& guard = bff_allocator_state_00fae8e0[0x2D];
    if ((guard & 1u) == 0) {
        guard |= 1u;
        register_exit_006c4f40(cleanup_bff_allocator_005face0);
    }
    return bff_allocator_state_00fae8e0;
}

void __fastcall clear_bff_nodes_005fabd0(ResourceTree* tree, void*, ResourceNodeBase* node) {
    if (node == nullptr) return;
    if (node->left != nullptr) clear_bff_nodes_005fabd0(tree, nullptr, node->left);
    node->left = nullptr;
    if (node->right != nullptr) clear_bff_nodes_005fabd0(tree, nullptr, node->right);
    node->right = nullptr;
    auto& guard = bff_allocator_state_00fae8e0[0x2D];
    if ((guard & 1u) == 0) {
        guard |= 1u;
        register_exit_006c4f40(cleanup_bff_allocator_005face0);
        if ((guard & 1u) == 0) {
            guard |= 1u;
            register_exit_006c4f40(cleanup_bff_allocator_005face0);
        }
    }
    ::_memFree(node);
    --tree->count;
}

void __fastcall dispose_bff_005fa0c0(BffResource* object) {
    object->base.table = bff_resource_table_006f8d98;
    auto& tree = object->tree;
    ResourceNodeBase* node;
    if (tree.sentinel.left == nullptr) bff_end_005fab70(&tree, nullptr, &node);
    else node = bff_minimum_0045b2b0(tree.sentinel.left);
    while (node != &tree.sentinel) {
        auto* allocation = reinterpret_cast<BffNode*>(node)->allocation;
        if (allocation != nullptr) ::_memFree(allocation);
        if (node->right != nullptr) node = bff_minimum_004712e0(node->right);
        else {
            auto* parent = node->parent;
            while (node == parent->right) {
                node = parent;
                parent = parent->parent;
            }
            node = parent;
        }
    }
    if (object->bitmap != nullptr) {
        using Release = void (__thiscall*)(void*);
        auto** table = *static_cast<void***>(object->bitmap);
        reinterpret_cast<Release>(table[1])(object->bitmap);
        object->bitmap = nullptr;
    }
    if (tree.sentinel.left != nullptr) {
        clear_bff_nodes_005fabd0(&tree, nullptr, tree.sentinel.left);
        tree.sentinel.left = nullptr;
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
    object->base.table = base_resource_table_006f8da4;
}

}
