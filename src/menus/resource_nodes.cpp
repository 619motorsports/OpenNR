#include "resource_manager.h"

#include <cstring>

namespace nr2003 {
namespace menus {

std::int32_t __cdecl mem_allocate_005cfce4(void** result, std::uint32_t size);

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 0045B1F0..0045B1FF. Preserve all four DWORD stores and the complete pointer return.
__declspec(noinline) ResourceNodeBase* __fastcall initialize_node_base_0045b1f0(ResourceNodeBase* volatile node) {
    auto* fields = static_cast<volatile ResourceNodeBase*>(node);
    fields->color = 0;
    fields->parent = nullptr;
    fields->left = nullptr;
    fields->right = nullptr;
    return node;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

ResourceKey* __thiscall ResourceKey::initialize_00612b50(const char* source, Resource* object) {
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

ResourceKey* __thiscall ResourceKey::initialize_00612bb0(const char* source, Resource* object) {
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

ResourceKey* __thiscall ResourceKey::copy_00613230(const ResourceKey* source) {
    const char* source_name = source->name;
    resource = source->resource;
    const std::uint32_t length = source_name == nullptr ? 0u : static_cast<std::uint32_t>(std::strlen(source_name));
    void* allocation = const_cast<ResourceKey*>(source);
    name = mem_allocate_005cfce4(&allocation, length + 1u) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (name != nullptr) {
        name[0] = '\0';
        if (source_name != nullptr) std::strcpy(name, source_name);
    }
    return this;
}

ResourceKey* __thiscall ResourceKey::copy_00613290(const ResourceKey* source) {
    const char* source_name = source->name;
    resource = source->resource;
    const std::uint32_t length = source_name == nullptr ? 0u : static_cast<std::uint32_t>(std::strlen(source_name));
    void* allocation = const_cast<ResourceKey*>(source);
    name = mem_allocate_005cfce4(&allocation, length + 1u) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (name != nullptr) {
        name[0] = '\0';
        if (source_name != nullptr) std::strcpy(name, source_name);
    }
    return this;
}

ResourceNode* __thiscall ResourceNode::initialize_00613130(const ResourceKey* source) {
    Resource* object = source->resource;
    const char* source_name = source->name;
    base = {};
    key.resource = object;
    const std::uint32_t length = source_name == nullptr ? 0u : static_cast<std::uint32_t>(std::strlen(source_name));
    void* allocation = const_cast<ResourceKey*>(source);
    key.name = mem_allocate_005cfce4(&allocation, length + 1u) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (key.name != nullptr) {
        key.name[0] = '\0';
        if (source_name != nullptr) std::strcpy(key.name, source_name);
    }
    return this;
}

ResourceNode* __thiscall ResourceNode::initialize_006131b0(const ResourceKey* source) {
    Resource* object = source->resource;
    const char* source_name = source->name;
    base = {};
    key.resource = object;
    const std::uint32_t length = source_name == nullptr ? 0u : static_cast<std::uint32_t>(std::strlen(source_name));
    void* allocation = const_cast<ResourceKey*>(source);
    key.name = mem_allocate_005cfce4(&allocation, length + 1u) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (key.name != nullptr) {
        key.name[0] = '\0';
        if (source_name != nullptr) std::strcpy(key.name, source_name);
    }
    return this;
}

}
}
