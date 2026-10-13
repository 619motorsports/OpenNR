#include "resource_manager.h"

#include <cstring>

namespace nr2003 {
namespace menus {

std::int32_t __cdecl mem_allocate_005cfce4(void** result, std::uint32_t size);
void __cdecl mem_free_005cfccc(void* allocation);
void* __cdecl pointer_node_allocator_006132f0();
void* __cdecl name_node_allocator_00613320();

ResourceManager* resource_manager_state_00f72930 = nullptr;

ResourceManager* __cdecl resource_manager_00611db0() {
    if (resource_manager_state_00f72930 == nullptr) {
        void* allocation;
        if (mem_allocate_005cfce4(&allocation, 0x28) != 0 && allocation != nullptr) {
            resource_manager_state_00f72930 =
                static_cast<ResourceManager*>(allocation)->initialize_00611e20();
        } else {
            resource_manager_state_00f72930 = nullptr;
        }
    }
    return resource_manager_state_00f72930;
}

ResourceManager* __thiscall ResourceManager::initialize_00611e20() {
    by_pointer.count = 0;
    by_pointer.sentinel = {};
    by_pointer.sentinel.parent = &by_pointer.sentinel;
    by_name.count = 0;
    by_name.sentinel = {};
    by_name.sentinel.parent = &by_name.sentinel;
    return this;
}

ResourceKey* __thiscall ResourceKey::initialize_00612ae0(const char* source, Resource* object) {
    resource = object;
    const std::uint32_t length = source == nullptr ? 0u : static_cast<std::uint32_t>(std::strlen(source));
    void* allocation = object;
    name = mem_allocate_005cfce4(&allocation, length + 1u) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (name != nullptr) {
        name[0] = '\0';
        if (source != nullptr) std::strcpy(name, source);
    }
    return this;
}

void __thiscall ResourceKey::dispose_00612b40() {
    if (name != nullptr) mem_free_005cfccc(name);
}

bool __thiscall ResourceKey::less_00612c10(const ResourceKey* other) {
    return std::strcmp(name, other->name) < 0;
}

void __thiscall ResourceTree::end_00612cb0(ResourceNodeBase** result) {
    *result = &sentinel;
}

void __thiscall ResourceTree::end_00612ee0(ResourceNodeBase** result) {
    *result = &sentinel;
}

void __thiscall ResourceManager::release_00612950(void* object) {
    if (object == nullptr) return;
    Resource* resource = static_cast<Resource*>(object);
    ResourceKey pointer_key;
    pointer_key.initialize_00612ae0(nullptr, resource);
    ResourceNodeBase* candidate = nullptr;
    for (ResourceNodeBase* node = by_pointer.sentinel.left; node != nullptr;) {
        if (reinterpret_cast<std::uintptr_t>(reinterpret_cast<ResourceNode*>(node)->key.resource) <
            reinterpret_cast<std::uintptr_t>(pointer_key.resource)) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }
    if (candidate == nullptr || reinterpret_cast<std::uintptr_t>(pointer_key.resource) <
        reinterpret_cast<std::uintptr_t>(reinterpret_cast<ResourceNode*>(candidate)->key.resource)) {
        candidate = &by_pointer.sentinel;
    }
    if (candidate != &by_pointer.sentinel && --resource->references == 0) {
        ResourceKey name_key;
        name_key.initialize_00612ae0(reinterpret_cast<ResourceNode*>(candidate)->key.name, nullptr);
        if (by_pointer.count != 0) {
            --by_pointer.count;
            by_pointer.sentinel.remove_005cfe04(candidate);
            candidate->left = candidate->right = candidate->parent = nullptr;
            pointer_node_allocator_006132f0();
            reinterpret_cast<ResourceNode*>(candidate)->key.dispose_00612b40();
            pointer_node_allocator_006132f0();
            mem_free_005cfccc(candidate);
        }
        candidate = nullptr;
        for (ResourceNodeBase* node = by_name.sentinel.left; node != nullptr;) {
            if (reinterpret_cast<ResourceNode*>(node)->key.less_00612c10(&name_key)) {
                node = node->right;
            } else {
                candidate = node;
                node = node->left;
            }
        }
        if (candidate == nullptr || name_key.less_00612c10(&reinterpret_cast<ResourceNode*>(candidate)->key)) {
            candidate = &by_name.sentinel;
        }
        if (by_name.count != 0) {
            --by_name.count;
            by_name.sentinel.remove_005cfe04(candidate);
            candidate->left = candidate->right = candidate->parent = nullptr;
            name_node_allocator_00613320();
            reinterpret_cast<ResourceNode*>(candidate)->key.dispose_00612b40();
            name_node_allocator_00613320();
            mem_free_005cfccc(candidate);
        } else {
            ResourceNodeBase* end;
            by_name.end_00612ee0(&end);
        }
        using Destroy = void (__thiscall*)(Resource*, std::uint32_t);
        reinterpret_cast<Destroy>(resource->table[2])(resource, 1);
        name_key.dispose_00612b40();
    }
    pointer_key.dispose_00612b40();
}

}
}
