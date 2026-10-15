#include "view_registry_sort.h"
#include "bff_tree.h"
#include <intrin.h>

namespace nr2003::menus {

void __fastcall sort_registry_resources_006115e0(ViewRegistry* registry, void*, void*) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    auto count = fields->resource_count;
    RegistrySortFrame frame;
    frame.return_address = _ReturnAddress();
    auto& tree = frame.tree;
    auto* state = static_cast<volatile RegistrySortTree*>(&tree);
    state->count = 0;
    state->sentinel.color = 0;
    state->sentinel.left = nullptr;
    state->sentinel.right = nullptr;
    state->sentinel.parent = &tree.sentinel;
    auto& sequence = *reinterpret_cast<volatile std::uint32_t*>(registry_sort_sequence_00f72904);
    sequence = 0;
    ResourceNodeBase* current;
    ResourceNodeBase* root;
    if (count > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
        auto remaining = count;
        do {
            auto* resource = *reinterpret_cast<void* volatile*>(cursor);
            using Order = std::uint32_t(__fastcall*)(void*);
            auto order = registry_resource_method<Order>(resource, 4)(resource);
            auto next = sequence;
            ++next;
            sequence = next;
            RegistrySortKey key{resource, order, next};
            ResourceNodeBase* found;
            find_registry_sort_node_00611a60(&tree, nullptr, &found, &key);
            if (found == &tree.sentinel) {
                ResourceNodeBase* inserted;
                auto* result = insert_registry_sort_node_00611af0(&tree, nullptr, &inserted, &key);
                found = *result;
            }
            cursor += 4;
            --remaining;
        } while (remaining != 0);
        root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
        if (root) {
            current = bff_minimum_0045b2b0(root);
            root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
        } else current = &tree.sentinel;
    } else {
        current = &tree.sentinel;
        root = nullptr;
    }
    std::uint32_t index = 0;
    if (count > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
        do {
            auto* current_fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(current));
            auto* resource = current == &tree.sentinel ? frame.return_address : current_fields->key.resource;
            ++index;
            *reinterpret_cast<void* volatile*>(cursor) = resource;
            auto* right = current_fields->base.right;
            cursor += 4;
            if (right) {
                current = bff_minimum_004712e0(right);
                root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
            } else {
                auto* parent = current_fields->base.parent;
                while (current == static_cast<volatile ResourceNodeBase*>(parent)->right) {
                    current = parent;
                    parent = static_cast<volatile ResourceNodeBase*>(parent)->parent;
                }
                current = parent;
            }
        } while (static_cast<std::int32_t>(index) < fields->resource_count);
    }
    if (root) {
        auto* root_fields = static_cast<volatile ResourceNodeBase*>(root);
        auto* left = root_fields->left;
        if (left) erase_registry_sort_node_00611990(&tree, nullptr, left);
        auto* right = root_fields->right;
        root_fields->left = nullptr;
        if (right) erase_registry_sort_node_00611990(&tree, nullptr, right);
        root_fields->right = nullptr;
        registry_sort_allocator_00611a20();
        registry_sort_allocator_00611a20();
        mem_free_005cfccc(root);
    }
}

}
