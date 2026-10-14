#pragma once

#include "game_main.h"
#include "car_resources.h"
#include "crt_startup.h"
#include "crt_locks.h"
#include "../menus/view_object_initialize.h"

namespace nr2003::core {

using nr2003::menus::mem_allocate_005cfce4;
using FilterAllocator = void* (__cdecl*)(std::uint32_t);
using FilterDeallocator = void (__cdecl*)(void*);
extern FilterAllocator filter_allocator_00747b0c;
extern FilterDeallocator filter_deallocator_00747b10;
extern const char* filter_names_00735828[2];
extern const char* filter_exclusion_names_00735858[2];
extern void* filters_008b82ac[2];
extern void* exclusion_filters_008b82e0[2];
extern char filter_text_00735808[10];
extern char filter_text_00735814[18];
extern char filter_text_00735830[13];
extern char filter_text_00735840[21];
extern char filter_text_00735894[7];

void __cdecl begin_00469800();
void __cdecl end_004699c0();
std::int32_t __cdecl load_filter_00469890(void**, const char*);
void* __cdecl allocate_filter_004697b0(std::uint32_t);
void __cdecl free_filter_004697d0(void*);
void __cdecl release_filter_00469990(void*);
std::uint32_t __cdecl file_size_005cfe22(PapyFile*);
std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile*, void*, std::uint32_t);
std::int32_t __cdecl file_write_005cfd2c(PapyFile*, const void*, std::uint32_t);
void __cdecl fix_filter_pointers_004e34f0(void*, void*);
void check_filter_pointer();
void __cdecl end_00538aa0();

}
