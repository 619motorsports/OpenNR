#include "bff_tree.h"

namespace nr2003::menus {

ResourceNodeBase* __fastcall bff_minimum_0045b2b0(ResourceNodeBase* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

ResourceNodeBase* __fastcall bff_minimum_004712e0(ResourceNodeBase* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

ResourceNodeBase* __fastcall bff_successor_0045b280(ResourceNodeBase* node) {
    if (node->right != nullptr) {
        node = node->right;
        while (node->left != nullptr) node = node->left;
        return node;
    }
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

ResourceNodeBase** __fastcall bff_end_005fab70(ResourceTree* tree, void*, ResourceNodeBase** result) {
    *result = &tree->sentinel;
    return result;
}

}
