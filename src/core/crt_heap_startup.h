#pragma once

#include "crt_small_heap.h"
#include "crt_old_small_heap.h"

namespace nr2003::core {

extern const char crt_global_heap_name_006ffff0[23];
extern const char crt_heap_select_name_00700008[21];
std::int32_t __cdecl crt_select_heap_006d0ddd();
std::int32_t __cdecl crt_initialize_heap_006d0f25(std::int32_t);
void __cdecl crt_destroy_heap_006d0f82();

// Private ABI: EAX supplies the byte count; the body moves ESP and preserves ECX.
void __cdecl crt_stack_probe_006c5af0();
void check_crt_stack_probe();

}
