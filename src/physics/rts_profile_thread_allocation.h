#pragma once

#include "rts_profile_selector.h"

namespace nr::physics {

using RtsNewHandler = std::int32_t (__cdecl*)(std::uint32_t);
extern RtsNewHandler volatile rts_pnhHeap;
extern std::uint32_t rts_XcptActTab[30];
void check_rts_thread_allocation();

}
