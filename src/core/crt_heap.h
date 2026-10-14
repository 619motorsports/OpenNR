#pragma once

#include "crt_locks.h"

namespace nr2003::core {

using CrtNewHandler = std::int32_t (__cdecl*)(std::uint32_t);
extern volatile std::uint32_t crt_small_heap_threshold_00faeb64;
extern HANDLE crt_heap_handle_00faeb68;
extern volatile std::int32_t crt_heap_mode_00faeb6c;
extern std::uint32_t crt_old_small_heap_threshold_0075fb3c;
extern volatile std::int32_t crt_new_handler_mode_00f9f4d4;
extern CrtNewHandler volatile crt_new_handler_00f9f4d8;
std::int32_t __cdecl crt_call_new_handler_006d2a77(std::uint32_t);
void* __cdecl crt_allocate_with_handler_006c684c(std::uint32_t, std::int32_t);
void* __cdecl crt_heap_allocate_006c6878(std::uint32_t);
void* __cdecl crt_callocate_006d2a92(std::uint32_t, std::uint32_t);
void* __cdecl crt_fill_006d5d40(void*, std::int32_t, std::uint32_t);
void check_crt_heap_data();
void check_crt_fill();
void __cdecl crt_module_linker_version_006d0db0(std::uint32_t*);
std::int32_t __cdecl crt_set_small_heap_threshold_006d1206(std::uint32_t);
void check_crt_heap_threshold();

// Original small-block providers, not replacements from the host CRT.
void* __cdecl crt_small_heap_allocate_006d1655(std::uint32_t);
void* __cdecl crt_old_small_heap_allocate_006d251a(std::uint32_t);
void* __cdecl crt_small_heap_find_006d1301(void*);
void __cdecl crt_small_heap_free_006d132c(void*, void*);
void* __cdecl crt_old_small_heap_find_006d247e(void*, void**, void**);
void __cdecl crt_old_small_heap_free_006d24d5(void*, void*, void*);

}
