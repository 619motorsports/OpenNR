#pragma once

#include "resource_manager.h"

namespace nr2003 {
namespace menus {

inline void rebalance_resource_node(ResourceTree& tree, ResourceNodeBase* node) {
    while (node->parent != &tree.sentinel && node->parent->color == 1) {
        ResourceNodeBase* parent = node->parent;
        ResourceNodeBase* grandparent = parent->parent;
        if (parent == grandparent->left) {
            ResourceNodeBase* uncle = grandparent->right;
            if (uncle != nullptr && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                node->parent->parent->color = 1;
                node = node->parent->parent;
            } else {
                if (node == parent->right) {
                    node = parent;
                    rotate_left_0045bad0(node);
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                rotate_right_0045bb10(node->parent->parent);
            }
        } else {
            ResourceNodeBase* uncle = grandparent->left;
            if (uncle != nullptr && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                node->parent->parent->color = 1;
                node = node->parent->parent;
            } else {
                if (node == parent->left) {
                    node = parent;
                    rotate_right_0045bb10(node);
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                rotate_left_0045bad0(node->parent->parent);
            }
        }
    }
    tree.sentinel.left->color = 0;
    ++tree.count;
}

}
}
