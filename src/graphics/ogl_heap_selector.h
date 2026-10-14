#pragma once

#include "ogl_heap_runtime.h"

namespace nr::graphics {

extern const char ogl_global_heap_prefix_10067670[23];
extern const char ogl_heap_environment_10067688[21];
void __cdecl read_ogl_linker_version_1005f2ae(std::uint32_t*);
int __cdecl compare_ogl_selector_prefix_10059db0(const char*, const char*, std::uint32_t);
const char* __cdecl find_ogl_substring_10059d00(const char*, const char*);
const char* __cdecl find_ogl_character_1005c640(const char*, int);
std::int32_t __cdecl parse_ogl_heap_integer_10062f8f(const char*, char**, int);
// The original numeric parser does not call the host strtol implementation.
std::int32_t __cdecl parse_ogl_integer_core_10062fa6(const char*, char**, int, std::uint32_t);
void check_ogl_selector_strings();

}
