#pragma once

#include "renderer_texture_image.h"

namespace nr2003::menus {

// The original byte remains external; no allocator storage is inferred.
extern std::uint8_t texture_image_cache_guard_00fae600;

void* __fastcall destroy_texture_image_005d5360(void*, void*, std::uint32_t);
void __fastcall dispose_texture_image_005e91a0(void*);
void* __fastcall texture_image_cache_end_005ea8b0(void*, void*, void*);
void* __fastcall texture_image_cache_erase_005ea8c0(void*, void*, void*, ResourceNodeBase*);

}

namespace nr2003::server {

extern void* texture_image_table_006f75d8[1];
extern menus::ResourceTree texture_cache_state_00f6d4d8;
extern std::uint8_t& texture_image_cache_guard_00fad660;
void __cdecl cleanup_texture_node_allocator_005e44d0();
void* __fastcall texture_cache_find_005e40c0(void*, void*, void*, const char*);
void* __fastcall texture_image_cache_erase_005ea3d0(void*, void*, void*, menus::ResourceNodeBase*);
void* __fastcall destroy_texture_image_005d4e70(void*, void*, std::uint32_t);
void __fastcall dispose_texture_image_005e8cb0(void*);
void __fastcall finish_texture_image_005e9a70(void*, void*, std::uint32_t);
void __fastcall clear_texture_image_surfaces_005e8db0(void*);

}
