#pragma once
#include "ogl_small_lifetime.h"

namespace nr::graphics {
extern const OglTextScope ogl_realloc_scopes_10067450[2];
int __cdecl resize_ogl_legacy_block_100614c9(void*, std::uint32_t, void*, std::uint32_t);
void* __cdecl copy_ogl_memory_10061590(void*, const void*, std::uint32_t);
void check_ogl_memory_copy();
}
