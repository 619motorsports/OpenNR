#include "view_registry_sort.h"

namespace nr2003::menus {

std::uint8_t __fastcall registry_sort_less_00611d40(const RegistrySortKey* key, void*, const RegistrySortKey* other) {
    auto* fields = static_cast<const volatile RegistrySortKey*>(key);
    auto* target = static_cast<const volatile RegistrySortKey*>(other);
    auto order = fields->order;
    auto other_order = target->order;
    if (order < other_order) return 1;
    if (order > other_order) return 0;
    auto sequence = fields->sequence;
    auto other_sequence = target->sequence;
    if (sequence < other_sequence) return 1;
    if (sequence > other_sequence) return 0;
    auto resource = reinterpret_cast<std::uintptr_t>(fields->resource);
    auto other_resource = reinterpret_cast<std::uintptr_t>(target->resource);
    return resource < other_resource;
}

ResourceNodeBase** __fastcall find_registry_sort_node_00611a60(RegistrySortTree* tree, void*, ResourceNodeBase** result, const RegistrySortKey* key) {
    auto* state = static_cast<volatile RegistrySortTree*>(tree);
    auto* current = state->sentinel.left;
    ResourceNodeBase* candidate = nullptr;
    if (current) {
        auto* target = static_cast<const volatile RegistrySortKey*>(key);
        auto order = target->order;
        do {
            auto* fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(current));
            auto current_order = fields->key.order;
            bool less = current_order < order;
            if (current_order == order) {
                auto sequence = fields->key.sequence;
                auto other_sequence = target->sequence;
                less = sequence < other_sequence;
                if (sequence == other_sequence) {
                    auto resource = reinterpret_cast<std::uintptr_t>(fields->key.resource);
                    auto other_resource = reinterpret_cast<std::uintptr_t>(target->resource);
                    less = resource < other_resource;
                }
            }
            if (less) current = fields->base.right;
            else {
                candidate = current;
                current = fields->base.left;
            }
        } while (current);
        if (candidate) {
            auto* fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(candidate));
            auto current_order = fields->key.order;
            bool less = order < current_order;
            if (order == current_order) {
                auto sequence = target->sequence;
                auto other_sequence = fields->key.sequence;
                less = sequence < other_sequence;
                if (sequence == other_sequence) {
                    auto resource = reinterpret_cast<std::uintptr_t>(target->resource);
                    auto other_resource = reinterpret_cast<std::uintptr_t>(fields->key.resource);
                    less = resource < other_resource;
                }
            }
            if (!less) {
                auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
                *output = candidate;
                return output;
            }
        }
    }
    auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
    *output = &tree->sentinel;
    return output;
}

}
