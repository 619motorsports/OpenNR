#pragma once

#include "rts_profile_locale.h"
#include "core/crt_seh.h"

namespace nr::physics {

extern std::uint32_t rts_profile_small_heap_threshold_10059244;
extern HANDLE rts_profile_heap_handle_10059248;
extern std::int32_t rts_profile_heap_mode_1005924c;
extern std::uint32_t rts_profile_old_heap_threshold_1002ef44;
extern std::uint32_t rts_profile_seh_notification_1002ef48[4];
extern const nr2003::core::CrtSehScope rts_profile_allocate_scopes_10025598[2];
extern const nr2003::core::CrtSehScope rts_profile_free_scopes_10025600[2];

void* __cdecl rts_profile_small_heap_allocate_1001d1f8(std::uint32_t);
void* __cdecl rts_profile_old_heap_allocate_1001e0bd(std::uint32_t);
void* __cdecl rts_profile_small_heap_find_1001cea4(void*);
void __cdecl rts_profile_small_heap_free_1001cecf(void*, void*);
void* __cdecl rts_profile_old_heap_find_1001e021(void*, void**, void**);
void __cdecl rts_profile_old_heap_free_1001e078(void*, void*, void*);

std::int32_t __cdecl rts_profile_seh_handler_1001e730(EXCEPTION_RECORD*, void*, CONTEXT*, void*);
std::int32_t __cdecl rts_profile_seh_guard_1001e658(EXCEPTION_RECORD*, void*, CONTEXT*, void**);
void __cdecl rts_profile_seh_global_unwind_1001e638(void*);
void __cdecl rts_profile_seh_local_unwind_1001e67a(void*, std::int32_t);
// The private entry retains incoming EBP and EAX.
void __stdcall rts_profile_seh_notify_1001e70e(std::int32_t);
void __stdcall rts_profile_seh_rtl_unwind_10024df8(void*, void*, EXCEPTION_RECORD*, void*);

}
