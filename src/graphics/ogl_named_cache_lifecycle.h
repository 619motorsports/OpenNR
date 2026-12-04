#pragma once

#include "ogl_named_resource_runtime.h"

namespace nr::graphics {

extern std::uint8_t ogl_named_cache_shutdown_guard_1016d978[];
void __cdecl initialize_ogl_named_cache_lifecycle_1002e8d0();
std::int32_t __cdecl register_ogl_named_cache_exit_1002e910();
void __cdecl destroy_ogl_named_cache_1002e920();
void __fastcall clear_ogl_named_subtree_10031690(void*, void*, void*);

}
