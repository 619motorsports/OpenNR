#pragma once

#include "rts_boolean_memory_profile.h"
#include "rts_memory_profiles.h"

namespace nr::physics {
RtsBooleanProfile* __fastcall rts_boolean_construct_1000cb20(RtsBooleanProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t);
RtsUnsignedProfile* __fastcall rts_unsigned_construct_1000cb70(RtsUnsignedProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t);
}
