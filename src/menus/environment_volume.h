#pragma once

#include <cstddef>

namespace nr2003::menus {

struct EnvironmentVolumeView {
    unsigned char prefix[0x20];
    float volume;
};

struct EnvironmentVolumeHolderView {
    EnvironmentVolumeView* volatile target;
};

static_assert(offsetof(EnvironmentVolumeView, volume) == 0x20);
static_assert(offsetof(EnvironmentVolumeHolderView, target) == 0);

double __fastcall environment_volume_004ed1b0(EnvironmentVolumeHolderView*, void*);

}
