#pragma once

#include "ogl_framebuffer.h"
#include "ogl_compiled_state.h"

namespace nr::graphics {

extern std::uint8_t ogl_resource_reader_cache_10075c44[];
extern std::uint8_t ogl_resource_reader_cleanup_guard_10075c58[];
extern std::uint8_t ogl_resource_reader_registry_10075c5c[];
extern std::uint8_t ogl_resource_reader_allocator_10194120[0x1a];
inline constexpr unsigned ogl_resource_reader_allocator_guard_offset = 0x19;
extern std::uint8_t ogl_resource_reader_startup_guard_10194110;

__declspec(noinline) void* __cdecl acquire_ogl_resource_reader_10005f70(void*, std::uint32_t, std::uint32_t);
__declspec(noinline) void** __fastcall find_ogl_resource_reader_10006150(void*, void*, void**, const void*);
__declspec(noinline) void** __fastcall insert_ogl_resource_reader_100061a0(void*, void*, void**, const void*);
void* __cdecl get_ogl_resource_reader_registry_10006090();
__declspec(noinline) void __fastcall clear_ogl_resource_reader_subtree_10006420(void*, void*, void*);
void* __cdecl get_ogl_resource_reader_allocator_100064b0();
std::uint32_t __cdecl initialize_ogl_resource_reader_cache_10005e60();
std::int32_t __cdecl register_ogl_resource_reader_cleanup_10005e90();
void __cdecl destroy_ogl_resource_reader_cache_10005ea0();
void __cdecl initialize_ogl_resource_reader_10005e50();
void __cdecl initialize_ogl_resource_reader_startup_100060e0();
std::int32_t __cdecl register_ogl_resource_reader_startup_10006100();

}
