#pragma once
#include "ogl_material_factory.h"
#include "ogl_heap_selector.h"
namespace nr::graphics {
extern std::uint8_t ogl_shader_allocator_1018efa0[0x36];
inline constexpr unsigned ogl_shader_allocator_guard_offset = 0x35;
void* __fastcall copy_ogl_shader_key_10023490(void*, void*, const void*);
void* __cdecl get_ogl_shader_allocator_100234c0();
std::uint32_t __fastcall less_ogl_shader_key_100234f0(const void*, void*, const void*);
}
