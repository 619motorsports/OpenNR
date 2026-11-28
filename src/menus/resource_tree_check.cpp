#include "resource_manager.h"
#include "resource_balance.h"

#include <array>
#include <cassert>

namespace nr2003 {
namespace menus {

static std::int32_t check_subtree(ResourceNodeBase* node, ResourceNodeBase* parent,
                                ResourceNodeBase* first, std::int32_t minimum,
                                std::int32_t maximum, std::size_t& visited) {
    if (node == nullptr) return 1;
    assert(node->parent == parent);
    const auto index = node - first;
    assert(index > minimum && index < maximum);
    assert(node->color <= 1);
    if (node->color == 1) {
        assert(node->left == nullptr || node->left->color == 0);
        assert(node->right == nullptr || node->right->color == 0);
    }
    ++visited;
    const auto left = check_subtree(node->left, node, first, minimum, static_cast<std::int32_t>(index), visited);
    const auto right = check_subtree(node->right, node, first, static_cast<std::int32_t>(index), maximum, visited);
    assert(left == right);
    return left + (node->color == 0 ? 1 : 0);
}

void check_resource_tree() {
    for (bool left_child : {false, true}) {
        ResourceNodeBase parent{};
        ResourceNodeBase root{};
        ResourceNodeBase child{};
        ResourceNodeBase middle{};
        root.parent = &parent;
        root.right = &child;
        child.parent = &root;
        child.left = &middle;
        middle.parent = &child;
        if (left_child) parent.left = &root;
        else parent.right = &root;
        rotate_left_0045bad0(&root);
        assert((left_child ? parent.left : parent.right) == &child);
        assert(child.parent == &parent && child.left == &root);
        assert(root.parent == &child && root.right == &middle && middle.parent == &root);
        rotate_right_0045bb10(&child);
        assert((left_child ? parent.left : parent.right) == &root);
        assert(root.parent == &parent && root.right == &child);
        assert(child.parent == &root && child.left == &middle && middle.parent == &child);
    }

    ResourceNodeBase sentinel{};
    sentinel.parent = &sentinel;
    std::array<ResourceNodeBase, 7> nodes{};
    sentinel.left = &nodes[3];
    nodes[3].parent = &sentinel;
    nodes[3].left = &nodes[1];
    nodes[3].right = &nodes[5];
    for (std::size_t i : {1u, 5u}) {
        nodes[i].parent = &nodes[3];
        nodes[i].left = &nodes[i - 1];
        nodes[i].right = &nodes[i + 1];
        nodes[i - 1].parent = nodes[i + 1].parent = &nodes[i];
    }
    for (std::size_t i = 0; i < 6; ++i) assert(successor_100024c0(&nodes[i]) == &nodes[i + 1]);
    assert(successor_100024c0(&nodes[6]) == &sentinel);
    std::size_t remaining = nodes.size();
    for (std::size_t i : {3u, 0u, 6u, 2u, 5u, 1u, 4u}) {
        sentinel.remove_10012af0(&nodes[i]);
        --remaining;
        std::size_t visited = 0;
        assert(sentinel.left == nullptr || sentinel.left->color == 0);
        check_subtree(sentinel.left, &sentinel, nodes.data(), -1, 7, visited);
        assert(visited == remaining);
        assert(sentinel.parent == &sentinel && sentinel.right == nullptr);
    }
    assert(sentinel.left == nullptr);

    ResourceTree tree{};
    tree.sentinel.parent = &tree.sentinel;
    nodes = {};
    for (std::size_t i : {0u, 2u, 1u, 4u, 6u, 5u, 3u}) {
        ResourceNodeBase* parent = &tree.sentinel;
        ResourceNodeBase** slot = &tree.sentinel.left;
        while (*slot != nullptr) {
            parent = *slot;
            slot = &((nodes.data() + i < parent) ? parent->left : parent->right);
        }
        nodes[i].parent = parent;
        nodes[i].color = 1;
        *slot = &nodes[i];
        rebalance_resource_node(tree, &nodes[i]);
        std::size_t visited = 0;
        check_subtree(tree.sentinel.left, &tree.sentinel, nodes.data(), -1, 7, visited);
        assert(visited == tree.count && tree.sentinel.left->color == 0);
    }
    for (std::size_t i : {1u, 5u, 3u, 0u, 6u, 2u, 4u}) {
        tree.sentinel.remove_10012af0(&nodes[i]);
        --tree.count;
        std::size_t visited = 0;
        check_subtree(tree.sentinel.left, &tree.sentinel, nodes.data(), -1, 7, visited);
        assert(visited == tree.count);
        assert(tree.sentinel.left == nullptr || tree.sentinel.left->color == 0);
    }
}

}
}
