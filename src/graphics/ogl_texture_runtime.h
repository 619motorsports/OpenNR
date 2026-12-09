#pragma once

#include "ogl_texture_interface.h"
#include <windows.h>

namespace nr::graphics {

// The original lock teardown proves 48 pointer slots.
extern void* ogl_lock_table_100728a0[];
extern CRITICAL_SECTION ogl_static_lock_1017a9e0;
extern CRITICAL_SECTION ogl_static_lock_1017a9f8;
extern CRITICAL_SECTION ogl_static_lock_1017aa10;
extern CRITICAL_SECTION ogl_static_lock_1017aa28;
using OglExitCallback = void (__cdecl*)();
extern OglExitCallback* ogl_exit_list_begin_10195530;
extern OglExitCallback* ogl_exit_list_current_1019552c;

using OglNewHandler = int (__cdecl*)(std::uint32_t);
extern OglNewHandler ogl_new_handler_1017ab58;
extern int ogl_malloc_retry_1017ab5c;
void __cdecl initialize_ogl_locks_1005b751();
void __cdecl destroy_ogl_locks_1005b77a();
void* __cdecl allocate_ogl_with_retry_1005aebb(std::uint32_t, int);
int __cdecl call_ogl_new_handler_10061572(std::uint32_t);
void* __cdecl allocate_ogl_heap_block_1005aee7(std::uint32_t);
void check_ogl_lock_state();

void __cdecl lock_ogl_exit_list_10059a2e();
void __cdecl unlock_ogl_exit_list_10059a37();

// Actual renderer CRT heap and Windows text-wrapper dependencies.
void* __cdecl allocate_ogl_crt_heap_1005aea9(std::uint32_t);
void __cdecl ogl_amsg_exit_1005a5ba(std::int32_t);
void __cdecl free_ogl_crt_heap_100618c5(void*);
std::uint32_t __cdecl size_ogl_crt_heap_1005adbb(const void*);
void* __cdecl resize_ogl_crt_heap_1005aa8c(void*, std::uint32_t);
int __cdecl classify_ogl_text_100624f9(std::uint32_t, const char*, int, void*, std::uint32_t, std::uint32_t, int);

}
