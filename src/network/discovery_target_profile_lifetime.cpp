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

void __thiscall DiscoveryTargetProfile::initialize_00422e30(std::int32_t file_id, const char* section,
    const char* key, const char* description, char* output, std::int32_t save_first, std::int32_t save_second) {
    base.initialize_005cfcc6(file_id, section, key, description, save_first, save_second);
    destination = output;
    core::copy_n_006c4b00(default_value, output, 128);
    core::copy_n_006c4b00(current_value, default_value, 128);
}

}
