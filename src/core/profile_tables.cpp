#include "series_profiles.h"

#include "method_address.h"

namespace nr2003::core {

void* name_profile_table_006ef59c[13] = {
    method_address(&SeriesNameProfile::delete_00446110),
    method_address(&SeriesProfileValue::initialize_005cfcc6),
    method_address(&SeriesProfileValue::uninitialize_005cfcc0),
    method_address(&SeriesNameProfile::set_value_004025c0),
    method_address(&SeriesNameProfile::restore_default_00402650),
    method_address(&SeriesNameProfile::equals_default_00402670),
    method_address(&SeriesNameProfile::value_string_00402690),
    method_address(&SeriesNameProfile::default_string_004026a0),
    method_address(&SeriesNameProfile::parsed_string_004026b0),
    method_address(&SeriesProfileValue::set_found_in_file_00401170),
    method_address(&SeriesProfileValue::set_found_on_command_line_00401180),
    method_address(&SeriesNameProfile::initialize_00402550),
    method_address(&SeriesNameProfile::reset_default_004025a0)
};

void* integer_profile_table_006ec710[13] = {
    method_address(&SeriesIntegerProfile::delete_00411220),
    method_address(&SeriesProfileValue::initialize_005cfcc6),
    method_address(&SeriesProfileValue::uninitialize_005cfcc0),
    method_address(&SeriesIntegerProfile::set_value_00402710),
    method_address(&SeriesIntegerProfile::restore_default_00402750),
    method_address(&SeriesIntegerProfile::equals_default_00402760),
    method_address(&SeriesIntegerProfile::value_string_00402780),
    method_address(&SeriesIntegerProfile::default_string_004027b0),
    method_address(&SeriesIntegerProfile::parsed_string_004027e0),
    method_address(&SeriesProfileValue::set_found_in_file_00401170),
    method_address(&SeriesProfileValue::set_found_on_command_line_00401180),
    method_address(&SeriesIntegerProfile::initialize_004026c0),
    method_address(&SeriesIntegerProfile::reset_default_00402700)
};

}
