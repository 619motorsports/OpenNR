#include "../platform/msvc_alias.h"
#include "rts_boolean_memory_profile.h"
#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10025354. The thirteen slots are read-only pointers.
NR_ASSERT_LAYOUT_32((sizeof(RtsBooleanProfileTable) == 13 * sizeof(void*)), "");
extern "C" const RtsBooleanProfileTable rts_boolean_profile_table_10025354{
    &rts_boolean_delete_1000cd10,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::initialize_rts_100127b0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::uninitialize_rts_10012800),
#else
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
#endif
    &rts_boolean_set_10002f80,
    &rts_boolean_restore_10003d10,
    &rts_boolean_equals_default_10003d20,
    &rts_boolean_value_string_10003d40,
    &rts_boolean_default_string_10003d70,
    &rts_boolean_parsed_string_10003da0,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_in_file_rts_10002ea0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_on_command_line_rts_10002eb0),
#else
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
#endif
    &rts_boolean_initialize_10003cc0,
    &rts_boolean_reset_default_10003d00,
};

// RTS 1000B0F0: 10 bytes.
void __cdecl rts_initializer_1000b0f0() {
    rts_construct_statistics_profile_1000b100();
    rts_register_statistics_exit_1000b150();
}

// RTS 1000B100: 67 bytes.
void __cdecl rts_construct_statistics_profile_1000b100() {
    rts_ProfileValue_construct(&rts_statistics_profile_1003df30.value, nullptr, 0,
        rts_statistics_section_1002b57c, rts_statistics_key_1002b56c,
        rts_statistics_description_1002b54c, 2, 2);
    const auto value = *static_cast<const volatile std::uint8_t*>(rts_memory_report_peak_10045120);
    auto* profile = static_cast<volatile RtsBooleanProfile*>(&rts_statistics_profile_1003df30);
    profile->destination = rts_memory_report_peak_10045120;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_boolean_profile_table_10025354);
}

// RTS 1000B150: 12 bytes.
void __cdecl rts_register_statistics_exit_1000b150() {
    rts_register_exit_100167b9(rts_statistics_exit_1000b160);
}

// RTS 1000B160: 10 bytes.
void __cdecl rts_statistics_exit_1000b160() {
    rts_statistics_profile_1003df30.value.destroy_rts_10012810();
}
}
