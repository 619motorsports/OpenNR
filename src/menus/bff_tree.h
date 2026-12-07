#pragma once
#include "../platform/msvc_alias.h"

#include "resource_objects.h"

namespace nr2003::menus {

struct BffNode {
    ResourceNodeBase base;
    std::uint8_t unknown_10[0x14];
    void* allocation;
    std::uint32_t unknown_28;
};

NR_ASSERT_LAYOUT_32((sizeof(BffNode) == 0x2C), "");
NR_ASSERT_LAYOUT_32((offsetof(BffNode, allocation) == 0x24), "");

ResourceNodeBase* __fastcall bff_minimum_0045b2b0(ResourceNodeBase* node);
ResourceNodeBase* __fastcall bff_minimum_004712e0(ResourceNodeBase* node);
ResourceNodeBase* __fastcall bff_successor_0045b280(ResourceNodeBase* node);
ResourceNodeBase** __fastcall bff_end_005fab70(ResourceTree* tree, void*, ResourceNodeBase** result);
void __fastcall clear_bff_nodes_005fabd0(ResourceTree* tree, void*, ResourceNodeBase* node);
void check_bff_tree();

}
