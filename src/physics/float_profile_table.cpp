#include "coefficient_loader.h"
#include "core/profile_single_value_exports.h"
#include "core/method_address.h"

namespace nr::physics {

using nr2003::core::method_address;
using nr2003::core::SeriesProfileValue;

void* float_profile_table_006ed6e8[13] = {
    method_address(&PhysicsFloatProfile::delete_00422ff0),
    method_address(&SeriesProfileValue::initialize_005cfcc6),
    method_address(&SeriesProfileValue::uninitialize_005cfcc0),
    reinterpret_cast<void*>(&nr2003::core::single_set_float),
    reinterpret_cast<void*>(&nr2003::core::single_restore_float),
    reinterpret_cast<void*>(&nr2003::core::single_equal_float),
    reinterpret_cast<void*>(&nr2003::core::single_live_float),
    reinterpret_cast<void*>(&nr2003::core::single_saved_float),
    reinterpret_cast<void*>(&nr2003::core::single_parsed_float),
    method_address(&SeriesProfileValue::set_found_in_file_00401170),
    method_address(&SeriesProfileValue::set_found_on_command_line_00401180),
    reinterpret_cast<void*>(&nr2003::core::single_initialize_float),
    reinterpret_cast<void*>(&nr2003::core::single_reset_float)
};

}
