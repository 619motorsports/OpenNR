#include "../platform/msvc_alias.h"
#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

struct IntegerProfileTable {
    decltype(&rts_integer_delete_10004190) destroy;
#ifndef _WIN32
    void* initialize_base;
    void* uninitialize;
#else
    decltype(&SeriesProfileValue::initialize_rts_100127b0) initialize_base;
    decltype(&SeriesProfileValue::uninitialize_rts_10012800) uninitialize;
#endif
    decltype(&rts_integer_set_10003e70) set;
    decltype(&rts_integer_restore_10003eb0) restore;
    decltype(&rts_integer_equals_default_10003ec0) equals_default;
    decltype(&rts_integer_value_string_10003ee0) value_string;
    decltype(&rts_integer_default_string_10003f10) default_string;
    decltype(&rts_integer_parsed_string_10003f40) parsed_string;
#ifndef _WIN32
    void* found_in_file;
    void* found_on_command_line;
#else
    decltype(&SeriesProfileValue::set_found_in_file_rts_10002ea0) found_in_file;
    decltype(&SeriesProfileValue::set_found_on_command_line_rts_10002eb0) found_on_command_line;
#endif
    decltype(&rts_integer_initialize_10003e20) initialize;
    decltype(&rts_integer_reset_default_10003e60) reset_default;
};
NR_ASSERT_LAYOUT_32((sizeof(IntegerProfileTable) == 13 * sizeof(void*)), "");

// RTS 10025214. Each entry occupies one pointer.
extern "C" const IntegerProfileTable rts_integer_profile_table_10025214 = {
    &rts_integer_delete_10004190,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::initialize_rts_100127b0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::uninitialize_rts_10012800),
#else
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
#endif
    &rts_integer_set_10003e70,
    &rts_integer_restore_10003eb0,
    &rts_integer_equals_default_10003ec0,
    &rts_integer_value_string_10003ee0,
    &rts_integer_default_string_10003f10,
    &rts_integer_parsed_string_10003f40,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_in_file_rts_10002ea0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_on_command_line_rts_10002eb0),
#else
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
#endif
    &rts_integer_initialize_10003e20,
    &rts_integer_reset_default_10003e60,
};

static void** integer_profile_table() {
    return reinterpret_cast<void**>(const_cast<IntegerProfileTable*>(&rts_integer_profile_table_10025214));
}

// RTS 10003DD0. Install the table before loading the default value.
SeriesIntegerProfile* __fastcall rts_integer_construct_10003dd0(
    SeriesIntegerProfile* object, void*, std::int32_t file, const char* section,
    const char* key, const char* comment, std::uint32_t* volatile destination,
    std::int32_t save_current, std::int32_t save_default) {
    rts_ProfileValue_construct(&object->value, nullptr, file, section, key, comment, save_current, save_default);
    auto* profile = static_cast<volatile SeriesIntegerProfile*>(object);
    auto* target = destination;
    profile->value.table = integer_profile_table();
    profile->destination = target;
    const auto initial = *static_cast<volatile std::uint32_t*>(target);
    profile->default_value = initial;
    profile->current_value = initial;
    return object;
}

// RTS 10003050: 10 bytes.
void __cdecl rts_initializer_10003050() {
    rts_construct_cache_profile_10003060();
    rts_register_cache_exit_100030b0();
}

// RTS 10003060: 67 bytes.
void __cdecl rts_construct_cache_profile_10003060() {
    rts_ProfileValue_construct(&rts_archive_cache_profile_1002fdd8.value, nullptr, 0,
        rts_cache_section_1002b1d8, rts_cache_key_1002b1cc,
        rts_cache_description_1002b19c, 2, 2);
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(rts_archive_cache_limit_1002b198);
    auto* profile = static_cast<volatile SeriesIntegerProfile*>(&rts_archive_cache_profile_1002fdd8);
    profile->destination = reinterpret_cast<std::uint32_t*>(rts_archive_cache_limit_1002b198);
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = integer_profile_table();
}

// RTS 100030B0: 12 bytes.
void __cdecl rts_register_cache_exit_100030b0() {
    rts_register_exit_100167b9(rts_cache_profile_exit_100030c0);
}

// RTS 100030C0: 10 bytes.
void __cdecl rts_cache_profile_exit_100030c0() {
    rts_archive_cache_profile_1002fdd8.value.destroy_rts_10012810();
}
}
