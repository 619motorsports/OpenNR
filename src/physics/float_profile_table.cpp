#include "coefficient_loader.h"
#include "core/method_address.h"

namespace nr::physics {

using nr2003::core::method_address;
using nr2003::core::SeriesProfileValue;

void* float_profile_table_006ed6e8[13] = {
    method_address(&PhysicsFloatProfile::delete_00422ff0),
    method_address(&SeriesProfileValue::initialize_005cfcc6),
    method_address(&SeriesProfileValue::uninitialize_005cfcc0),
    method_address(&PhysicsFloatProfile::set_value_004029d0),
    method_address(&PhysicsFloatProfile::restore_default_00402a10),
    method_address(&PhysicsFloatProfile::equals_default_00402a20),
    method_address(&PhysicsFloatProfile::value_string_00402a40),
    method_address(&PhysicsFloatProfile::default_string_00402a70),
    method_address(&PhysicsFloatProfile::parsed_string_00402aa0),
    method_address(&SeriesProfileValue::set_found_in_file_00401170),
    method_address(&SeriesProfileValue::set_found_on_command_line_00401180),
    method_address(&PhysicsFloatProfile::initialize_00402980),
    method_address(&PhysicsFloatProfile::reset_default_004029c0)
};

}
