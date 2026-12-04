#pragma once

#include <cstdint>

namespace nr::graphics {

// Native thiscall receivers use ECX; the unused fastcall EDX is not an argument.
void* __fastcall begin_ogl_texture_cache_10042cd0(void*, void*, void*);
void __fastcall discard_ogl_texture_storage_10034d20(void*);
void __fastcall clear_ogl_resource_texture_marks_10036800(void*);
void __fastcall restore_ogl_resource_texture_marks_100368e0(void*);
std::uint32_t __fastcall reconcile_ogl_resource_textures_10036690(void*, void*, void*, std::uint32_t);

}
