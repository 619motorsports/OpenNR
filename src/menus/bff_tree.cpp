#include "bff_tree.h"

namespace nr2003::menus {

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 0045B2B0..0045B2C2. Read each left link once.
__declspec(noinline) ResourceNodeBase* __fastcall bff_minimum_0045b2b0(ResourceNodeBase* node) {
    auto* result = node;
    node = static_cast<volatile ResourceNodeBase*>(result)->left;
    while (node != nullptr) {
        result = node;
        node = static_cast<volatile ResourceNodeBase*>(result)->left;
    }
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 004712E0..004712F2. Read each left link once.
__declspec(noinline) ResourceNodeBase* __fastcall bff_minimum_004712e0(ResourceNodeBase* node) {
    auto* result = node;
    node = static_cast<volatile ResourceNodeBase*>(result)->left;
    while (node != nullptr) {
        result = node;
        node = static_cast<volatile ResourceNodeBase*>(result)->left;
    }
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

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
