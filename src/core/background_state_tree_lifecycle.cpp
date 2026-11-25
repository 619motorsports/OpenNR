#include "background_state_tree_lifecycle.h"
#include "crt_startup.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
template<class T> volatile T& field(void* base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
}

// Main 0059D4B0 and 0059D4C0: distinct native one-byte callbacks.
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl background_tree_exit_0059d4b0() {}
__declspec(noinline) void __cdecl background_tree_exit_0059d4c0() {}
#pragma optimize("", off)

// Main 0059D450, 41 bytes.
void* __cdecl background_tree_pool_0059d450() {
    const auto guard = background_tree_guard_00fa9bd6;
    if ((guard & 1u) == 0) {
        background_tree_guard_00fa9bd6 = guard | 1u;
        register_exit_006c4f40(background_tree_exit_0059d4c0);
    }
    return background_tree_pool_00fa9bc0;
}

// Main 0059D480, 41 bytes.
void* __cdecl background_tree_pool_0059d480() {
    const auto guard = background_tree_guard_00fa9bd5;
    if ((guard & 1u) == 0) {
        background_tree_guard_00fa9bd5 = guard | 1u;
        register_exit_006c4f40(background_tree_exit_0059d4b0);
    }
    return background_tree_pool_00fa9ba0;
}

// Main 0059D4D0, 139 bytes. Capture the right child before clearing the left.
void __thiscall BackgroundTreeLifecycle::destroy_0059d4d0(void* argument) {
    void* volatile node = argument;
    if (node == nullptr) return;
    auto* left = field<void*>(node, 8);
    if (left != nullptr) destroy_0059d4d0(left);
    auto* right = field<void*>(node, 12);
    field<std::uint32_t>(node, 8) = 0;
    if (right != nullptr) destroy_0059d4d0(right);
    field<std::uint32_t>(node, 12) = 0;
    const auto first = background_tree_guard_00fa9bd6;
    if ((first & 1u) == 0) {
        background_tree_guard_00fa9bd6 = first | 1u;
        register_exit_006c4f40(background_tree_exit_0059d4c0);
        const auto second = background_tree_guard_00fa9bd6;
        if ((second & 1u) == 0) {
            background_tree_guard_00fa9bd6 = second | 1u;
            register_exit_006c4f40(background_tree_exit_0059d4c0);
        }
    }
    memory_free_005cfccc(node);
    field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}

// Main 0059D560, 139 bytes.
void __thiscall BackgroundTreeLifecycle::destroy_0059d560(void* argument) {
    void* volatile node = argument;
    if (node == nullptr) return;
    auto* left = field<void*>(node, 8);
    if (left != nullptr) destroy_0059d560(left);
    auto* right = field<void*>(node, 12);
    field<std::uint32_t>(node, 8) = 0;
    if (right != nullptr) destroy_0059d560(right);
    field<std::uint32_t>(node, 12) = 0;
    const auto first = background_tree_guard_00fa9bd5;
    if ((first & 1u) == 0) {
        background_tree_guard_00fa9bd5 = first | 1u;
        register_exit_006c4f40(background_tree_exit_0059d4b0);
        const auto second = background_tree_guard_00fa9bd5;
        if ((second & 1u) == 0) {
            background_tree_guard_00fa9bd5 = second | 1u;
            register_exit_006c4f40(background_tree_exit_0059d4b0);
        }
    }
    memory_free_005cfccc(node);
    field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}

