#pragma once
#include "ogl_renderer_module.h"

namespace nr::graphics {
// The native capability object has a proved base, but no proved complete storage extent.
extern std::uint8_t ogl_capabilities_10075d60[];
extern char ogl_context_failure_path_1006a440[66];
extern char ogl_context_success_path_1006a488[66];
extern char ogl_texture_reset_path_10070d70[66];
using OglTextureUnit = void (__stdcall*)(std::uint32_t);

template<class T> inline volatile T& ogl_frame_field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

bool __cdecl consume_ogl_error_100143b3(const char*, std::uint32_t, std::uint32_t);
std::int32_t __fastcall activate_ogl_drawable_10006910(void*);
void __cdecl reset_ogl_texture_bindings_10012950();
std::int32_t __fastcall bind_ogl_drawable_10012d60(OglRendererStorage*, void*, void*);
bool __fastcall is_ogl_bound_drawable_10012dd0(OglRendererStorage*, void*, void*);
void* __fastcall get_ogl_bound_drawable_10012df0(OglRendererStorage*);
void* __fastcall get_ogl_scissor_drawable_10015760(OglRendererStorage*);
bool __fastcall has_ogl_drawable_window_10012e00(void*, void*, void*, HWND);
void __fastcall dispatch_ogl_drawable_10012e20(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_viewport_10012c80(OglRendererStorage*, void*,
    volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t);
void __fastcall get_ogl_viewport_10012cf0(OglRendererStorage*, void*, std::int32_t*, std::int32_t*, std::int32_t*, std::int32_t*);
void __fastcall set_ogl_scissor_origin_10012d20(OglRendererStorage*, void*, std::int32_t, std::int32_t);
void __fastcall get_ogl_zero_origin_10012d40(void*, void*, std::int32_t*);
void __fastcall set_ogl_scissor_10012e90(OglRendererStorage*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __fastcall get_ogl_scissor_10012f20(OglRendererStorage*, void*, std::int32_t*, std::int32_t*, std::int32_t*, std::int32_t*);
}
