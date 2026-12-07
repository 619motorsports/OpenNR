#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <cstring>

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {
extern "C" void __cdecl rendserv_noop_10004e10();
using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(volatile ExitCallback);

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
constexpr std::size_t pool_capacity = 1024;

#pragma pack(push, 1)
struct TreeLink {
    volatile std::uintptr_t color_or_next;
    TreeLink* volatile parent;
    TreeLink* volatile left;
    TreeLink* volatile right;
};

struct TreeNode {
    TreeLink link;
    void* volatile object;
};

struct Tree {
    volatile Word count;
    TreeLink end;
};

struct ObjectTrees {
    Tree primary;
    Tree secondary;
};
#pragma pack(pop)

struct PoolDescriptor {
    TreeLink* volatile head;
    TreeNode* volatile base;
    volatile Word bytes;
    volatile Word stride;
};

struct alignas(16) FixedNodePool {
    TreeNode nodes[pool_capacity];
    PoolDescriptor descriptor;
};

NR_ASSERT_LAYOUT_32((sizeof(TreeLink) == 0x10 && offsetof(TreeLink, parent) == 4 &&
              offsetof(TreeLink, left) == 8 && offsetof(TreeLink, right) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(TreeNode) == 0x14 && offsetof(TreeNode, object) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Tree) == 0x14 && offsetof(Tree, end) == 4 && offsetof(ObjectTrees, secondary) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(PoolDescriptor) == 0x10 && offsetof(PoolDescriptor, base) == 4 &&
              offsetof(PoolDescriptor, bytes) == 8 && offsetof(PoolDescriptor, stride) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(FixedNodePool, descriptor) == 0x5000 && sizeof(FixedNodePool) == 0x5010), "");

FixedNodePool pool_10052200;
FixedNodePool pool_10043180;
FixedNodePool pool_1004d1e0;
FixedNodePool pool_100481c0;
volatile Byte pool_guard_100521f1;
volatile Byte pool_guard_10043160;
volatile Byte pool_guard_1004d1d0;
volatile Byte pool_guard_100481ad;

Tree& tree_at(void* scene, std::size_t offset) {
    return *reinterpret_cast<Tree*>(static_cast<std::byte*>(scene) + offset);
}

ObjectTrees& object_trees(void* scene) {
    return *reinterpret_cast<ObjectTrees*>(static_cast<std::byte*>(scene) + 0x23f11);
}

void link_pool(FixedNodePool& pool) {
    auto& descriptor = pool.descriptor;
    descriptor.base = pool.nodes;
    descriptor.bytes = sizeof(pool.nodes);
    descriptor.stride = sizeof(TreeNode);
    for (std::size_t i = 0; i + 1 < pool_capacity; ++i)
        pool.nodes[i].link.color_or_next = reinterpret_cast<std::uintptr_t>(&pool.nodes[i + 1].link);
    pool.nodes[pool_capacity - 1].link.color_or_next = 0;
    descriptor.head = &pool.nodes[0].link;
}

// 10027710. The backing slots have static storage. Only word zero becomes the free link.
void ensure_pool(FixedNodePool& pool, volatile Byte& guard) {
    const Byte state = guard;
    if ((state & 1u) != 0) return;
    guard = state | 1u;
    link_pool(pool);
    rendserv_append_exit_10029169(rendserv_noop_10004e10);
}

// 10027590 ignores the size, count and name supplied by its callers.
TreeLink* take_node(FixedNodePool& pool, volatile Byte& guard) {
    ensure_pool(pool, guard);
    auto* const node = pool.descriptor.head;
    if (node) pool.descriptor.head = reinterpret_cast<TreeLink*>(node->color_or_next);
    return node;
}

void recycle_node(FixedNodePool& pool, volatile Byte& guard, TreeLink& node, bool publish_head_first) {
    ensure_pool(pool, guard);
    auto& head = pool.descriptor.head;
    const auto next = reinterpret_cast<std::uintptr_t>(head);
    if (publish_head_first) head = &node;
    node.color_or_next = next;
    if (!publish_head_first) head = &node;
}

