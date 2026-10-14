#pragma once
#include "ogl_heap_size.h"
#include "ogl_crt_error.h"

namespace nr::graphics {
extern volatile std::uint32_t ogl_environment_api_1017ab4c;
extern char* volatile ogl_environment_block_1017a9cc;
extern char** volatile ogl_environment_vector_1017a9a0;
extern volatile std::uint32_t ogl_environment_initialized_10195524;
extern volatile std::uint32_t ogl_multibyte_initialized_10195528;
char* __cdecl retrieve_ogl_environment_1005f17c();
void __cdecl initialize_ogl_environment_1005ee76();
// Keep the caller's check and the guard's separate state read.
__declspec(noinline) void __cdecl initialize_ogl_multibyte_10062f73();
// Original provider remains unresolved.
int __cdecl set_ogl_multibyte_codepage_10062b9b(std::int32_t);
}
