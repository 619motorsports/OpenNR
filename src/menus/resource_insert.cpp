#include "resource_manager.h"
#include "resource_balance.h"

namespace nr2003 {
namespace menus {

void* __cdecl pointer_node_allocator_006132f0();
void* __cdecl name_node_allocator_00613320();
extern const char node_allocation_name_0073473c[];

void __thiscall ResourceTree::insert_pointer_00612cc0(ResourceNodeBase** result, const ResourceKey* key) {
    auto* allocator = reinterpret_cast<ResourceNodeAllocator*>(
        static_cast<std::uint8_t*>(pointer_node_allocator_006132f0()) + 0x18);
    auto* node = static_cast<ResourceNode*>(allocator->allocate_0045baa0(0x18, 1, node_allocation_name_0073473c));
    if (node == nullptr) {
        *result = &sentinel;
        return;
    }
    initialize_node_base_0045b1f0(&node->base);
    node->key.copy_00613230(key);
    ResourceNodeBase* node_parent = &sentinel;
    bool left = true;
    for (ResourceNodeBase* current = sentinel.left; current != nullptr;) {
        node_parent = current;
        left = reinterpret_cast<std::uintptr_t>(key->resource) <
            reinterpret_cast<std::uintptr_t>(reinterpret_cast<ResourceNode*>(current)->key.resource);
        current = left ? current->left : current->right;
    }
    node->base.parent = node_parent;
    if (left) node_parent->left = &node->base;
    else node_parent->right = &node->base;
    node->base.color = 1;
    rebalance_resource_node(*this, &node->base);
    *result = &node->base;
}

void __thiscall ResourceTree::insert_name_00612ef0(ResourceNodeBase** result, const ResourceKey* key) {
    auto* allocator = reinterpret_cast<ResourceNodeAllocator*>(
        static_cast<std::uint8_t*>(name_node_allocator_00613320()) + 0x18);
    auto* node = static_cast<ResourceNode*>(allocator->allocate_0045baa0(0x18, 1, node_allocation_name_0073473c));
    if (node == nullptr) {
        *result = &sentinel;
        return;
    }
    initialize_node_base_0045b1f0(&node->base);
    node->key.copy_00613290(key);
    ResourceNodeBase* node_parent = &sentinel;
    bool left = true;
    for (ResourceNodeBase* current = sentinel.left; current != nullptr;) {
        node_parent = current;
        left = const_cast<ResourceKey*>(key)->less_00612c10(&reinterpret_cast<ResourceNode*>(current)->key);
        current = left ? current->left : current->right;
    }
    node->base.parent = node_parent;
    if (left) node_parent->left = &node->base;
    else node_parent->right = &node->base;
    node->base.color = 1;
    rebalance_resource_node(*this, &node->base);
    *result = &node->base;
}

}
}
