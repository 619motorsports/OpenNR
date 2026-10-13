#include "resource_manager.h"

namespace nr2003 {
namespace menus {

void __fastcall rotate_left_0045bad0(ResourceNodeBase* node) {
    ResourceNodeBase* child = node->right;
    node->right = child->left;
    if (child->left != nullptr) child->left->parent = node;
    child->parent = node->parent;
    if (node == node->parent->left) node->parent->left = child;
    else node->parent->right = child;
    child->left = node;
    node->parent = child;
}

void __fastcall rotate_right_0045bb10(ResourceNodeBase* node) {
    ResourceNodeBase* child = node->left;
    node->left = child->right;
    if (child->right != nullptr) child->right->parent = node;
    child->parent = node->parent;
    if (node == node->parent->left) node->parent->left = child;
    else node->parent->right = child;
    child->right = node;
    node->parent = child;
}

ResourceNodeBase* __fastcall successor_100024c0(ResourceNodeBase* node) {
    if (node->right != nullptr) {
        node = node->right;
        while (node->left != nullptr) node = node->left;
        return node;
    }
    ResourceNodeBase* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

}
}
