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
