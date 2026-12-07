#pragma once
#include "../platform/msvc_alias.h"

#include "view_registry_update.h"
#include "resource_manager.h"

namespace nr2003::menus {

struct RegistrySortKey {
    void* resource;
    std::uint32_t order, sequence;
};
struct RegistrySortNode {
    ResourceNodeBase base;
    RegistrySortKey key;
};
struct RegistrySortTree {
    std::uint32_t count;
    ResourceNodeBase sentinel;
};
struct RegistrySortFrame {
    RegistrySortTree tree;
    void* return_address;
};
NR_ASSERT_LAYOUT_32((sizeof(RegistrySortKey) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RegistrySortNode) == 28), "");
NR_ASSERT_LAYOUT_32((sizeof(RegistrySortTree) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(RegistrySortNode, key) == 16), "");
NR_ASSERT_LAYOUT_32((sizeof(RegistrySortFrame) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(RegistrySortFrame, return_address) == 20), "");

extern std::uint8_t registry_sort_allocator_00fae780[];
extern std::uint8_t registry_sort_allocator_guard_00fae79d[];
extern std::uint32_t registry_sort_sequence_00f72904[];
void __cdecl cleanup_registry_sort_allocator_00611a50();
void* __cdecl registry_sort_allocator_00611a20();
std::uint8_t __fastcall registry_sort_less_00611d40(const RegistrySortKey*, void*, const RegistrySortKey*);
ResourceNodeBase** __fastcall find_registry_sort_node_00611a60(RegistrySortTree*, void*, ResourceNodeBase**, const RegistrySortKey*);
ResourceNodeBase** __fastcall insert_registry_sort_node_00611af0(RegistrySortTree*, void*, ResourceNodeBase**, const RegistrySortKey*);
void __fastcall erase_registry_sort_node_00611990(RegistrySortTree*, void*, ResourceNodeBase*);

}
