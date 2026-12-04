#include "environment_volume.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::menus {

double __fastcall environment_volume_004ed1b0(EnvironmentVolumeHolderView* holder, void*) {
    const auto* target = holder->target;
    if (target) return target->volume;
    return nr::physics::track_zero_006ea454;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
