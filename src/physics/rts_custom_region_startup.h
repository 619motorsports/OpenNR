#pragma once

#include "rts_custom_memory.h"

namespace nr::physics {
extern std::uint8_t rts_custom_region_exit_guard_1003f00e;
void __cdecl rts_initializer_1000af00();
void __cdecl rts_construct_custom_regions_1000af10();
void __cdecl rts_register_custom_regions_exit_1000af30();
void __cdecl rts_custom_regions_exit_1000af40();
RtsCustomRegion* __fastcall rts_custom_region_construct_1000b900(RtsCustomRegion*, void*);
}
