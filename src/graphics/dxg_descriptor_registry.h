#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {
using DxgDescriptorCreate = void* (__cdecl*)(void*, std::uint32_t, std::uint32_t);
using DxgDescriptorCreateAlternate = void* (__cdecl*)(void*, std::uint32_t);

struct DxgDescriptorRegistration {
    DxgDescriptorRegistration* volatile next;
    const char* volatile name;
    DxgDescriptorCreate volatile create;
    DxgDescriptorCreateAlternate volatile create_alternate;
};
NR_ASSERT_LAYOUT_32((sizeof(DxgDescriptorRegistration) == 0x10 &&
              offsetof(DxgDescriptorRegistration, create_alternate) == 0xc), "");

struct DxgVertexBounds {
    float minimum[3], maximum[3];
    std::uint8_t valid;
    std::uint8_t padding[3];
};

DxgDescriptorRegistration* volatile* __cdecl get_dxg_descriptor_registry_100073c0();
std::uint8_t* __cdecl acquire_dxg_switch_state_10026f90(const char* name);
std::uint8_t* __cdecl expand_dxg_vertex_coordinates_1002e300(
    const std::uint8_t* source, std::uint32_t stride, std::uint32_t count, std::int32_t offset);
void __cdecl include_dxg_vertex_bound_10026a40(void* bounds, const float (&position)[3]);
void __fastcall destroy_dxg_vertex_base_1002e1e0(void* object);
std::uint32_t __fastcall upload_dxg_static_vertex_list_1002e9b0(
    void* root, void*, void* capture, const std::uint8_t* vertices,
    std::uint32_t format, std::uint32_t stride, std::uint32_t count);
void* __fastcall construct_dxg_vertex_base_10033360(void* root);
}
