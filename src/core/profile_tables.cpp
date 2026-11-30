#include "series_profiles.h"
#include "core/profile_single_value_exports.h"
#include "core/profile_cstring_exports.h"

using namespace nr2003::core;

// Static aliases retain the actual member targets without a runtime table initializer.
extern "C" {
void __fastcall profile_base_initialize(SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall profile_base_uninitialize(SeriesProfileValue*, void*);
void __fastcall profile_base_found_file(SeriesProfileValue*, void*, bool);
void __fastcall profile_base_found_command(SeriesProfileValue*, void*, bool);
SeriesNameProfile* __fastcall profile_name_delete(SeriesNameProfile*, void*, std::uint8_t);
SeriesIntegerProfile* __fastcall profile_integer_delete(SeriesIntegerProfile*, void*, std::uint8_t);
}
#pragma comment(linker, "/alternatename:@profile_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:@profile_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@profile_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@profile_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@profile_name_delete@12=?delete_00446110@SeriesNameProfile@core@nr2003@@QAEPAU123@E@Z")
#pragma comment(linker, "/alternatename:@profile_integer_delete@12=?delete_00411220@SeriesIntegerProfile@core@nr2003@@QAEPAU123@E@Z")

#pragma const_seg(".rdata")
namespace nr2003::core {

__declspec(allocate(".rdata")) void* name_profile_table_006ef59c[13] = {
    reinterpret_cast<void*>(&profile_name_delete),
    reinterpret_cast<void*>(&profile_base_initialize),
    reinterpret_cast<void*>(&profile_base_uninitialize),
    reinterpret_cast<void*>(&nr_cstring_main_set_32),
    reinterpret_cast<void*>(&nr_cstring_main_restore_32),
    reinterpret_cast<void*>(&nr_cstring_main_equals_32),
    reinterpret_cast<void*>(&nr_cstring_main_live_32),
    reinterpret_cast<void*>(&nr_cstring_main_saved_32),
    reinterpret_cast<void*>(&nr_cstring_main_parsed_32),
    reinterpret_cast<void*>(&profile_base_found_file),
    reinterpret_cast<void*>(&profile_base_found_command),
    reinterpret_cast<void*>(&nr_cstring_main_initialize_32),
    reinterpret_cast<void*>(&nr_cstring_main_reset_32)
};

__declspec(allocate(".rdata")) void* integer_profile_table_006ec710[13] = {
    reinterpret_cast<void*>(&profile_integer_delete),
    reinterpret_cast<void*>(&profile_base_initialize),
    reinterpret_cast<void*>(&profile_base_uninitialize),
    reinterpret_cast<void*>(&nr2003::core::single_set_integer),
    reinterpret_cast<void*>(&nr2003::core::single_restore_integer),
    reinterpret_cast<void*>(&nr2003::core::single_equal_integer),
    reinterpret_cast<void*>(&nr2003::core::single_live_integer),
    reinterpret_cast<void*>(&nr2003::core::single_saved_integer),
    reinterpret_cast<void*>(&nr2003::core::single_parsed_integer),
    reinterpret_cast<void*>(&profile_base_found_file),
    reinterpret_cast<void*>(&profile_base_found_command),
    reinterpret_cast<void*>(&nr2003::core::single_initialize_integer),
    reinterpret_cast<void*>(&nr2003::core::single_reset_integer)
};
}
#pragma const_seg()
