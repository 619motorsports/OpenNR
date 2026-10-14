#pragma once

#include "ogl_exception_runtime.h"

namespace nr::graphics {

extern std::uint32_t ogl_small_heap_limit_101943e0;
extern HANDLE ogl_heap_handle_101943e4;
extern int ogl_heap_mode_101943e8;
extern std::uint32_t ogl_legacy_small_limit_10074f24;
extern const OglTextScope ogl_heap_allocate_scopes_10067480[2];
extern const OglTextScope ogl_heap_free_scopes_10067990[2];

int __cdecl initialize_ogl_heap_1005f423(int);

// Genuine small-heap methods remain unresolved, without replacement storage.
void* __cdecl allocate_ogl_small_block_100606fa(std::uint32_t);
void* __cdecl allocate_ogl_legacy_block_1006119d(std::uint32_t);
void* __cdecl find_ogl_small_block_100603a6(const void*);
void __cdecl free_ogl_small_block_100603d1(void*, void*);
void* __cdecl find_ogl_legacy_block_10061101(const void*, void**, std::uint32_t*);
void __cdecl free_ogl_legacy_block_10061158(void*, std::uint32_t, void*);
int __cdecl select_ogl_heap_mode_1005f2db();
int __cdecl initialize_ogl_small_heap_1006035e(std::uint32_t);
void* __cdecl initialize_ogl_legacy_heap_10060ea5();

}
