#pragma once

#include "ogl_named_resource_empty.h"
#include "ogl_drawable.h"

namespace nr::graphics {

extern char ogl_unused_resource_name_10071f80[];
std::uint32_t __cdecl create_ogl_unused_resource_1002ea00(std::int32_t, std::int32_t, void**, std::uint32_t);
std::uint32_t __fastcall create_ogl_unused_resource_interface_1002e9e0(void*, void*, std::int32_t, std::int32_t, void**, std::uint32_t);
std::uint32_t __fastcall acquire_ogl_resource_interface_1002e9b0(OglRendererStorage*, void*, void**, void*);

}