// Main 0059B6D0, 199 bytes. The second tree is read after the first tree is freed.
void __thiscall BackgroundStateReleaseView::release_contents_0059b6d0() {
    auto* second = reinterpret_cast<std::uint8_t*>(this) + 0x23;
    auto* root = field<void*>(second, 12);
    if (root != nullptr) {
        auto* left = field<void*>(root, 8);
        if (left != nullptr) reinterpret_cast<BackgroundTreeLifecycle*>(second)->destroy_0059d560(left);
        auto* right = field<void*>(root, 12);
        field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) reinterpret_cast<BackgroundTreeLifecycle*>(second)->destroy_0059d560(right);
        field<std::uint32_t>(root, 12) = 0;
        background_tree_pool_0059d480();
        background_tree_pool_0059d480();
        memory_free_005cfccc(root);
        const auto count = field<std::uint32_t>(second, 0) - 1u;
        field<std::uint32_t>(second, 12) = 0;
        field<std::uint32_t>(second, 0) = count;
    }
    auto* first = reinterpret_cast<std::uint8_t*>(this) + 0x0F;
    field<std::uint32_t>(second, 12) = 0;
    field<std::uint32_t>(second, 0) = 0;
    root = field<void*>(first, 12);
    if (root != nullptr) {
        auto* left = field<void*>(root, 8);
        if (left != nullptr) reinterpret_cast<BackgroundTreeLifecycle*>(first)->destroy_0059d4d0(left);
        auto* right = field<void*>(root, 12);
        field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) reinterpret_cast<BackgroundTreeLifecycle*>(first)->destroy_0059d4d0(right);
        field<std::uint32_t>(root, 12) = 0;
        background_tree_pool_0059d450();
        const auto guard = background_tree_guard_00fa9bd6;
        if ((guard & 1u) == 0) {
            background_tree_guard_00fa9bd6 = guard | 1u;
            register_exit_006c4f40(background_tree_exit_0059d4c0);
        }
        memory_free_005cfccc(root);
        const auto count = field<std::uint32_t>(first, 0) - 1u;
        field<std::uint32_t>(first, 12) = 0;
        field<std::uint32_t>(first, 0) = count;
    }
    field<std::uint32_t>(first, 12) = 0;
    field<std::uint32_t>(first, 0) = 0;
}

namespace {
struct SceneEffectNode {
    std::uint32_t color;
    SceneEffectNode* volatile parent;
    SceneEffectNode* volatile left;
    SceneEffectNode* volatile right;
    void* volatile effect;
};
struct SceneEffectTree {
    volatile std::uint32_t count;
    SceneEffectNode head;
};
static_assert(sizeof(SceneEffectTree) == 0x18 && offsetof(SceneEffectNode, effect) == 0x10);

// 005AEB20 is the stock one-byte return registered by 005AEAF0.
__declspec(noinline) void __cdecl finish_scene_effect_allocator_005aeb20() {}

SceneEffectNode* first_effect_node(SceneEffectNode* node) {
    while (auto* const child = node->left) node = child;
    return node;
}

SceneEffectNode* next_effect_node(SceneEffectNode* node) {
    if (auto* const right = node->right) return first_effect_node(right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

// 005AEA60 visits left, then right, then frees the node.
void free_effect_nodes(SceneEffectTree& tree, SceneEffectNode* node) {
    if (auto* const left = node->left) free_effect_nodes(tree, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) free_effect_nodes(tree, right);
    node->right = nullptr;

    volatile auto& guard = main_zero_state_00761000[0xfa8d75 - 0x761000];
    for (unsigned check = 0; check != 2; ++check) {
        const auto flags = guard;
        if (flags & 1u) break;
        guard = flags | 1u;
        register_exit_006c4f40(finish_scene_effect_allocator_005aeb20);
    }
    memory_free_005cfccc(node);
    --tree.count;
}
}

// 005AE210 releases effects in key order before freeing the current tree.
void __cdecl release_scene_effect_tree_005ae210() {
    auto& tree = *reinterpret_cast<SceneEffectTree*>(main_zero_state_00761000 + (0xe7b670 - 0x761000));
    auto* root = tree.head.left;
    if (root) {
        auto* const head = &tree.head;
        for (auto* node = first_effect_node(root); node != head; node = next_effect_node(node)) {
            if (auto* const effect = node->effect) {
                using Delete = void (__thiscall*)(void*, std::uint32_t);
                reinterpret_cast<Delete>((*static_cast<void***>(effect))[0])(effect, 1);
                root = tree.head.left;
            }
        }
        if (root) free_effect_nodes(tree, root);
    }
    tree.head.left = nullptr;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
