#pragma once

#include "crt_process_startup.h"
#include "crt_descriptor_state.h"
#include "crt_heap.h"

namespace nr2003::core {

extern std::uint32_t crt_start_time_00f9f278[2];
void __cdecl crt_initialize_stream_table_006c7bd0();
void __cdecl crt_initialize_start_time_006cb016();
void __cdecl crt_install_exception_filter_006d3b56();
LONG WINAPI crt_unhandled_filter_006d3b10(EXCEPTION_POINTERS*);
std::uint64_t __stdcall crt_multiply_006c69f0(std::uint64_t, std::uint64_t);

// The private exception entry retains incoming ESI and its original stack.
void __cdecl crt_cpp_unhandled_006d38bc();
std::int32_t __cdecl crt_validate_filter_006d770c(void*);
void check_crt_c_initializer_primitives();

}
