#include "discovery_target_profile.h"
#include "core/car_resources.h"
#include "core/crt_strings.h"

namespace nr2003::network {

DiscoveryTargetProfile* __thiscall DiscoveryTargetProfile::delete_00423020(std::uint8_t flags) {
    auto* self = this;
    base.destroy_005cfcd2();
    if ((flags & 1) && self)
        core::memory_free_005cfccc(self);
    return self;
}

}