std::uintptr_t object_key(const TreeLink& node) {
    return reinterpret_cast<std::uintptr_t>(reinterpret_cast<const TreeNode&>(node).object);
}

bool needs_secondary_tree(const void* object) {
    const std::byte* transform;
    std::memcpy(&transform, static_cast<const std::byte*>(object) + 0x440, sizeof(transform));
    return (*reinterpret_cast<const volatile Word*>(transform + 0x0c) & 0x20u) != 0;
}

// 10023B80 and 10023BC0. The embedded sentinel keeps the root in its left link.
void rotate_left(TreeLink* node) {
    auto* const pivot = node->right;
    auto* const child = pivot->left;
    node->right = child;
    if (child) child->parent = node;
    auto* const parent = node->parent;
    pivot->parent = parent;
    if (node == parent->left) parent->left = pivot;
    else parent->right = pivot;
    pivot->left = node;
    node->parent = pivot;
}

void rotate_right(TreeLink* node) {
    auto* const pivot = node->left;
    auto* const child = pivot->right;
    node->left = child;
    if (child) child->parent = node;
    auto* const parent = node->parent;
    pivot->parent = parent;
    if (node == parent->left) parent->left = pivot;
    else parent->right = pivot;
    pivot->right = node;
    node->parent = pivot;
}

// 100261EC and 10027041. Both entries perform the insert fixup in Rendserv, not through RTS.
void fix_insert(TreeLink& end, TreeLink* node) {
    auto* parent = node->parent;
    while (parent != &end && parent->color_or_next == 1) {
        auto* const grandparent = parent->parent;
        const bool left_side = parent == grandparent->left;
        auto* const uncle = left_side ? grandparent->right : grandparent->left;
        if (uncle && uncle->color_or_next == 1) {
            parent->color_or_next = 0;
            uncle->color_or_next = 0;
            grandparent->color_or_next = 1;
            node = grandparent;
        } else {
            if (left_side ? node == parent->right : node == parent->left) {
                node = parent;
                if (left_side) rotate_left(node);
                else rotate_right(node);
                parent = node->parent;
            }
            parent->color_or_next = 0;
            grandparent->color_or_next = 1;
            if (left_side) rotate_right(grandparent);
            else rotate_left(grandparent);
        }
        parent = node->parent;
    }
}

template<bool Secondary>
TreeLink* insert_node(Tree& tree, void* object) {
    auto* const node = take_node(pool_10052200, pool_guard_100521f1);
    if (!node) return nullptr;
    node->color_or_next = 0;
    node->parent = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    reinterpret_cast<TreeNode*>(node)->object = object;

    const auto key = reinterpret_cast<std::uintptr_t>(object);
    auto* parent = &tree.end;
    auto* next = tree.end.left;
    bool left = true;
    while (next) {
        parent = next;
        left = key < object_key(*next);
        next = left ? next->left : next->right;
    }
    node->parent = parent;
    if (left) parent->left = node;
    else parent->right = node;
    node->color_or_next = 1;
    fix_insert(tree.end, node);
    if constexpr (Secondary) tree.count = tree.count + 1;
    tree.end.left->color_or_next = 0;
    if constexpr (!Secondary) tree.count = tree.count + 1;
    return node;
}

TreeLink* find_node(const Tree& tree, const void* object) {
    const auto key = reinterpret_cast<std::uintptr_t>(object);
    TreeLink* bound = nullptr;
    auto* next = tree.end.left;
    while (next) {
        if (object_key(*next) < key) {
            next = next->right;
        } else {
            bound = next;
            next = next->left;
        }
    }
    return bound && key == object_key(*bound) ? bound : nullptr;
}

// 100263A7, 1002643D and 10027226. The native caller does not use the successor.
void erase_node(Tree& tree, TreeLink* node) {
    if (tree.count == 0) return;
    tree.count = tree.count - 1;
    reinterpret_cast<RBNodeBase*>(&tree.end)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    recycle_node(pool_10052200, pool_guard_100521f1, *node, false);
}

