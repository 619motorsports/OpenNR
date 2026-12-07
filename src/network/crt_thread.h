#pragma once
#include "../platform/msvc_alias.h"

#include "../core/crt_heap.h"
#include <cstddef>

namespace nr2003::core {

using ThreadCallback = void (__cdecl*)(void*);
using ThreadHook = void (__cdecl*)();
struct ThreadExceptionAction {
    std::uint32_t exception_code;
    std::int32_t signal_number;
    std::uint32_t action;
};
struct ThreadErrorMap {
    std::uint32_t os_error;
    std::int32_t errno_value;
};
struct CrtThreadData {
    DWORD thread_id;
    HANDLE handle;
    std::int32_t errno_value;
    DWORD dos_errno;
    std::uint32_t unknown_10;
    std::uint32_t random_seed;
    std::uint32_t unknown_18[3];
    void* allocation_24;
    void* allocation_28;
    std::uint32_t unknown_2c;
    void* allocation_30;
    std::uint32_t unknown_34;
    void* allocation_38;
    std::uint32_t unknown_3c;
    void* allocation_40;
    void* allocation_44;
    ThreadCallback callback;
    void* callback_argument;
    ThreadExceptionAction* actions;
    EXCEPTION_POINTERS* exception_pointers;
    std::int32_t floating_point_code;
    std::uint32_t unknown_5c;
    ThreadHook terminate_callback;
    std::uint32_t unknown_64[4];
};
NR_ASSERT_LAYOUT_32((sizeof(CrtThreadData) == 0x74), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, random_seed) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, allocation_24) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, allocation_44) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, callback) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, callback_argument) == 0x4C), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, actions) == 0x50), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, exception_pointers) == 0x54), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, floating_point_code) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, terminate_callback) == 0x60), "");
NR_ASSERT_LAYOUT_32((sizeof(ThreadExceptionAction) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(ThreadErrorMap) == 8), "");

extern DWORD crt_tls_index_0075d74c;
extern ThreadHook crt_thread_begin_hook_0075cb9c;
extern ThreadHook crt_thread_end_hook_0075cba0;
extern ThreadExceptionAction crt_default_actions_0075d9d8[10];
extern const ThreadErrorMap crt_error_map_0075d870[45];
extern std::int32_t crt_fp_action_first_0075da50;
extern std::int32_t crt_fp_action_count_0075da54;
extern std::int32_t crt_action_count_0075da5c;

void __cdecl crt_empty_thread_hook_006c4e79();
void __cdecl initialize_thread_data_006cfae6(CrtThreadData*);
std::int32_t __cdecl initialize_thread_tls_006cfa74();
CrtThreadData* __cdecl get_thread_data_006cfaf9();
std::int32_t __cdecl crt_random_006c5bf8();
void __cdecl free_thread_data_006cfb60(CrtThreadData*);
HANDLE __cdecl begin_thread_006c737b(ThreadCallback, std::uint32_t, void*);
DWORD WINAPI crt_thread_entry_006c73f2(void*);
void __cdecl end_thread_006c7485();
void __cdecl map_thread_error_006d0513(DWORD);
std::int32_t* __cdecl thread_errno_006d0586();
DWORD* __cdecl thread_dos_errno_006d058f();
void check_crt_thread_initialization();
void check_crt_exception_action_lookup();
ThreadExceptionAction* __cdecl find_exception_action_006d06d6(
    DWORD, ThreadExceptionAction*);
std::int32_t __cdecl crt_exception_filter_006d0598(DWORD, EXCEPTION_POINTERS*);

}
