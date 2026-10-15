#pragma once

#include "ogl_named_resource.h"

namespace nr::graphics {

extern std::uint8_t ogl_named_resource_wrap_10075d75[];
extern char ogl_named_resource_texture_path_10072020[];

std::uint32_t __cdecl initialize_ogl_named_resource_cache_1002e8e0();
void __fastcall retain_ogl_named_reference_10005f30(void*);
std::uint32_t __fastcall release_ogl_named_reference_10005f40(void*);
void __fastcall retain_ogl_named_resource_10055410(void*);
std::uint32_t __fastcall release_ogl_named_resource_10055420(void*);
std::uint32_t __fastcall populate_ogl_compact_resource_1002fce0(void*, void*, void*);
std::uint32_t __fastcall build_ogl_named_texture_1002f040(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, GLint, GLenum, std::uint32_t*, std::uint32_t*, std::uint32_t);

// Actual native pixel-upload boundary. No substitute converter supplies it.
std::uint32_t __fastcall upload_ogl_named_pixels_1002f1d0(void*, void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t, GLenum, GLint, std::uint32_t);

}