// 10027AB0, 10027BC0, 10027890 and 100279A0. A clear does not call Remove or release the key.
void clear_branch(Tree& tree, TreeLink& node, FixedNodePool& pool, volatile Byte& guard);

void clear_children(Tree& tree, TreeLink& node, FixedNodePool& pool, volatile Byte& guard) {
    if (auto* const left = node.left) clear_branch(tree, *left, pool, guard);
    auto* const right = node.right;
    node.left = nullptr;
    if (right) clear_branch(tree, *right, pool, guard);
    node.right = nullptr;
}

void clear_branch(Tree& tree, TreeLink& node, FixedNodePool& pool, volatile Byte& guard) {
    clear_children(tree, node, pool, guard);
    recycle_node(pool, guard, node, false);
    tree.count = tree.count - 1;
}

// 100275B0 and 10027660 clear the root before decrementing the last count.
void clear_tail_tree(Tree& tree, FixedNodePool& pool, volatile Byte& guard) {
    if (auto* const root = tree.end.left) {
        clear_children(tree, *root, pool, guard);
        recycle_node(pool, guard, *root, true);
        tree.end.left = nullptr;
        tree.count = tree.count - 1;
    } else {
        tree.end.left = nullptr;
    }
    tree.count = 0;
}

void clear_branch_tree(Tree& tree, FixedNodePool& pool, volatile Byte& guard) {
    if (auto* const root = tree.end.left) clear_branch(tree, *root, pool, guard);
    tree.end.left = nullptr;
    tree.count = 0;
}

} // namespace

extern "C" Word __fastcall rendserv_scene_insert_object_10026160(void* scene, void*, void* object) {
    auto& trees = object_trees(scene);
    auto* const primary = insert_node<false>(trees.primary, object);
    if (!primary) return 0;
    if (!needs_secondary_tree(object) || insert_node<true>(trees.secondary, object)) return 1;
    erase_node(trees.primary, primary);
    return 0;
}

extern "C" Word __fastcall rendserv_scene_remove_object_10026350(void* scene, void*, void* object) {
    auto& trees = object_trees(scene);
    auto* const primary = find_node(trees.primary, object);
    if (!primary) return 0;
    erase_node(trees.primary, primary);
    if (!needs_secondary_tree(object)) return 1;
    auto* const secondary = find_node(trees.secondary, object);
    if (!secondary) return 0;
    erase_node(trees.secondary, secondary);
    return 1;
}

extern "C" void __fastcall rendserv_clear_scene_tail_pooled_trees_10025790(void* scene) {
    clear_tail_tree(tree_at(scene, 0x24016), pool_100481c0, pool_guard_100481ad);
    clear_tail_tree(tree_at(scene, 0x24002), pool_100481c0, pool_guard_100481ad);
    clear_tail_tree(tree_at(scene, 0x23fee), pool_1004d1e0, pool_guard_1004d1d0);
    clear_tail_tree(tree_at(scene, 0x23fda), pool_1004d1e0, pool_guard_1004d1d0);
    clear_branch_tree(tree_at(scene, 0x23fc6), pool_10043180, pool_guard_10043160);
    clear_branch_tree(tree_at(scene, 0x23fb2), pool_10043180, pool_guard_10043160);
}

extern "C" void __fastcall rendserv_clear_scene_early_pooled_trees_10025790(void* scene) {
    auto& trees = object_trees(scene);
    clear_branch_tree(trees.secondary, pool_10052200, pool_guard_100521f1);
    // 100277E0 returns the primary root with its head store before its free-link store.
    if (auto* const root = trees.primary.end.left) {
        clear_children(trees.primary, *root, pool_10052200, pool_guard_100521f1);
        recycle_node(pool_10052200, pool_guard_100521f1, *root, true);
        trees.primary.count = trees.primary.count - 1;
    }
    trees.primary.end.left = nullptr;
    trees.primary.count = 0;
}

} // namespace nr::graphics
