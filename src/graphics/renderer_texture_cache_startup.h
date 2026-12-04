#pragma once

#include "renderer_texture_image_lifetime.h"

namespace nr2003::menus {

extern std::uint8_t texture_cache_dispose_guard_00f6e47c;

void __cdecl start_texture_cache_005e90c0();
void __cdecl initialize_texture_cache_005e90d0();
void __cdecl register_texture_cache_cleanup_005e9100();
void __cdecl dispose_texture_cache_005e9110();
void __fastcall dispose_texture_cache_nodes_005ea980(void*, void*, ResourceNodeBase*);

}

namespace nr2003::server {
void __cdecl cpp_initializer_005e8bd0();
void __cdecl initialize_texture_cache_005e8be0();
void __cdecl register_texture_cache_cleanup_005e8c10();
void __cdecl dispose_texture_cache_005e8c20();
void __fastcall dispose_texture_cache_nodes_005ea490(void*, void*, menus::ResourceNodeBase*);
}
