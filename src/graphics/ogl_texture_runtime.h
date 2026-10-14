#pragma once

#include "ogl_texture_interface.h"

namespace nr::graphics {

// Original tables/anchors remain unresolved; no capacity or storage is supplied.
extern void* ogl_lock_table_100728a0[];
using OglExitCallback = void (__cdecl*)();
extern OglExitCallback* ogl_exit_list_begin_10195530;
extern OglExitCallback* ogl_exit_list_current_1019552c;

void __cdecl lock_ogl_exit_list_10059a2e();
void __cdecl unlock_ogl_exit_list_10059a37();

// Actual renderer CRT heap and Windows text-wrapper dependencies.
void* __cdecl allocate_ogl_crt_heap_1005aea9(std::uint32_t);
void __cdecl fatal_ogl_crt_error_1005a5ba(int);
void __cdecl free_ogl_crt_heap_100618c5(void*);
std::uint32_t __cdecl size_ogl_crt_heap_1005adbb(const void*);
void* __cdecl resize_ogl_crt_heap_1005aa8c(void*, std::uint32_t);
int __cdecl classify_ogl_text_100624f9(std::uint32_t, const char*, int, void*, std::uint32_t, std::uint32_t, int);

}
