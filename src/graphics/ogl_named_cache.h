#pragma once

#include "ogl_texture_refresh.h"

namespace nr::graphics {

extern std::uint8_t ogl_named_cache_allocator_1018ee60[];
extern std::uint8_t ogl_named_cache_guard_1018ef75[];

void** __fastcall insert_ogl_named_cache_10031450(void*, void*, void**, const void*);
void* __fastcall copy_ogl_named_cache_key_10031720(void*, void*, const void*);
void* __cdecl get_ogl_named_cache_allocator_10031750();
std::uint32_t __fastcall less_ogl_named_cache_key_10031780(const void*, void*, const void*);

}
