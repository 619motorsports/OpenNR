#pragma once
#include "ogl_texture_refresh.h"

namespace nr::graphics {
extern std::uint8_t ogl_image_allocator_1018efe0[];
std::int32_t __cdecl initialize_ogl_image_cache_10010430();
void __cdecl reset_ogl_image_cache_10010440();
std::int32_t __cdecl register_ogl_image_cache_exit_10010470();
void __cdecl destroy_ogl_image_cache_10010480();
void __fastcall clear_ogl_image_subtree_10011ce0(void*, void*, void*);
void* __cdecl get_ogl_image_allocator_10011d70();
}
