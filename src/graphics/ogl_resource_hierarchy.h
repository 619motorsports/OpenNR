#pragma once
#include "ogl_renderer_module.h"
#include <cstddef>

namespace nr::graphics {

extern void* ogl_scene_partition_table_100673a8[5];
inline constexpr auto ogl_resource_hierarchy_table_100673b0 = ogl_scene_partition_table_100673a8 + 2;
extern const std::uint8_t ogl_hierarchy_allocation_name_10072470[];
extern const std::uint8_t ogl_hierarchy_source_path_10072494[];

__declspec(noinline) std::uint32_t __fastcall rebuild_ogl_resource_hierarchy_10053680(void*);
__declspec(noinline) std::uint32_t __fastcall build_ogl_resource_hierarchy_10055f50(void*, void*, std::int32_t, void*, void*);
void* __fastcall construct_ogl_resource_hierarchy_10055f00(void*);
__declspec(noinline) void* __fastcall delete_ogl_resource_hierarchy_10056e30(void*, void*, std::uint32_t);
__declspec(noinline) void __fastcall merge_ogl_resource_bounds_100218b0(void*, void*, const void*);

namespace hierarchy_detail {
template<class T> volatile T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}
inline void* at(void* object, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
inline void initialize_node(void* node) {
    field<std::uint32_t>(node, 4) = 0;
    field<std::uint32_t>(node, 8) = 0;
    field<std::uint32_t>(node, 12) = 0;
    field<std::uint32_t>(node, 16) = 0;
    field<std::uint32_t>(node, 20) = 0;
    field<std::uint32_t>(node, 24) = 0;
    field<std::uint8_t>(node, 28) = 0;
    field<std::uint32_t>(node, 32) = 0;
    field<std::uint32_t>(node, 36) = 0;
    field<std::uint32_t>(node, 40) = 0;
    field<std::uint32_t>(node, 44) = 0;
    field<std::uint32_t>(node, 48) = 0;
    field<std::uint32_t>(node, 52) = 0;
    field<std::uint8_t>(node, 56) = 0;
    field<std::uint8_t>(node, 60) = 1;
    field<std::uint8_t>(node, 61) = 1;
    field<void**>(node, 0) = ogl_resource_hierarchy_table_100673b0;
    field<void*>(node, 64) = nullptr;
    field<void*>(node, 68) = nullptr;
}
inline void copy_leaf(void* destination, void* source) {
    for (std::uint32_t i = 0; i != 28; i += 4) {
        const auto word = field<std::uint32_t>(source, i);
        field<std::uint32_t>(destination, i) = word;
    }
}
inline void delete_child(void* child) {
    using Delete = void* (__thiscall*)(void*, std::uint32_t);
    auto* table = field<void**>(child, 0);
    reinterpret_cast<Delete>(field<void*>(table, 0))(child, 1);
}
}
}
