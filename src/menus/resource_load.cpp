#include "resource_manager.h"
#include "resource_balance.h"

#include <cstring>

namespace nr2003 {
namespace menus {

struct PapyFile;
std::int32_t __cdecl mem_allocate_005cfce4(void** result, std::uint32_t size);
const char* __cdecl file_home_005cfd1a();
std::int32_t __cdecl file_chdir_005cfd14(const char* directory);
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile** file, const char* name);
std::int32_t __cdecl file_close_005cfd08(PapyFile* file);
std::int32_t __cdecl lower_char_006c6254(std::int32_t value);
Resource* __fastcall initialize_bitmap_0061b660(Resource* object);
Resource* __fastcall initialize_bff_005f9f70(Resource* object);
void __fastcall initialize_resource_00611d90(Resource* object);
extern void* wave_resource_table_006fa01c[];
void* __cdecl pointer_node_allocator_006132f0();
void* __cdecl name_node_allocator_00613320();
extern const char node_allocation_name_0073473c[];
extern std::uint8_t replace_missing_bitmaps_00f72934;

void* __thiscall ResourceManager::load_00612160(const char* directory, const char* name) {
    if (directory == nullptr || directory[0] == '\0' || name == nullptr || name[0] == '\0') return nullptr;
    char path[256];
    path[0] = '\0';
    std::strcat(path, directory);
    std::strcat(path, "/");
    std::strcat(path, name);
    std::uint32_t extension_offset = 0;
    for (std::uint32_t i = 0; i < std::strlen(path); ++i) {
        path[i] = static_cast<char>(lower_char_006c6254(static_cast<unsigned char>(path[i])));
        if (path[i] == '.') extension_offset = i;
    }
    if (extension_offset == 0) return nullptr;
    const char* extension = path + extension_offset;
    ResourceKey path_key;
    path_key.initialize_00612ae0(path, nullptr);
    ResourceNodeBase* candidate = nullptr;
    for (ResourceNodeBase* node = by_name.sentinel.left; node != nullptr;) {
        if (reinterpret_cast<ResourceNode*>(node)->key.less_00612c10(&path_key)) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }
    if (candidate == nullptr || path_key.less_00612c10(&reinterpret_cast<ResourceNode*>(candidate)->key)) {
        candidate = &by_name.sentinel;
    }
    if (candidate != &by_name.sentinel) {
        Resource* resource = reinterpret_cast<ResourceNode*>(candidate)->key.resource;
        ++resource->references;
        path_key.dispose_00612b40();
        return resource;
    }
    std::uint32_t type = 0;
    if (std::strncmp(extension, ".stp", 5) == 0) type = 1;
    if (std::strncmp(extension, ".bmp", 5) == 0) type = 1;
    if (std::strncmp(extension, ".bff", 5) == 0) type = 2;
    if (std::strncmp(extension, ".wav", 5) == 0) type = 3;
    if (type == 0) {
        path_key.dispose_00612b40();
        return nullptr;
    }
    if (file_chdir_005cfd14(file_home_005cfd1a()) == 0 || file_chdir_005cfd14(directory) == 0) {
        path_key.dispose_00612b40();
        return nullptr;
    }
    PapyFile* file;
    using Read = bool (__thiscall*)(Resource*, PapyFile*);
    using Valid = bool (__thiscall*)(Resource*);
    using Destroy = void (__thiscall*)(Resource*, std::uint32_t);
    if (file_open_read_005cfd0e(&file, name) != 0) {
        Resource* resource = nullptr;
        bool read_ok = false;
        void* allocation;
        if (mem_allocate_005cfce4(&allocation, type == 2 ? 0x35 : 0x10) != 0 && allocation != nullptr) {
            if (type == 1) {
                resource = initialize_bitmap_0061b660(static_cast<Resource*>(allocation));
            } else if (type == 2) {
                resource = initialize_bff_005f9f70(static_cast<Resource*>(allocation));
            } else {
                resource = static_cast<Resource*>(allocation);
                initialize_resource_00611d90(resource);
                resource->table = wave_resource_table_006fa01c;
            }
            if (resource != nullptr) {
                read_ok = reinterpret_cast<Read>(resource->table[1])(resource, file);
            }
        }
        file_close_005cfd08(file);
        if (resource == nullptr) {
            path_key.dispose_00612b40();
            return nullptr;
        }
        if (!reinterpret_cast<Valid>(resource->table[0])(resource) || !read_ok) {
            reinterpret_cast<Destroy>(resource->table[2])(resource, 1);
            path_key.dispose_00612b40();
            return nullptr;
        }
        resource->type = type;
        ResourceKey name_key;
        ResourceKey pointer_key;
        name_key.initialize_00612ae0(path_key.name, resource);
        pointer_key.initialize_00612ae0(path_key.name, resource);
        auto* name_allocator = reinterpret_cast<ResourceNodeAllocator*>(
            static_cast<std::uint8_t*>(name_node_allocator_00613320()) + 0x18);
        void* node_allocation = name_allocator->allocate_0045baa0(0x18, 1, node_allocation_name_0073473c);
        if (node_allocation != nullptr) {
            ResourceNode* node = static_cast<ResourceNode*>(node_allocation)->initialize_006131b0(&name_key);
            if (node != nullptr) {
                bool left = true;
                ResourceNodeBase* parent = &by_name.sentinel;
                for (ResourceNodeBase* current = by_name.sentinel.left; current != nullptr;) {
                    parent = current;
                    left = name_key.less_00612c10(&reinterpret_cast<ResourceNode*>(current)->key);
                    current = left ? current->left : current->right;
                }
                node->base.parent = parent;
                if (left) parent->left = &node->base;
                else parent->right = &node->base;
                node->base.color = 1;
                rebalance_resource_node(by_name, &node->base);
            }
        }
        auto* pointer_allocator = reinterpret_cast<ResourceNodeAllocator*>(
            static_cast<std::uint8_t*>(pointer_node_allocator_006132f0()) + 0x18);
        node_allocation = pointer_allocator->allocate_0045baa0(0x18, 1, node_allocation_name_0073473c);
        ResourceNode* node = node_allocation == nullptr ? nullptr :
            static_cast<ResourceNode*>(node_allocation)->initialize_00613130(&pointer_key);
        if (node != nullptr) {
            bool left = true;
            ResourceNodeBase* parent = &by_pointer.sentinel;
            for (ResourceNodeBase* current = by_pointer.sentinel.left; current != nullptr;) {
                parent = current;
                left = reinterpret_cast<std::uintptr_t>(pointer_key.resource) <
                    reinterpret_cast<std::uintptr_t>(reinterpret_cast<ResourceNode*>(current)->key.resource);
                current = left ? current->left : current->right;
            }
            node->base.parent = parent;
            if (left) parent->left = &node->base;
            else parent->right = &node->base;
            node->base.color = 1;
            rebalance_resource_node(by_pointer, &node->base);
        } else {
            ResourceNodeBase* end;
            by_pointer.end_00612cb0(&end);
        }
        ++resource->references;
        pointer_key.dispose_00612b40();
        name_key.dispose_00612b40();
        path_key.dispose_00612b40();
        return resource;
    }
    Resource* resource = nullptr;
    if (replace_missing_bitmaps_00f72934 != 0 && type == 1 &&
        file_open_read_005cfd0e(&file, "invisibl.stp") != 0) {
        void* allocation;
        if (mem_allocate_005cfce4(&allocation, 0x10) != 0 && allocation != nullptr) {
            resource = initialize_bitmap_0061b660(static_cast<Resource*>(allocation));
            if (resource != nullptr && !reinterpret_cast<Read>(resource->table[1])(resource, file)) {
                reinterpret_cast<Destroy>(resource->table[2])(resource, 1);
                resource = nullptr;
            }
        }
        file_close_005cfd08(file);
        if (resource != nullptr) {
            resource->type = 1;
            ResourceKey pointer_key;
            ResourceKey name_key;
            pointer_key.initialize_00612bb0(path_key.name, resource);
            name_key.initialize_00612b50(path_key.name, resource);
            ResourceNodeBase* result;
            by_name.insert_name_00612ef0(&result, &name_key);
            by_pointer.insert_pointer_00612cc0(&result, &pointer_key);
            ++resource->references;
            name_key.dispose_00612b40();
            pointer_key.dispose_00612b40();
        }
    }
    path_key.dispose_00612b40();
    return resource;
}

}
}
