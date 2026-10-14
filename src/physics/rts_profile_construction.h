#pragma once

#include "rts_profile.h"

namespace nr::physics {

// ECX carries the canonical object. The unused EDX argument retains the native member ABI.
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*,
    const char*, std::int32_t, std::int32_t);
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_default_construct(
    nr2003::core::SeriesProfileValue*, void*);
void __cdecl rts_ProfileManager_Begin();
void check_rts_profile_default_constructor();

}
