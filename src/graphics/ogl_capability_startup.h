#pragma once
#include "ogl_framebuffer.h"
#include "ogl_compiled_state.h"
#include "ogl_texture_interface.h"

namespace nr::graphics {
using OglCapabilityDelete = void* (__fastcall*)(void*, void*, std::uint8_t);
extern OglCapabilityDelete const ogl_capability_table_100657d8[1];

std::int32_t __cdecl initialize_ogl_capabilities_1000a920();
std::uint32_t __cdecl reset_ogl_capabilities_1000a930();
std::int32_t __cdecl register_ogl_capabilities_exit_1000aa20();
void __cdecl destroy_ogl_capabilities_1000aa30();
}
