#pragma once

#include <cstddef>

namespace bink {

extern int crt_errno_3004f240;

bool __cdecl init_crt_heap_3002c585(int serialize);
void __cdecl destroy_crt_heap_3002c5e2();
void* __cdecl allocate_crt(std::size_t bytes);
void __cdecl free_crt(void* pointer);

} // namespace bink
