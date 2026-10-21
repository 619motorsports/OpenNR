#include "persistent_archive.h"
#include "runtime/rts.h"
#include "core/crt_startup.h"

namespace nr::physics {
volatile std::uint8_t persistent_tree_guard_00fa2956{};
volatile std::uint8_t persistent_tree_guard_00fa2955{};

void __cdecl persistent_tree_exit_00402c60() {}
void __cdecl persistent_tree_exit_00402c50() {}

void __fastcall free_persistent_first_tree_00402ad0(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    if (node == nullptr) return;
    auto* left = node->left;
    if (left != nullptr) free_persistent_first_tree_00402ad0(tree, nullptr, left);
    auto* right = node->right;
    node->left = nullptr;
    if (right != nullptr) free_persistent_first_tree_00402ad0(tree, nullptr, right);
    const auto guard = persistent_tree_guard_00fa2956;
    node->right = nullptr;
    if ((guard & 1u) == 0) {
        persistent_tree_guard_00fa2956 = guard | 1u;
        nr2003::core::register_exit_006c4f40(persistent_tree_exit_00402c60);
        const auto next_guard = persistent_tree_guard_00fa2956;
        if ((next_guard & 1u) == 0) {
            persistent_tree_guard_00fa2956 = next_guard | 1u;
            nr2003::core::register_exit_006c4f40(persistent_tree_exit_00402c60);
        }
    }
    ::_memFree(node);
    tree->field_00 = tree->field_00 - 1u;
}

void __fastcall free_persistent_second_tree_00402b60(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    if (node == nullptr) return;
    auto* left = node->left;
    if (left != nullptr) free_persistent_second_tree_00402b60(tree, nullptr, left);
    auto* right = node->right;
    node->left = nullptr;
    if (right != nullptr) free_persistent_second_tree_00402b60(tree, nullptr, right);
    const auto guard = persistent_tree_guard_00fa2955;
    node->right = nullptr;
    if ((guard & 1u) == 0) {
        persistent_tree_guard_00fa2955 = guard | 1u;
        nr2003::core::register_exit_006c4f40(persistent_tree_exit_00402c50);
        const auto next_guard = persistent_tree_guard_00fa2955;
        if ((next_guard & 1u) == 0) {
            persistent_tree_guard_00fa2955 = next_guard | 1u;
            nr2003::core::register_exit_006c4f40(persistent_tree_exit_00402c50);
        }
    }
    ::_memFree(node);
    tree->field_00 = tree->field_00 - 1u;
}
}
