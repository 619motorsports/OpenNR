#include "discovery_target_profile.h"
#include "core/method_address.h"

namespace nr2003::network {

using core::method_address;
using core::SeriesProfileValue;

void* discovery_target_profile_table_006ed758[13] = {
    method_address(&DiscoveryTargetProfile::delete_00423020),
    method_address(&SeriesProfileValue::initialize_005cfcc6),
    method_address(&SeriesProfileValue::uninitialize_005cfcc0),
    method_address(&DiscoveryTargetProfile::set_value_00422eb0),
    method_address(&DiscoveryTargetProfile::restore_default_00422f50),
    method_address(&DiscoveryTargetProfile::equals_default_00422f70),
    method_address(&DiscoveryTargetProfile::value_string_00422f90),
    method_address(&DiscoveryTargetProfile::default_string_00422fa0),
    method_address(&DiscoveryTargetProfile::parsed_string_00422fb0),
    method_address(&SeriesProfileValue::set_found_in_file_00401170),
    method_address(&SeriesProfileValue::set_found_on_command_line_00401180),
    method_address(&DiscoveryTargetProfile::initialize_00422e30),
    method_address(&DiscoveryTargetProfile::reset_default_00422e90)
};

}
