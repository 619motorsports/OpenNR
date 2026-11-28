#include "resource_manager.h"

#include <utility>

namespace nr2003 {
namespace menus {

void __thiscall ResourceNodeBase::delete_fixup_10012870(ResourceNodeBase* node) {
    while (node->parent != this && node->color == 0) {
        ResourceNodeBase* node_parent = node->parent;
        if (node == node_parent->left) {
            ResourceNodeBase* sibling = node_parent->right;
            if (sibling->color == 1) {
                sibling->color = 0;
                node_parent->color = 1;
                rotate_left_0045bad0(node_parent);
                sibling = node_parent->right;
            }
            if ((sibling->left != nullptr && sibling->left->color != 0) ||
                (sibling->right != nullptr && sibling->right->color != 0)) {
                if (sibling->right == nullptr || sibling->right->color == 0) {
                    sibling->left->color = 0;
                    sibling->color = 1;
                    rotate_right_0045bb10(sibling);
                    sibling = node->parent->right;
                }
                node_parent = node->parent;
                sibling->color = node_parent->color;
                node_parent->color = 0;
                if (sibling->right != nullptr) sibling->right->color = 0;
                rotate_left_0045bad0(node_parent);
                node->color = 0;
                return;
            }
            sibling->color = 1;
        } else {
            ResourceNodeBase* sibling = node_parent->left;
            if (sibling->color == 1) {
                sibling->color = 0;
                node_parent->color = 1;
                rotate_right_0045bb10(node_parent);
                sibling = node_parent->left;
            }
            if ((sibling->right != nullptr && sibling->right->color != 0) ||
                (sibling->left != nullptr && sibling->left->color != 0)) {
                if (sibling->left == nullptr || sibling->left->color == 0) {
                    sibling->right->color = 0;
                    sibling->color = 1;
                    rotate_left_0045bad0(sibling);
                    sibling = node->parent->left;
                }
                node_parent = node->parent;
                sibling->color = node_parent->color;
                node_parent->color = 0;
                if (sibling->left != nullptr) sibling->left->color = 0;
                rotate_right_0045bb10(node_parent);
                node->color = 0;
                return;
            }
            sibling->color = 1;
        }
        node = node_parent;
    }
    node->color = 0;
}

// RTS 10012AF0. Main 005CFE04 is its import thunk.
void __thiscall ResourceNodeBase::remove_10012af0(ResourceNodeBase* node) {
    ResourceNodeBase dummy{};
    ResourceNodeBase* removed = node;
    ResourceNodeBase* child = node->left;
    if (child == nullptr) {
        child = node->right;
        if (child == nullptr) child = &dummy;
    } else if (node->right != nullptr) {
        removed = successor_100024c0(node);
        child = removed->right;
        if (child == nullptr) child = &dummy;
        if (removed != node) {
            removed->left = node->left;
            if (node->left != nullptr) node->left->parent = removed;
            if (removed == node->right) {
                child->parent = removed;
            } else {
                child->parent = removed->parent;
                removed->parent->left = child;
                removed->right = node->right;
                node->right->parent = removed;
            }
            if (node->parent->left == node) node->parent->left = removed;
            else node->parent->right = removed;
            removed->parent = node->parent;
            std::swap(removed->color, node->color);
            if (node->color == 0) delete_fixup_10012870(child);
            if (child == &dummy) {
                if (child->parent->left == child) child->parent->left = nullptr;
                else if (child->parent->right == child) child->parent->right = nullptr;
            }
            return;
        }
    }
    child->parent = removed->parent;
    if (node->parent->left == node) node->parent->left = child;
    else node->parent->right = child;
    if (removed->color == 0) delete_fixup_10012870(child);
    if (child == &dummy) {
        if (child->parent->left == child) child->parent->left = nullptr;
        else if (child->parent->right == child) child->parent->right = nullptr;
    }
}

}
}
