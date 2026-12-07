#pragma once
#include "../platform/msvc_alias.h"

#include "session_contexts.h"

namespace nr2003::network {

struct ProtectedPoolBucket {
    volatile LONG lock;
    std::int32_t free_count;
    std::uint32_t* first;
};
struct ProtectedPool {
    std::int32_t cell_width;
    std::int32_t bucket_count;
    ProtectedPoolBucket* buckets;
};
NR_ASSERT_LAYOUT_32((sizeof(ProtectedPoolBucket) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(ProtectedPool) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(ProtectedPool, buckets) == 8), "");
extern ProtectedPool protected_pool_00f6eafc;
alignas(4) extern std::uint8_t protected_pool_storage_00f70918[0x1800];
NR_ASSERT_LAYOUT_32((sizeof(protected_pool_storage_00f70918) == 0x1800), "");
extern std::uint8_t protected_pool_ready_00f7212a;

std::int32_t __cdecl acquire_primary_context_005c2860(std::uint8_t**);
void check_context_protected_data();
void check_context_protected_pool();
void check_context_protected_xor();
std::uint32_t __cdecl initialize_protected_contexts_005c2060();
std::uint32_t __cdecl destroy_protected_contexts_005c21b0();
void __cdecl register_protected_context_exit_005c21a0();
void __cdecl initialize_protected_lock_005f5870(void*, ...);
void __cdecl destroy_protected_lock_005f5880(void*);

// The original providers retain the ECX receiver and stack cleanup.
std::uint32_t __fastcall initialize_protected_pool_004f6a80(
    ProtectedPool*, void*, void*, std::int32_t, std::int32_t);
std::uint32_t* __fastcall allocate_protected_cell_004f6900(ProtectedPool*);
std::uint32_t __fastcall free_protected_cell_004f69a0(ProtectedPool*, void*, std::uint32_t*);
void __fastcall initialize_protected_storage_004f67d0(void*);

}

namespace nr2003::server {
void __cdecl initialize_protected_lock_005f5380(void*, ...);
void __cdecl destroy_protected_lock_005f5390(void*);
void __cdecl lock_protected_005f53a0(void*);
void __cdecl unlock_protected_005f53b0(void*);
void __fastcall refill_key_004f63d0(void*, void*, void*, std::uint32_t);
}
