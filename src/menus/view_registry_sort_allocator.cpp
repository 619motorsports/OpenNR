#include "view_registry_sort.h"
#include "core/crt_startup.h"

namespace nr2003::menus {

void __cdecl cleanup_registry_sort_allocator_00611a50() {}

void* __cdecl registry_sort_allocator_00611a20() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(registry_sort_allocator_guard_00fae79d);
    auto flags = guard;
    if ((flags & 1u) == 0) {
        guard = flags | 1u;
        nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
    }
    return registry_sort_allocator_00fae780;
}

void __fastcall erase_registry_sort_node_00611990(RegistrySortTree* tree, void*, ResourceNodeBase* node) {
    struct Receivers { RegistrySortTree* tree; ResourceNodeBase* node; };
    volatile Receivers receivers{tree, node};
    auto* captured_tree = receivers.tree;
    auto* captured_node = receivers.node;
    if (!captured_node) return;
    auto* fields = static_cast<volatile ResourceNodeBase*>(captured_node);
    auto* left = fields->left;
    if (left) erase_registry_sort_node_00611990(captured_tree, nullptr, left);
    auto* right = fields->right;
    fields->left = nullptr;
    if (right) erase_registry_sort_node_00611990(captured_tree, nullptr, right);
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(registry_sort_allocator_guard_00fae79d);
    auto flags = guard;
    fields->right = nullptr;
    if ((flags & 1u) == 0) {
        guard = flags | 1u;
        nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
        flags = guard;
        if ((flags & 1u) == 0) {
            guard = flags | 1u;
            nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
        }
    }
    mem_free_005cfccc(captured_node);
    auto* state = static_cast<volatile RegistrySortTree*>(captured_tree);
    auto count = state->count;
    state->count = count - 1u;
}

}
