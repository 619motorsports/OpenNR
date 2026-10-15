#pragma once

#include "rts_profile_heap_backends.h"
#include "rts_profile_native_error.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

extern const nr2003::core::CrtSehScope rts_resize_scopes_10025568[2];
extern const nr2003::core::CrtSehScope rts_size_scopes_10025580[2];

void* __cdecl rts_reallocate_10018da1(void*, std::uint32_t);
std::uint32_t __cdecl rts_heap_size_100190d0(void*);
std::int32_t __cdecl rts_resize_small_block_1001d6ad(void*, void*, std::uint32_t);
std::int32_t __cdecl rts_resize_old_small_block_1001e3e9(void*, void*, void*, std::uint32_t);
RtsTermFunction __cdecl rts_onexit_1001673b(RtsTermFunction);

}
