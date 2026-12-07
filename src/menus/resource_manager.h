#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace menus {

struct Resource {
    void** table;
    std::uint32_t references;
    std::uint32_t type;
};

struct ResourceKey {
    char* name;
    Resource* resource;

    ResourceKey* __thiscall initialize_00612ae0(const char* source, Resource* object);
    ResourceKey* __thiscall initialize_00612b50(const char* source, Resource* object);
    ResourceKey* __thiscall initialize_00612bb0(const char* source, Resource* object);
    ResourceKey* __thiscall copy_00613230(const ResourceKey* source);
    ResourceKey* __thiscall copy_00613290(const ResourceKey* source);
    void __thiscall dispose_00612b40();
    bool __thiscall less_00612c10(const ResourceKey* other);
};

struct ResourceNodeBase {
    std::uint32_t color;
    ResourceNodeBase* parent;
    ResourceNodeBase* left;
    ResourceNodeBase* right;

    void __thiscall remove_10012af0(ResourceNodeBase* node);
    void __thiscall delete_fixup_10012870(ResourceNodeBase* node);
};

struct ResourceNode {
    ResourceNodeBase base;
    ResourceKey key;
    ResourceNode* __thiscall initialize_00613130(const ResourceKey* source);
    ResourceNode* __thiscall initialize_006131b0(const ResourceKey* source);
};

struct ResourceTree {
    std::uint32_t count;
    ResourceNodeBase sentinel;

    void __thiscall end_00612cb0(ResourceNodeBase** result);
    void __thiscall end_00612ee0(ResourceNodeBase** result);
    void __thiscall insert_pointer_00612cc0(ResourceNodeBase** result, const ResourceKey* key);
    void __thiscall insert_name_00612ef0(ResourceNodeBase** result, const ResourceKey* key);
    void __thiscall clear_pointer_nodes_00613370(ResourceNodeBase* node);
    void __thiscall clear_name_nodes_00613410(ResourceNodeBase* node);
};

struct ResourceManager {
    ResourceTree by_pointer;
    ResourceTree by_name;

    ResourceManager* __thiscall initialize_00611e20();
    void __thiscall dispose_00611e50();
    void __thiscall release_00612950(void* resource);
    void* __thiscall load_00612160(const char* directory, const char* name);
};

struct ResourceNodeAllocator {
    void* __thiscall allocate_0045baa0(std::uint32_t bytes, std::int32_t count, const char* name);
};

struct ResourceNodeAllocatorStorage {
    std::uint8_t unknown[0x18];
    ResourceNodeAllocator allocator;
};

NR_ASSERT_LAYOUT_32((offsetof(ResourceNodeAllocatorStorage, allocator) == 0x18), "Node allocator offset");

NR_ASSERT_LAYOUT_32((sizeof(ResourceKey) == 8), "Resource key size");
NR_ASSERT_LAYOUT_32((sizeof(ResourceNodeBase) == 0x10), "Resource node base size");
NR_ASSERT_LAYOUT_32((sizeof(ResourceNode) == 0x18), "Resource node size");
NR_ASSERT_LAYOUT_32((offsetof(ResourceNode, key) == 0x10), "Resource node key offset");
NR_ASSERT_LAYOUT_32((offsetof(Resource, references) == 4), "Resource reference count offset");
NR_ASSERT_LAYOUT_32((offsetof(Resource, type) == 8), "Resource type offset");
NR_ASSERT_LAYOUT_32((sizeof(ResourceTree) == 0x14), "Resource tree size");
NR_ASSERT_LAYOUT_32((sizeof(ResourceManager) == 0x28), "Resource manager size");
NR_ASSERT_LAYOUT_32((offsetof(ResourceManager, by_name) == 0x14), "Resource name tree offset");

extern ResourceManager* resource_manager_state_00f72930;
extern ResourceNodeAllocatorStorage pointer_node_allocator_state_00fae760;
extern ResourceNodeAllocatorStorage name_node_allocator_state_00fae740;
extern std::uint8_t pointer_node_allocator_guard_00fae779;
extern std::uint8_t name_node_allocator_guard_00fae739;
extern const char node_allocation_name_0073473c[];
ResourceManager* __cdecl resource_manager_00611db0();
void __cdecl cleanup_resource_manager_00611df0();
void __cdecl cleanup_name_allocator_00613350();
void __cdecl cleanup_pointer_allocator_00613360();
void* __cdecl pointer_node_allocator_006132f0();
void* __cdecl name_node_allocator_00613320();
void __fastcall rotate_left_0045bad0(ResourceNodeBase* node);
void __fastcall rotate_right_0045bb10(ResourceNodeBase* node);
ResourceNodeBase* __fastcall successor_100024c0(ResourceNodeBase* node);
ResourceNodeBase* __fastcall initialize_node_base_0045b1f0(ResourceNodeBase* node);
void check_resource_tree();

}
}
