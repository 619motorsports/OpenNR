#include "physics/rts_profile.h"

static_assert(sizeof(void*) == 4);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::physics {

// rts.dll 10010340..10010345 returns the state address, not its contents.
nr2003::core::SeriesProfileValue** __cdecl rts_profile_deferred_head_10010340() {
    return &rts_deferred_profile_head_1004ce70;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
