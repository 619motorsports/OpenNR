#pragma once

#include "crt_small_heap.h"
#include "crt_old_small_heap.h"
#include "crt_seh.h"

namespace nr2003::core {

extern const CrtSehScope crt_resize_scopes_006ffde0[2];
extern const CrtSehScope crt_size_scopes_006ffdf8[2];
std::int32_t __cdecl resize_small_block_006d1b0a(CrtSmallHeader*, void*, std::uint32_t);
std::int32_t __cdecl resize_old_small_block_006d2846(CrtOldSmallHeader*, void*, void*, std::uint32_t);
void check_crt_heap_resize();

}
