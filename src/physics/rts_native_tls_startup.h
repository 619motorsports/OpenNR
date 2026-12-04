#pragma once

#include "rts_profile_thread_allocation.h"

namespace nr::physics {

std::int32_t __cdecl rts_mtinit();
void __cdecl rts_mtterm();
void __cdecl rts_freeptd(void*);

}
