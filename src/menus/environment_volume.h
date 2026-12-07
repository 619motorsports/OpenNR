#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>

namespace nr2003::menus {

struct EnvironmentVolumeView {
    unsigned char prefix[0x20];
    float volume;
};

struct EnvironmentVolumeHolderView {
    EnvironmentVolumeView* volatile target;
};

NR_ASSERT_LAYOUT_32((offsetof(EnvironmentVolumeView, volume) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(EnvironmentVolumeHolderView, target) == 0), "");

double __fastcall environment_volume_004ed1b0(EnvironmentVolumeHolderView*, void*);

}
