#include "view_registry_sort.h"

namespace nr2003::menus {

ResourceNodeBase** __fastcall insert_registry_sort_node_00611af0(RegistrySortTree* tree, void*, ResourceNodeBase** result, const RegistrySortKey* key) {
    RegistrySortTree* volatile captured_tree = tree;
    auto* allocator_state = static_cast<std::uint8_t*>(registry_sort_allocator_00611a20());
    auto* allocator = reinterpret_cast<ResourceNodeAllocator*>(allocator_state + 0x1C);
    auto* allocation = static_cast<RegistrySortNode*>(allocator->allocate_0045baa0(0x1C, 1, node_allocation_name_0073473c));
    if (!allocation) {
        auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
        *output = &captured_tree->sentinel;
        return output;
    }
    auto* node = &allocation->base;
    initialize_node_base_0045b1f0(node);
    auto* state = static_cast<volatile RegistrySortTree*>(captured_tree);
    auto* source = static_cast<const volatile RegistrySortKey*>(*reinterpret_cast<const RegistrySortKey* volatile*>(&key));
    auto* current = state->sentinel.left;
    auto* fields = static_cast<volatile RegistrySortNode*>(allocation);
    fields->key.resource = source->resource;
    fields->key.order = source->order;
    fields->key.sequence = source->sequence;
    auto* moving = static_cast<volatile ResourceNodeBase*>(node);
    auto* parent = &captured_tree->sentinel;
    bool left = true;
    while (current) {
        parent = current;
        auto* comparison_key = *reinterpret_cast<const RegistrySortKey* volatile*>(&key);
        auto* current_key = &static_cast<RegistrySortNode*>(static_cast<void*>(current))->key;
        left = registry_sort_less_00611d40(comparison_key, nullptr, current_key) != 0;
        auto* current_fields = static_cast<volatile ResourceNodeBase*>(current);
        current = left ? current_fields->left : current_fields->right;
    }
    auto* link = &fields->base.parent;
    *link = parent;
    auto* parent_fields = static_cast<volatile ResourceNodeBase*>(parent);
    if (left) parent_fields->left = node;
    else parent_fields->right = node;
    fields->base.color = 1;
    auto* sentinel = &captured_tree->sentinel;
    parent = *link;
    while (parent != sentinel) {
        parent = *link;
        parent_fields = static_cast<volatile ResourceNodeBase*>(parent);
        if (parent_fields->color != 1) break;
        auto* grandparent = static_cast<volatile ResourceNodeBase*>(parent_fields->parent);
        if (parent == grandparent->left) {
            auto* uncle = static_cast<volatile ResourceNodeBase*>(grandparent->right);
            if (uncle && uncle->color == 1) {
                parent_fields->color = 0;
                uncle->color = 0;
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* reloaded_grandparent = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                reloaded_grandparent->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                moving = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
            } else {
                if (moving == parent_fields->right) {
                    moving = parent_fields;
                    auto* pivot = static_cast<volatile ResourceNodeBase*>(moving->right);
                    moving->right = pivot->left;
                    auto* child = static_cast<volatile ResourceNodeBase*>(pivot->left);
                    if (child) child->parent = const_cast<ResourceNodeBase*>(moving);
                    pivot->parent = moving->parent;
                    link = &moving->parent;
                    auto* ancestor = static_cast<volatile ResourceNodeBase*>(*link);
                    if (moving == ancestor->left) ancestor->left = const_cast<ResourceNodeBase*>(pivot);
                    else ancestor->right = const_cast<ResourceNodeBase*>(pivot);
                    pivot->left = const_cast<ResourceNodeBase*>(moving);
                    *link = const_cast<ResourceNodeBase*>(pivot);
                }
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                reloaded_parent->color = 0;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                ancestor->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                auto* pivot = static_cast<volatile ResourceNodeBase*>(ancestor->left);
                ancestor->left = pivot->right;
                auto* child = static_cast<volatile ResourceNodeBase*>(pivot->right);
                if (child) child->parent = const_cast<ResourceNodeBase*>(ancestor);
                pivot->parent = ancestor->parent;
                auto* upper = static_cast<volatile ResourceNodeBase*>(ancestor->parent);
                if (ancestor == upper->left) upper->left = const_cast<ResourceNodeBase*>(pivot);
                else upper->right = const_cast<ResourceNodeBase*>(pivot);
                pivot->right = const_cast<ResourceNodeBase*>(ancestor);
                ancestor->parent = const_cast<ResourceNodeBase*>(pivot);
            }
        } else {
            auto* uncle = static_cast<volatile ResourceNodeBase*>(grandparent->left);
            if (uncle && uncle->color == 1) {
                parent_fields->color = 0;
                uncle->color = 0;
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* reloaded_grandparent = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                reloaded_grandparent->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                moving = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
            } else {
                if (moving == parent_fields->left) {
                    moving = parent_fields;
                    auto* pivot = static_cast<volatile ResourceNodeBase*>(moving->left);
                    moving->left = pivot->right;
                    auto* child = static_cast<volatile ResourceNodeBase*>(pivot->right);
                    if (child) child->parent = const_cast<ResourceNodeBase*>(moving);
                    pivot->parent = moving->parent;
                    link = &moving->parent;
                    auto* ancestor = static_cast<volatile ResourceNodeBase*>(*link);
                    if (moving == ancestor->left) ancestor->left = const_cast<ResourceNodeBase*>(pivot);
                    else ancestor->right = const_cast<ResourceNodeBase*>(pivot);
                    pivot->right = const_cast<ResourceNodeBase*>(moving);
                    *link = const_cast<ResourceNodeBase*>(pivot);
                }
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                reloaded_parent->color = 0;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                ancestor->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                auto* pivot = static_cast<volatile ResourceNodeBase*>(ancestor->right);
                ancestor->right = pivot->left;
                auto* child = static_cast<volatile ResourceNodeBase*>(pivot->left);
                if (child) child->parent = const_cast<ResourceNodeBase*>(ancestor);
                pivot->parent = ancestor->parent;
                auto* upper = static_cast<volatile ResourceNodeBase*>(ancestor->parent);
                if (ancestor == upper->left) upper->left = const_cast<ResourceNodeBase*>(pivot);
                else upper->right = const_cast<ResourceNodeBase*>(pivot);
                pivot->left = const_cast<ResourceNodeBase*>(ancestor);
                ancestor->parent = const_cast<ResourceNodeBase*>(pivot);
            }
        }
        parent = moving->parent;
        link = &moving->parent;
    }
    auto* root = static_cast<volatile ResourceNodeBase*>(state->sentinel.left);
    root->color = 0;
    auto count = state->count;
    state->count = count + 1u;
    auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
    *output = node;
    return output;
}

}
